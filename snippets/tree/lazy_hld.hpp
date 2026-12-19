#ifndef CPG_HLD
#define CPG_HLD
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
namespace cp {
struct HLD {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> par, dep, sz, head, in, rev, heavy;
    explicit HLD(int n) : n(n), g(n), par(n), dep(n), sz(n), head(n), in(n), rev(n), heavy(n) {}
    void reset(int vertices) { *this = HLD(vertices); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        for (int i = 1; i < n; ++i) {
            int u, v;
            if (!(in >> u >> v)) return;
            add(u - base, v - base);
        }
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    void work(int r = 0) {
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
            if (heavy[u] < 0 || sz[v] > sz[heavy[u]]) heavy[u] = v;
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
    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) std::swap(u, v);
            u = par[head[u]];
        }
        return dep[u] < dep[v] ? u : v;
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
        std::vector<std::pair<int, int>> tail;
        while (head[u] != head[v]) {
            if (dep[head[u]] >= dep[head[v]]) {
                f(in[head[u]], in[u] + 1, true);
                u = par[head[u]];
            } else {
                tail.emplace_back(in[head[v]], in[v] + 1);
                v = par[head[v]];
            }
        }
        int l = std::min(in[u], in[v]) + edges, r = std::max(in[u], in[v]) + 1;
        if (l < r) f(l, r, in[u] > in[v]);
        while (!tail.empty()) {
            auto [x, y] = tail.back();
            tail.pop_back();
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
// Range add / sum. Edge mode excludes the LCA and the edge above a subtree.
struct TreeSum : HLD {
    using W = long long;
    std::vector<W> b, c;
    bool edges;
    explicit TreeSum(int n, bool edges = false) : HLD(n), b(n + 1), c(n + 1), edges(edges) {}
    void reset(int vertices) { *this = TreeSum(vertices, edges); }
    // Rebuilding changes the DFS numbering. Reset both Fenwick trees.
    void work(int root = 0) {
        HLD::work(root);
        b.assign(n + 1, 0);
        c.assign(n + 1, 0);
    }
    void delta(int p, W x) {
        for (int i = p + 1; i <= n; i += i & -i) {
            b[i] += x;
            c[i] += x * p;
        }
    }
    W pref(int p) const {
        W s = 0;
        for (int i = p; i; i -= i & -i) s += p * b[i] - c[i];
        return s;
    }
    // In edge mode the root has no incoming edge.
    W get(int u) const { return pref(in[u] + 1) - pref(in[u]); }
    void set(int u, W value) {
        assert(!edges || par[u] != -1);
        W change = value - get(u);
        delta(in[u], change);
        delta(in[u] + 1, -change);
    }
    void apply_path(int u, int v, W x) {
        path(
            u, v,
            [&](int l, int r, bool) {
                delta(l, x);
                delta(r, -x);
            },
            edges);
    }
    W prod_path(int u, int v) const {
        W s = 0;
        path(u, v, [&](int l, int r, bool) { s += pref(r) - pref(l); }, edges);
        return s;
    }
    void apply_subtree(int u, W x) {
        delta(in[u] + edges, x);
        delta(in[u] + sz[u], -x);
    }
    W prod_subtree(int u) const { return pref(in[u] + sz[u]) - pref(in[u] + edges); }
};
} // namespace cp
#endif
#ifndef CPG_LAZY_HLD
#define CPG_LAZY_HLD
#include <optional>
namespace cp {
// Ops provides S, F, identity(), merge(a,b), apply(tag,value,length), compose(newer,older).
// Store both orientations. Tags must distribute over merge in both directions.
template <class Ops> struct LazyHLD : HLD {
    using S = typename Ops::S;
    using F = typename Ops::F;
    struct Node {
        S fwd, bwd;
    };
    bool edges;
    int h = 1;
    std::vector<Node> tree;
    std::vector<std::optional<F>> lazy;
    explicit LazyHLD(int n, bool edges = false) : HLD(n), edges(edges) {
        while (h < n) h *= 2;
    }
    static Node join(const Node &a, const Node &b) {
        return {Ops::merge(a.fwd, b.fwd), Ops::merge(b.bwd, a.bwd)};
    }
    void reset(int vertices) { *this = LazyHLD(vertices, edges); }
    void work(const std::vector<S> &values, int root = 0) {
        assert((int)values.size() == n);
        HLD::work(root);
        tree.assign(h * 2, {Ops::identity(), Ops::identity()});
        lazy.assign(h, std::nullopt);
        for (int u = 0; u < n; u++) tree[h + in[u]] = {values[u], values[u]};
        for (int i = h - 1; i; i--) tree[i] = join(tree[2 * i], tree[2 * i + 1]);
    }
    void apply_path(int u, int v, const F &f) {
        path(u, v, [&](int l, int r, bool) { range(1, 0, h, l, r, &f); }, edges);
    }
    S prod_path(int u, int v) {
        S ans = Ops::identity();
        path(
            u, v,
            [&](int l, int r, bool rev) {
                Node a = range(1, 0, h, l, r, nullptr);
                ans = Ops::merge(ans, rev ? a.bwd : a.fwd);
            },
            edges);
        return ans;
    }
    void apply_subtree(int u, const F &f) { range(1, 0, h, in[u] + edges, in[u] + sz[u], &f); }
    S prod_subtree(int u) { return range(1, 0, h, in[u] + edges, in[u] + sz[u], nullptr).fwd; }

  private:
    void tag(int i, int len, const F &f) {
        tree[i].fwd = Ops::apply(f, tree[i].fwd, len);
        tree[i].bwd = Ops::apply(f, tree[i].bwd, len);
        if (i < h) lazy[i] = lazy[i] ? Ops::compose(f, *lazy[i]) : f;
    }
    Node range(int i, int l, int r, int a, int b, const F *f) {
        if (b <= l || r <= a || a >= b) return {Ops::identity(), Ops::identity()};
        if (a <= l && r <= b) {
            if (f) tag(i, r - l, *f);
            return tree[i];
        }
        int m = (l + r) / 2;
        if (lazy[i]) {
            tag(2 * i, m - l, *lazy[i]);
            tag(2 * i + 1, r - m, *lazy[i]);
            lazy[i].reset();
        }
        auto left = range(i * 2, l, m, a, b, f);
        auto right = range(i * 2 + 1, m, r, a, b, f);
        if (f) tree[i] = join(tree[2 * i], tree[2 * i + 1]);
        return join(left, right);
    }
};
struct RangeAddSum {
    using S = long long;
    using F = long long;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int len) { return a + f * len; }
    static F compose(F newer, F older) { return newer + older; }
};
} // namespace cp
#endif
