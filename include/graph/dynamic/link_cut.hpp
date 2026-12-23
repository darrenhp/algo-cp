#ifndef CPG_LINK_CUT
#define CPG_LINK_CUT
#include "../detail/range_add_sum.hpp"
#include "../detail/tree_input.hpp"
#include <cassert>
#include <initializer_list>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>
// 动态树 · 均摊 O(log n)
// 动态连边、断边、路径聚合与懒标记。
// 顶点从 0 开始编号。读入函数默认按 1 编号，传 base = 0 可读入从 0 开始的数据。jump(u,v,k) 的 k 为从 u 出发的边数，k = 0 返回 u。
namespace cp {
namespace detail {
struct NoTag {};
template <class Ops, class = void> struct PathTag {
    using type = NoTag;
};
template <class Ops> struct PathTag<Ops, std::void_t<typename Ops::F>> {
    using type = typename Ops::F;
};
}
// 默认只维护路径。Branches 可选，用于在首选边切换时聚合虚子树。
template <class Ops, class Branches = detail::NoTag> struct PathLinkCut {
    static constexpr bool branched = !std::is_same_v<Branches, detail::NoTag>;
    [[no_unique_address]] Branches branches;
    struct EmptyEnds {};
    struct Ends { int first = -1, last = -1; };
    using S = typename Ops::S;
    using W = S;
    using F = typename detail::PathTag<Ops>::type;
    static constexpr bool tagged = !std::is_same_v<F, detail::NoTag>;
    struct Node {
        int ch[2] = {-1, -1}, p = -1;
        S val = detail::path_initial<Ops>(), sum = val, back = val;
        [[no_unique_address]] std::conditional_t<tagged, std::optional<F>, detail::NoTag> lazy;
        [[no_unique_address]] std::conditional_t<branched, Ends, EmptyEnds> ends;
        int size = 1;
        bool rev = false;
    };
    std::vector<Node> t;
    std::vector<int> st;
    explicit PathLinkCut(int n) : t(n) {
        if constexpr (branched) for (int i = 0; i < n; ++i) pull(i);
    }
    S local(int u) const {
        if constexpr (branched) return branches.attach(u, t[u].val);
        else return t[u].val;
    }
    bool root(int u) const {
        int p = t[u].p;
        return p < 0 || (t[p].ch[0] != u && t[p].ch[1] != u);
    }
    void pull(int u) {
        auto &a = t[u];
        a.sum = a.back = local(u);
        a.size = 1;
        int l = a.ch[0], r = a.ch[1];
        if constexpr (branched) {
            a.ends = {l < 0 ? u : t[l].ends.first, r < 0 ? u : t[r].ends.last};
        }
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
        if constexpr (branched) std::swap(t[u].ends.first, t[u].ends.last);
        t[u].rev ^= 1;
    }
    void push(int u) {
        if constexpr (tagged)
            if (t[u].lazy) {
                for (int v : t[u].ch) if (v >= 0) apply(v, *t[u].lazy);
                if constexpr (requires { branches.spread(u, *t[u].lazy); })
                    branches.spread(u, *t[u].lazy);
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
        for (int u = x, last = -1; u >= 0; last = u, u = t[u].p) {
            splay(u);
            if constexpr (branched) {
                // 以整条实链的首点为键，伸展旋转不会改变虚边的下端点。
                int old = t[u].ch[1];
                if (old >= 0) branches.insert(u, t[old].ends.first, t[old].sum);
                if (last >= 0) {
                    int child = t[last].ends.first;
                    // 虚边变实边前，补上此前作用于整条分支的标记。
                    if constexpr (requires { branches.pending(u, child); })
                        apply(last, branches.pending(u, child));
                    branches.erase(u, child);
                }
            }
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
    void work(const std::vector<W> &a, int r = 0) {
        assert(a.size() == t.size() && 0 <= r && r < (int)t.size());
        if constexpr (branched) {
            for (int i = 0; i < int(a.size()); ++i) set(i, a[i]);
            make_root(r);
            return;
        }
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
        if constexpr (branched) {
            access(v);
            branches.insert(v, u, t[u].sum);
            pull(v);
        }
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
    W get(int u) const requires(!branched) {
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
    // 以 r 为根时 u 的子树。暴露路径后 u 的所有孩子均为虚子树。
    W subtree(int r, int u) requires(branched) {
        expose(r, u);
        return local(u);
    }
    // 启用虚子树时，返回整棵树以 u 到 v 为主链的聚合。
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
}
#endif
