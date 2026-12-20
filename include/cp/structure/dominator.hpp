#ifndef CPG_DOMINATOR
#define CPG_DOMINATOR
#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>
namespace cp {
struct Dominator {
    static constexpr bool directed_only = true;
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = Dominator(vertices); }
    explicit Dominator(int n) : n(n), g(n) {}
    void arc(int u, int v) { add(u, v); }
    void add(int u, int v) { g[u].push_back(v); }
    struct Index {
        std::vector<int> idom, in, out;
        bool dominates(int u, int v) const {
            return in[u] >= 0 && in[u] <= in[v] && in[v] < out[u];
        }
        std::vector<int> mandatory(int v) const {
            std::vector<int> a;
            while (idom[v] >= 0) {
                a.push_back(v);
                if (v == idom[v]) break;
                v = idom[v];
            }
            return std::vector<int>(a.rbegin(), a.rend());
        }
    };
    Index index(int root) const {
        Index a{work(root), std::vector<int>(n, -1), std::vector<int>(n, -1)};
        std::vector<std::vector<int>> children(n);
        for (int v = 0; v < n; v++)
            if (v != root && a.idom[v] >= 0) children[a.idom[v]].push_back(v);
        std::vector<int> stack{root};
        int timer = 0;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            if (u < 0) {
                a.out[~u] = timer;
                continue;
            }
            a.in[u] = timer++;
            stack.push_back(~u);
            for (int v : children[u]) stack.push_back(v);
        }
        return a;
    }
    // Lengauer-Tarjan. idom[root]=root, unreachable vertices get -1.
    std::vector<int> work(int root) const {
        std::vector<int> ord, dfn(n, -1), par(n, -1), ptr(n), st{root};
        while (!st.empty()) {
            int u = st.back();
            if (dfn[u] < 0) {
                dfn[u] = ord.size();
                ord.push_back(u);
            }
            if (ptr[u] == (int)g[u].size()) {
                st.pop_back();
                continue;
            }
            int v = g[u][ptr[u]++];
            if (dfn[v] < 0) {
                par[v] = u;
                st.push_back(v);
            }
        }
        std::vector<std::vector<int>> pred(n), bucket(n);
        for (int u : ord)
            for (int v : g[u]) pred[v].push_back(u);
        std::vector<int> anc(n, -1), best(n), semi(n), idom(n, -1);
        std::ranges::iota(best, 0);
        semi = best;
        auto less = [&](int u, int v) { return dfn[semi[u]] < dfn[semi[v]]; };
        auto eval = [&](int v) {
            for (int x = v; anc[x] >= 0 && anc[anc[x]] >= 0; x = anc[x]) st.push_back(x);
            while (!st.empty()) {
                int x = st.back();
                st.pop_back();
                int y = anc[x];
                if (less(best[y], best[x])) best[x] = best[y];
                anc[x] = anc[y];
            }
            return best[v];
        };
        for (int i = (int)ord.size() - 1; i > 0; --i) {
            int u = ord[i], p = par[u];
            for (int v : pred[u]) {
                int w = eval(v);
                if (dfn[semi[w]] < dfn[semi[u]]) semi[u] = semi[w];
            }
            bucket[semi[u]].push_back(u);
            anc[u] = p;
            for (int v : bucket[p]) {
                int w = eval(v);
                idom[v] = less(w, v) ? w : p;
            }
            bucket[p].clear();
        }
        idom[root] = root;
        for (int u : ord) if (idom[u] != semi[u]) idom[u] = idom[idom[u]];
        return idom;
    }
};
} // namespace cp
#endif
