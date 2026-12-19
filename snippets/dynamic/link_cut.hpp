#ifndef CPG_LINK_CUT
#define CPG_LINK_CUT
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
#include <utility>
#include <vector>
namespace cp {
// Dynamic forest, 0-based vertices. Vertex values, path addition, sums and order statistics.
struct LinkCut {
    using W = long long;
    struct Node {
        int ch[2] = {-1, -1}, p = -1;
        W val = 0, sum = 0, lazy = 0;
        int size = 1;
        bool rev = false;
    };
    std::vector<Node> t;
    std::vector<int> st;
    explicit LinkCut(int n) : t(n) {}
    bool root(int u) const {
        int p = t[u].p;
        return p < 0 || (t[p].ch[0] != u && t[p].ch[1] != u);
    }
    void pull(int u) {
        t[u].sum = t[u].val;
        t[u].size = 1;
        for (int v : t[u].ch) if (v >= 0) {
            t[u].sum += t[v].sum;
            t[u].size += t[v].size;
        }
    }
    void apply(int u, W x) {
        t[u].val += x;
        t[u].sum += t[u].size * x;
        t[u].lazy += x;
    }
    void flip(int u) {
        if (u < 0) return;
        std::swap(t[u].ch[0], t[u].ch[1]);
        t[u].rev ^= 1;
    }
    void push(int u) {
        if (t[u].lazy) {
            for (int v : t[u].ch) if (v >= 0) apply(v, t[u].lazy);
            t[u].lazy = 0;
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
    void reset(int n) { *this = LinkCut(n); }
    bool add(int u, int v) { return link(u, v); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, t.size(), in, base);
    }
    void work(int r = 0) { work(std::vector<W>(t.size()), r); }
    void work(std::initializer_list<W> a, int r = 0) { work(std::vector<W>(a), r); }
    // Replace every vertex value without changing the represented forest.
    // Every auxiliary root starts one traversal; path-parent links are not children.
    void work(const std::vector<W> &a, int r = 0) {
        assert(a.size() == t.size() && 0 <= r && r < (int)t.size());
        st.clear();
        for (int u = 0; u < (int)t.size(); ++u) {
            t[u].val = a[u];
            t[u].lazy = 0;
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
        t[u].val = x;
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
            x += t[u].lazy;
        }
        return x;
    }
    void add_value(int u, W x) {
        access(u);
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
    void apply_path(int u, int v, W x) {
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
} // namespace cp
#endif
