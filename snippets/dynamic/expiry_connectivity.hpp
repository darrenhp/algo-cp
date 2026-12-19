#ifndef CPG_EXPIRY_CONNECTIVITY
#define CPG_EXPIRY_CONNECTIVITY
#ifndef CPG_EXCHANGE_FOREST
#define CPG_EXCHANGE_FOREST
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
namespace cp::detail {
// Keep the preferred forest. The path aggregate is its least preferred edge.
// Break ties by earlier input id. Vertex values never win against a real edge.
template <bool Maximize> struct ExchangeForest {
    using W = long long;
    struct Key {
        W w;
        int id;
    };
    struct Worst {
        using S = Key;
        static S identity() { return {0, -1}; }
        static S merge(S a, S b) {
            if (a.id < 0) return b;
            if (b.id < 0) return a;
            if (a.w == b.w) return a.id > b.id ? a : b;
            return (Maximize ? a.w < b.w : a.w > b.w) ? a : b;
        }
    };
    struct Edge {
        int u, v;
        W w;
        int node = -1;
    };
    mutable PathLinkCut<Worst> tree;
    std::vector<Edge> edges;
    std::vector<int> free_nodes;
    int components;
    __int128 total = 0;
    explicit ExchangeForest(int n) : tree(2 * n), components(n) {
        for (int u = n; u < 2 * n; u++) free_nodes.push_back(u);
    }
    bool same(int u, int v) const { return tree.same(u, v); }
    int worst(int u, int v) const {
        if (u == v || !same(u, v)) return -1;
        return tree.prod_path(u, v).id;
    }
    bool contains(int id) const { return edges[id].node >= 0; }
    // Only safe when the removed edge cannot have a surviving replacement.
    void detach(int id) {
        auto &e = edges[id];
        if (e.node < 0) return;
        tree.cut(e.u, e.node);
        tree.cut(e.v, e.node);
        free_nodes.push_back(e.node);
        e.node = -1;
        total -= e.w;
        ++components;
    }
    int insert(int u, int v, W w) {
        int id = edges.size();
        edges.push_back({u, v, w});
        if (u == v) return id;
        int j = worst(u, v);
        if (j >= 0) {
            if (Worst::merge({w, id}, {edges[j].w, j}).id == id) return id;
            detach(j);
        }
        int x = free_nodes.back();
        free_nodes.pop_back();
        edges[id].node = x;
        tree.set(x, {w, id});
        tree.link(u, x);
        tree.link(x, v);
        total += w;
        --components;
        return id;
    }
};
} // namespace cp::detail
#endif
namespace cp {
// Same [l,r) timeline as OfflineConnectivity. No segment tree or rollback stack.
struct ExpiryConnectivity {
    using Forest = detail::ExchangeForest<true>;
    struct View {
        const Forest &forest;
        int components;
        bool same(int u, int v) const { return forest.same(u, v); }
    };
    explicit ExpiryConnectivity(int n, int q) : n(n), start(q) {}
    void reset(int n, int q) { *this = ExpiryConnectivity(n, q); }
    void add(int l, int r, int u, int v) {
        assert(0 <= l && l <= r && r <= (int)start.size());
        if (l < r) start[l].push_back({u, v, r});
    }
    template <class F> void work(F &&query) const {
        Forest f(n);
        std::vector<std::vector<int>> stop(start.size() + 1);
        for (int i = 0; i < (int)start.size(); i++) {
            // Across the cut of an expiring tree edge, every other edge expires no later.
            for (int id : stop[i]) f.detach(id);
            for (auto [u, v, r] : start[i]) stop[r].push_back(f.insert(u, v, r));
            const View view{f, f.components};
            query(i, view);
        }
    }

  private:
    struct Event {
        int u, v, r;
    };
    int n;
    std::vector<std::vector<Event>> start;
};
} // namespace cp
#endif
