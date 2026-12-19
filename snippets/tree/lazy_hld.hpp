#ifndef CPG_LAZY_HLD
#define CPG_LAZY_HLD
#ifndef CPG_RANGE_ADD_SUM
#define CPG_RANGE_ADD_SUM
#include <algorithm>
#include <climits>
namespace cp {
struct RangeAddSum {
    using S = long long;
    using F = long long;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int len) { return a + f * len; }
    static F compose(F newer, F older) { return newer + older; }
};
struct RangeAssignSum : RangeAddSum {
    static S apply(F f, S, int len) { return f * len; }
    static F compose(F newer, F) { return newer; }
};
namespace detail {
template <class Ops> auto path_initial() {
    if constexpr (requires { Ops::initial(); })
        return Ops::initial();
    else
        return Ops::identity();
}
template <class Ops> auto path_value(typename Ops::S x) {
    if constexpr (requires { Ops::normalize(x); })
        return Ops::normalize(x);
    else
        return x;
}
template <bool Maximum, bool Assign> struct RangeExtremum {
    using S = long long;
    using F = S;
    static S initial() { return 0; }
    static S identity() { return Maximum ? LLONG_MIN : LLONG_MAX; }
    static S merge(S x, S y) { return Maximum ? std::max(x, y) : std::min(x, y); }
    static S apply(F f, S x, int) { return Assign ? f : x + f; }
    static F compose(F newer, F older) { return Assign ? newer : older + newer; }
};
} // namespace detail
using RangeAddMax = detail::RangeExtremum<true, false>;
using RangeAddMin = detail::RangeExtremum<false, false>;
using RangeAssignMax = detail::RangeExtremum<true, true>;
using RangeAssignMin = detail::RangeExtremum<false, true>;
template <int Mod = 998244353> struct RangeAffineSum {
    static_assert(Mod > 0);
    using S = long long;
    static S normalize(S x) {
        x %= Mod;
        return x < 0 ? x + Mod : x;
    }
    struct F {
        S mul, add;
        F(S a, S b) : mul(normalize(a)), add(normalize(b)) {}
    };
    static S identity() { return 0; }
    static S merge(S a, S b) { return (a + b) % Mod; }
    static S apply(F f, S x, int len) { return (f.mul * x + f.add * len) % Mod; }
    static F compose(F f, F g) { return {f.mul * g.mul, f.mul * g.add + f.add}; }
};
} // namespace cp
#endif
#ifndef CPG_TREE_RANGES
#define CPG_TREE_RANGES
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
// One mapping from tree coordinates to half-open ranges, independent of storage.
// Range::prod(l,r,reverse) must honor direction for noncommutative folds.
template <class Range> struct TreeRanges : HLD {
    using S = typename Range::S;
    using W = S;
    using F = typename Range::F;
    bool edges;
    explicit TreeRanges(int n, bool edges = false) : HLD(n), edges(edges) {}
    void reset(int vertices) { *this = TreeRanges(vertices, edges); }
    void work(int root = 0) {
        if constexpr (requires { Range::initial(); })
            work(std::vector<S>(n, Range::initial()), root);
        else
            work(std::vector<S>(n, Range::identity()), root);
    }
    void work(std::initializer_list<S> a, int root = 0) { work(std::vector<S>(a), root); }
    // Values use original vertex ids. In edge mode the root slot is always empty.
    void work(const std::vector<S> &a, int root = 0) {
        assert((int)a.size() == n);
        HLD::work(root);
        std::vector<S> b;
        b.reserve(n);
        for (int u : rev) b.push_back(edges && u == root ? Range::identity() : a[u]);
        data.build(b);
    }
    // Root the tree first, then map each unordered edge to its deeper endpoint.
    template <class Edges> void work_edges(const Edges &input, int root = 0) {
        assert(edges && (int)input.size() == n - 1);
        HLD::work(root);
        std::vector<S> b(n, Range::identity());
        for (auto [u, v, x] : input) {
            assert(par[u] == v || par[v] == u);
            b[in[par[u] == v ? u : v]] = x;
        }
        data.build(b);
    }
    void set(int u, const S &x) {
        assert(!edges || par[u] != -1);
        data.set(in[u], x);
    }
    S get(int u) const { return data.prod(in[u], in[u] + 1, false); }
    void add_value(int u, const S &x)
        requires requires(S a) { a + a; }
    {
        if constexpr (requires { Range::normalize(x); })
            set(u, get(u) + Range::normalize(x));
        else
            set(u, get(u) + x);
    }
    void apply_path(int u, int v, const F &f) {
        path(u, v, [&](int l, int r, bool) { data.apply(l, r, f); }, edges);
    }
    S prod_path(int u, int v) const {
        S ans = Range::identity();
        path(
            u, v,
            [&](int l, int r, bool reverse) { ans = Range::merge(ans, data.prod(l, r, reverse)); },
            edges);
        return ans;
    }
    void apply_subtree(int u, const F &f) { data.apply(in[u] + edges, in[u] + sz[u], f); }
    S prod_subtree(int u) const { return data.prod(in[u] + edges, in[u] + sz[u], false); }

    void apply_subtree(int u, int root, const F &f) {
        rooted_subtree(u, root, [&](int l, int r) { data.apply(l, r, f); }, edges);
    }
    S prod_subtree(int u, int root) const {
        S ans = Range::identity();
        rooted_subtree(
            u, root, [&](int l, int r) { ans = Range::merge(ans, data.prod(l, r, false)); }, edges);
        return ans;
    }

  private:
    // Lazy queries may push pending tags without changing the represented values.
    mutable Range data;
};
} // namespace cp
#endif
#include <optional>
namespace cp {
// Ops provides S, F, identity(), merge(a,b), apply(tag,value,length), compose(newer,older).
// Store both orientations. Tags must distribute over merge in both directions.
namespace detail {
template <class Ops> struct LazyRanges {
    using S = typename Ops::S;
    using F = typename Ops::F;
    struct Node {
        S fwd, bwd;
    };
    int h = 1;
    std::vector<Node> tree;
    std::vector<std::optional<F>> lazy;
    static S initial() { return path_initial<Ops>(); }
    static S normalize(S x) { return path_value<Ops>(x); }
    static Node leaf(S x) {
        x = normalize(x);
        return {x, x};
    }
    static S identity() { return Ops::identity(); }
    static S merge(const S &a, const S &b) { return Ops::merge(a, b); }
    static Node join(const Node &a, const Node &b) {
        return {Ops::merge(a.fwd, b.fwd), Ops::merge(b.bwd, a.bwd)};
    }
    void build(const std::vector<S> &a) {
        h = 1;
        while (h < (int)a.size()) h *= 2;
        tree.assign(2 * h, {identity(), identity()});
        lazy.assign(h, std::nullopt);
        for (int i = 0; i < (int)a.size(); ++i) tree[h + i] = leaf(a[i]);
        for (int i = h - 1; i; --i) pull(i);
    }
    void apply(int l, int r, const F &f) {
        if (l < r) update(1, 0, h, l, r, f);
    }
    S prod(int l, int r, bool reverse) {
        if (l == r) return identity();
        Node a = query(1, 0, h, l, r);
        return reverse ? a.bwd : a.fwd;
    }
    void set(int i, const S &x) {
        for (int k = h / 2; k; k /= 2) push((h + i) / (2 * k), 2 * k);
        tree[h + i] = leaf(x);
        for (int j = (h + i) / 2; j; j /= 2) pull(j);
    }

  private:
    void pull(int i) { tree[i] = join(tree[2 * i], tree[2 * i + 1]); }
    void push(int i, int len) {
        if (!lazy[i]) return;
        tag(2 * i, len / 2, *lazy[i]);
        tag(2 * i + 1, len / 2, *lazy[i]);
        lazy[i].reset();
    }
    void tag(int i, int len, const F &f) {
        tree[i].fwd = Ops::apply(f, tree[i].fwd, len);
        tree[i].bwd = Ops::apply(f, tree[i].bwd, len);
        if (i < h) lazy[i] = lazy[i] ? Ops::compose(f, *lazy[i]) : f;
    }
    void update(int i, int l, int r, int a, int b, const F &f) {
        if (a <= l && r <= b) return tag(i, r - l, f);
        push(i, r - l);
        int m = (l + r) / 2;
        if (a < m) update(i * 2, l, m, a, b, f);
        if (m < b) update(i * 2 + 1, m, r, a, b, f);
        pull(i);
    }
    Node query(int i, int l, int r, int a, int b) {
        if (a <= l && r <= b) return tree[i];
        push(i, r - l);
        int m = (l + r) / 2;
        if (b <= m) return query(i * 2, l, m, a, b);
        if (a >= m) return query(i * 2 + 1, m, r, a, b);
        return join(query(i * 2, l, m, a, b), query(i * 2 + 1, m, r, a, b));
    }
};
} // namespace detail
template <class Ops> using LazyHLD = TreeRanges<detail::LazyRanges<Ops>>;
} // namespace cp
#endif
