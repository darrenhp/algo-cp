#ifndef CPG_LINK_CUT
#define CPG_LINK_CUT
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Dynamic forest, 0-based vertices. Point assignment and path sums.
struct LinkCut {
    using W = long long;
    struct Node {
        int ch[2] = {-1, -1}, p = -1;
        W val = 0, sum = 0;
        bool rev = false;
    };
    std::vector<Node> t;
    explicit LinkCut(int n) : t(n) {}
    bool root(int u) const {
        int p = t[u].p;
        return p < 0 || (t[p].ch[0] != u && t[p].ch[1] != u);
    }
    void pull(int u) {
        t[u].sum = t[u].val;
        for (int v : t[u].ch) if (v >= 0) t[u].sum += t[v].sum;
    }
    void flip(int u) {
        if (u < 0) return;
        std::swap(t[u].ch[0], t[u].ch[1]);
        t[u].rev ^= 1;
    }
    void push(int u) {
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
        std::vector<int> st{x};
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
    W get(int u) const { return t[u].val; }
    void add_value(int u, W delta) { set(u, get(u) + delta); }
    W prod_path(int u, int v) {
        assert(connected(u, v));
        make_root(u);
        access(v);
        return t[v].sum;
    }
};
} // namespace cp
#endif
