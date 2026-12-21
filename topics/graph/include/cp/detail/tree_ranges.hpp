#ifndef CPG_TREE_RANGES
#define CPG_TREE_RANGES
#include "heavy_light.hpp"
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
