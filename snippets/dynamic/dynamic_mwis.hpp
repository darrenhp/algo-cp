#ifndef CPG_DYNAMIC_MWIS
#define CPG_DYNAMIC_MWIS
#ifndef CPG_HLD
#define CPG_HLD
#ifndef CPG_CHAIN_LAYOUT
#define CPG_CHAIN_LAYOUT
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
namespace cp::detail {
struct ChainLayout {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> par, dep, sz, head, in, rev, heavy;
    explicit ChainLayout(int n)
        : n(n), g(n), par(n), dep(n), sz(n), head(n), in(n), rev(n), heavy(n) {}
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::pair<int, int> subtree(int u) const { return {in[u], in[u] + sz[u]}; }
    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] < in[u] + sz[u]; }

  protected:
    // A supplied height array selects the deepest child instead of the largest subtree.
    void build_chains(int r, std::vector<int> *height = nullptr) {
        if (height) height->assign(n, 1);
        assert(r >= 0 && r < n);
        par.assign(n, -2);
        heavy.assign(n, -1);
        sz.assign(n, 1);
        par[r] = -1;
        dep[r] = 0;
        std::vector<int> a{r};
        for (int i = 0; i < (int)a.size(); i++) {
            int u = a[i];
            for (int v : g[u]) if (par[v] == -2) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                a.push_back(v);
            }
        }
        assert((int)a.size() == n);
        for (int i = n - 1; i > 0; i--) {
            int v = a[i], u = par[v];
            sz[u] += sz[v];
            if (height) {
                if ((*height)[v] + 1 > (*height)[u]) {
                    (*height)[u] = (*height)[v] + 1;
                    heavy[u] = v;
                }
            } else if (heavy[u] < 0 || sz[v] > sz[heavy[u]])
                heavy[u] = v;
        }
        a = {r};
        int t = 0;
        while (!a.empty()) {
            int h = a.back();
            a.pop_back();
            for (int u = h; u != -1; u = heavy[u]) {
                head[u] = h;
                rev[t] = u;
                in[u] = t++;
                for (int v : g[u]) if (par[v] == u && v != heavy[u]) a.push_back(v);
            }
        }
    }
};
} // namespace cp::detail
#endif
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
        auto cmp = [&](int x, int y) { return in[x] < in[y]; };
        std::sort(a.begin(), a.end(), cmp);
        for (int i = (int)a.size() - 1; i > 0; --i) a.push_back(lca(a[i], a[i - 1]));
        std::sort(a.begin(), a.end(), cmp);
        a.erase(std::unique(a.begin(), a.end()), a.end());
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
#include <initializer_list>
namespace cp {
// Point updates on a static tree. Sum of absolute weights must stay below 2^59.
struct DynamicMWIS : HLD {
    using W = long long;
    static constexpr W neg = -(1LL << 61);
    struct Mat {
        W a = 0, b = neg, c = neg, d = 0;
        static W plus(W x, W y) { return x == neg || y == neg ? neg : x + y; }
        Mat operator*(Mat r) const {
            return {std::max(plus(a, r.a), plus(b, r.c)), std::max(plus(a, r.b), plus(b, r.d)),
                    std::max(plus(c, r.a), plus(d, r.c)), std::max(plus(c, r.b), plus(d, r.d))};
        }
    };
    int h = 1, root = 0;
    std::vector<int> end;
    std::vector<W> weight;
    std::vector<Mat> seg;
    explicit DynamicMWIS(int n) : HLD(n), end(n), weight(n) {
        while (h < n) h *= 2;
        seg.resize(2 * h);
    }
    void reset(int vertices) { *this = DynamicMWIS(vertices); }
    void work(std::initializer_list<W> a, int r = 0) { work(std::vector<W>(a), r); }
    void work(const std::vector<W> &a, int r = 0) {
        assert((int)a.size() == n);
        weight = a;
        work(r);
    }
    void work(int r = 0) {
        HLD::work(r);
        root = r;
        std::vector<W> off(n), on(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = rev[i];
            Mat m{0, 0, weight[u], neg};
            for (int v : g[u]) if (par[v] == u && v != heavy[u]) {
                m.a += std::max(on[v], off[v]);
                m.c += off[v];
            }
            m.b = m.a;
            seg[h + i] = m;
            int v = heavy[u];
            end[u] = v < 0 ? i + 1 : end[v];
            off[u] = m.a + (v < 0 ? 0 : std::max(on[v], off[v]));
            on[u] = m.c + (v < 0 ? 0 : off[v]);
        }
        for (int i = h - 1; i; i--) seg[i] = seg[i * 2] * seg[i * 2 + 1];
    }
    // Each matrix maps heavy-child states to the parent's two DP states.
    Mat chain(int u) const {
        Mat a, b;
        for (int l = h + in[u], r = h + end[u]; l < r; l /= 2, r /= 2) {
            if (l & 1) a = a * seg[l++];
            if (r & 1) b = seg[--r] * b;
        }
        return a * b;
    }
    W answer() const {
        auto m = chain(root);
        return std::max(m.a, m.c);
    }
    W set(int u, W x) {
        W da = 0, dc = x - weight[u];
        weight[u] = x;
        while (u >= 0) {
            int top = head[u], i = h + in[u];
            Mat old = chain(top);
            seg[i].a += da;
            seg[i].b += da;
            seg[i].c += dc;
            for (i /= 2; i; i /= 2) seg[i] = seg[2 * i] * seg[2 * i + 1];
            Mat cur = chain(top);
            da = std::max(cur.a, cur.c) - std::max(old.a, old.c);
            dc = cur.a - old.a;
            u = par[top];
        }
        return answer();
    }
};
} // namespace cp
#endif
