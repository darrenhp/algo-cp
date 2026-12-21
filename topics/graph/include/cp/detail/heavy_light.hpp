#ifndef CPG_HLD
#define CPG_HLD
#include "chain_layout.hpp"
#include <algorithm>
namespace cp {
struct HLD : detail::ChainLayout {
    using ChainLayout::ChainLayout;
    void reset(int vertices) { *this = HLD(vertices); }
    void work(int r = 0) { build_chains(r); }
    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) std::swap(u, v);
            u = par[head[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    int lca(int u, int v, int root) const {
        int a = lca(u, v), b = lca(u, root), c = lca(v, root);
        if (dep[b] > dep[a]) a = b;
        return dep[c] > dep[a] ? c : a;
    }
    // Emit at most two nonempty intervals in the original DFS order.
    template <class F> void rooted_subtree(int u, int root, F f, bool edges = false) const {
        auto emit = [&](int l, int r) {
            if (l < r) f(l, r);
        };
        if (u == root) return emit(edges, n);
        if (!is_ancestor(u, root)) return emit(in[u] + edges, in[u] + sz[u]);
        // Omit the branch towards root, including its entering edge.
        int v = up(root, dep[root] - dep[u] - 1);
        emit(edges, in[v]);
        emit(in[v] + sz[v], n);
    }
    int dist(int u, int v) const { return distance(u, v); }
    int distance(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
    int up(int u, int k) const {
        if (k < 0 || k > dep[u]) return -1;
        while (k > dep[u] - dep[head[u]]) {
            k -= dep[u] - dep[head[u]] + 1;
            u = par[head[u]];
        }
        return rev[in[u] - k];
    }
    int jump(int u, int v, int k) const {
        int w = lca(u, v), a = dep[u] - dep[w];
        return k <= a ? up(u, k) : up(v, a + dep[v] - dep[w] - k);
    }
    // Calls f(l,r,reverse) in path order, [l,r). For edges, store at deeper vertex.
    template <class F> void path(int u, int v, F f, bool edges = false) const {
        // Each jump across a light edge at least doubles subtree size.
        std::pair<int, int> tail[32];
        int count = 0;
        while (head[u] != head[v]) {
            if (dep[head[u]] >= dep[head[v]]) {
                f(in[head[u]], in[u] + 1, true);
                u = par[head[u]];
            } else {
                tail[count++] = {in[head[v]], in[v] + 1};
                v = par[head[v]];
            }
        }
        int l = std::min(in[u], in[v]) + edges, r = std::max(in[u], in[v]) + 1;
        if (l < r) f(l, r, in[u] > in[v]);
        while (count) {
            auto [x, y] = tail[--count];
            f(x, y, false);
        }
    }
    // Returns (parent, child) on virtual tree, in DFS order. Root has parent -1.
    std::vector<std::pair<int, int>> virtual_tree(std::vector<int> a) const {
        auto order = [&](int u) { return in[u]; };
        std::ranges::sort(a, {}, order);
        for (int i = (int)a.size() - 1; i > 0; --i) a.push_back(lca(a[i], a[i - 1]));
        std::ranges::sort(a, {}, order);
        a.erase(std::ranges::unique(a).begin(), a.end());
        std::vector<std::pair<int, int>> res;
        std::vector<int> st;
        for (int u : a) {
            while (!st.empty() && in[st.back()] + sz[st.back()] <= in[u]) st.pop_back();
            res.emplace_back(st.empty() ? -1 : st.back(), u);
            st.push_back(u);
        }
        return res;
    }
};
} // namespace cp
#endif
