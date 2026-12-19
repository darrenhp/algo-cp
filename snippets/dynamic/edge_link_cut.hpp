#ifndef CPG_EDGE_LINK_CUT
#define CPG_EDGE_LINK_CUT
#ifndef CPG_LINK_CUT
#define CPG_LINK_CUT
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
#include <initializer_list>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>
namespace cp {
namespace detail {
struct NoTag {};
template <class Ops, class = void> struct PathTag {
    using type = NoTag;
};
template <class Ops> struct PathTag<Ops, std::void_t<typename Ops::F>> {
    using type = typename Ops::F;
};
} // namespace detail
// Same Ops contract as LazyHLD. Omit F for a point-update monoid.
template <class Ops> struct PathLinkCut {
    using S = typename Ops::S;
    using W = S;
    using F = typename detail::PathTag<Ops>::type;
    static constexpr bool tagged = !std::is_same_v<F, detail::NoTag>;
    struct Node {
        int ch[2] = {-1, -1}, p = -1;
        S val = detail::path_initial<Ops>(), sum = val, back = val;
        [[no_unique_address]] std::conditional_t<tagged, std::optional<F>, detail::NoTag> lazy;
        int size = 1;
        bool rev = false;
    };
    std::vector<Node> t;
    std::vector<int> st;
    explicit PathLinkCut(int n) : t(n) {}
    bool root(int u) const {
        int p = t[u].p;
        return p < 0 || (t[p].ch[0] != u && t[p].ch[1] != u);
    }
    void pull(int u) {
        auto &a = t[u];
        a.sum = a.back = a.val;
        a.size = 1;
        int l = a.ch[0], r = a.ch[1];
        if (l >= 0) {
            a.sum = Ops::merge(t[l].sum, a.sum);
            a.back = Ops::merge(a.back, t[l].back);
            a.size += t[l].size;
        }
        if (r >= 0) {
            a.sum = Ops::merge(a.sum, t[r].sum);
            a.back = Ops::merge(t[r].back, a.back);
            a.size += t[r].size;
        }
    }
    void apply(int u, const F &x)
        requires(tagged)
    {
        auto &a = t[u];
        a.val = Ops::apply(x, a.val, 1);
        a.sum = Ops::apply(x, a.sum, a.size);
        a.back = Ops::apply(x, a.back, a.size);
        a.lazy = a.lazy ? Ops::compose(x, *a.lazy) : x;
    }
    void flip(int u) {
        if (u < 0) return;
        std::swap(t[u].ch[0], t[u].ch[1]);
        std::swap(t[u].sum, t[u].back);
        t[u].rev ^= 1;
    }
    void push(int u) {
        if constexpr (tagged)
            if (t[u].lazy) {
                for (int v : t[u].ch) if (v >= 0) apply(v, *t[u].lazy);
                t[u].lazy.reset();
            }
        if (t[u].rev) {
            for (int v : t[u].ch) flip(v);
            t[u].rev = false;
        }
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = t[y].ch[1] == x, b = t[x].ch[d ^ 1];
        if (!root(y)) t[z].ch[t[z].ch[1] == y] = x;
        t[x].p = z;
        t[x].ch[d ^ 1] = y;
        t[y].p = x;
        t[y].ch[d] = b;
        if (b >= 0) t[b].p = y;
        pull(y);
        pull(x);
    }
    void splay(int x) {
        st.clear();
        st.push_back(x);
        while (!root(st.back())) st.push_back(t[st.back()].p);
        while (!st.empty()) {
            push(st.back());
            st.pop_back();
        }
        while (!root(x)) {
            int y = t[x].p, z = t[y].p;
            if (!root(y)) rotate((t[y].ch[0] == x) == (t[z].ch[0] == y) ? y : x);
            rotate(x);
        }
    }
    void access(int x) {
        // Detached right child keeps its path-parent pointer.
        for (int u = x, last = -1; u >= 0; last = u, u = t[u].p) {
            splay(u);
            t[u].ch[1] = last;
            pull(u);
        }
        splay(x);
    }
    void make_root(int u) {
        access(u);
        flip(u);
    }
    int find_root(int u) {
        access(u);
        push(u);
        while (t[u].ch[0] >= 0) {
            u = t[u].ch[0];
            push(u);
        }
        splay(u);
        return u;
    }
    void reset(int n) { *this = PathLinkCut(n); }
    bool add(int u, int v) { return link(u, v); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, t.size(), in, base);
    }
    void work(int r = 0) { work(std::vector<W>(t.size(), detail::path_initial<Ops>()), r); }
    void work(std::initializer_list<W> a, int r = 0) { work(std::vector<W>(a), r); }
    // Replace every vertex value without changing the represented forest.
    // Every auxiliary root starts one traversal; path-parent links are not children.
    void work(const std::vector<W> &a, int r = 0) {
        assert(a.size() == t.size() && 0 <= r && r < (int)t.size());
        st.clear();
        for (int u = 0; u < (int)t.size(); ++u) {
            t[u].val = detail::path_value<Ops>(a[u]);
            if constexpr (tagged) t[u].lazy.reset();
            if (root(u)) st.push_back(u);
        }
        for (int i = 0; i < (int)st.size(); ++i)
            for (int v : t[st[i]].ch) if (v >= 0) st.push_back(v);
        for (auto it = st.rbegin(); it != st.rend(); ++it) pull(*it);
        make_root(r);
    }
    bool same(int u, int v) { return connected(u, v); }
    bool connected(int u, int v) {
        int r = find_root(u);
        return r == find_root(v);
    }
    bool link(int u, int v) {
        make_root(u);
        if (find_root(v) == u) return false;
        t[u].p = v;
        return true;
    }
    bool cut(int u, int v) {
        make_root(u);
        access(v);
        if (t[v].ch[0] != u || t[u].ch[1] != -1) return false;
        t[v].ch[0] = t[u].p = -1;
        pull(v);
        return true;
    }
    void set(int u, W x) {
        access(u);
        t[u].val = detail::path_value<Ops>(x);
        pull(u);
    }
    W get(int u) {
        access(u);
        return t[u].val;
    }
    // A const read cannot splay. Accumulate unpushed tags along the auxiliary path.
    W get(int u) const {
        W x = t[u].val;
        while (!root(u)) {
            u = t[u].p;
            if constexpr (tagged)
                if (t[u].lazy) x = Ops::apply(*t[u].lazy, x, 1);
        }
        return x;
    }
    void add_value(int u, W x)
        requires requires(S a) { a += x; }
    {
        access(u);
        if constexpr (requires { Ops::normalize(x); })
            t[u].val = Ops::normalize(t[u].val + Ops::normalize(x));
        else
            t[u].val += x;
        pull(u);
    }
    void expose(int u, int v) {
        assert(connected(u, v));
        make_root(u);
        access(v);
    }
    W prod_path(int u, int v) {
        expose(u, v);
        return t[v].sum;
    }
    void apply_path(int u, int v, const F &x)
        requires(tagged)
    {
        expose(u, v);
        apply(v, x);
    }
    int dist(int u, int v) {
        expose(u, v);
        return t[v].size - 1;
    }
    int jump(int u, int v, int k) {
        expose(u, v);
        if (k < 0 || k >= t[v].size) return -1;
        int x = v;
        while (true) {
            push(x);
            int l = t[x].ch[0], cnt = l < 0 ? 0 : t[l].size;
            if (k == cnt) {
                splay(x);
                return x;
            }
            if (k < cnt)
                x = l;
            else {
                k -= cnt + 1;
                x = t[x].ch[1];
            }
        }
    }
};
using LinkCut = PathLinkCut<RangeAddSum>;
} // namespace cp
#endif
namespace cp {
// Original vertices have length zero. Only edge nodes contribute to a path tag.
template <class Ops = RangeAddSum> struct EdgeLinkCut {
    using S = typename Ops::S;
    using F = typename detail::PathTag<Ops>::type;
    explicit EdgeLinkCut(int n) : tree(n) {}
    void reset(int n) { *this = EdgeLinkCut(n); }
    bool same(int u, int v) { return tree.same(u, v); }
    bool contains(int id) const { return 0 <= id && id < (int)edges.size() && edges[id].node >= 0; }
    // Only successful links consume ids. Internal nodes can be reused after cut.
    int link(int u, int v, S w) {
        if (same(u, v)) return -1;
        int x;
        if (free_nodes.empty()) {
            x = tree.t.size();
            tree.t.emplace_back();
        } else {
            x = free_nodes.back();
            free_nodes.pop_back();
            tree.t[x] = {};
        }
        int id = edges.size();
        edges.push_back({u, v, x});
        tree.set(x, {detail::path_value<Ops>(w), 1});
        tree.link(u, x);
        tree.link(x, v);
        return id;
    }
    bool cut(int id) {
        if (!contains(id)) return false;
        auto &[u, v, x] = edges[id];
        tree.cut(u, x);
        tree.cut(x, v);
        free_nodes.push_back(x);
        x = -1;
        return true;
    }
    S get(int id) { return tree.get(node(id)).value; }
    void set(int id, S w) { tree.set(node(id), {detail::path_value<Ops>(w), 1}); }
    S prod_path(int u, int v) { return tree.prod_path(u, v).value; }
    void apply_path(int u, int v, const F &f)
        requires(!std::is_same_v<F, detail::NoTag>)
    {
        if (u != v) tree.apply_path(u, v, f);
    }
    int dist(int u, int v) { return tree.dist(u, v) / 2; }
    int jump(int u, int v, int k) {
        if (k < 0 || k >= (int)tree.t.size() / 2 + 1) return -1;
        return tree.jump(u, v, 2 * k);
    }

  private:
    struct Edge {
        int u, v, node;
    };
    struct Fold {
        struct S {
            typename Ops::S value;
            int count;
        };
        using F = typename EdgeLinkCut::F;
        static S identity() { return {Ops::identity(), 0}; }
        static S merge(const S &a, const S &b) {
            return {Ops::merge(a.value, b.value), a.count + b.count};
        }
        static S apply(const F &f, S a, int) {
            if constexpr (!std::is_same_v<F, detail::NoTag>)
                if (a.count) a.value = Ops::apply(f, a.value, a.count);
            return a;
        }
        static F compose(const F &f, const F &g) {
            if constexpr (!std::is_same_v<F, detail::NoTag>)
                return Ops::compose(f, g);
            else
                return {};
        }
    };
    PathLinkCut<Fold> tree;
    std::vector<Edge> edges;
    std::vector<int> free_nodes;
    int node(int id) const {
        assert(contains(id));
        return edges[id].node;
    }
};
} // namespace cp
#endif
