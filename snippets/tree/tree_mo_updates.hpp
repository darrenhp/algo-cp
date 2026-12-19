#ifndef CPG_TREE_MO_UPDATES
#define CPG_TREE_MO_UPDATES
#ifndef CPG_MO_PATHS
#define CPG_MO_PATHS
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
#include <cmath>
namespace cp::detail {
template <class Add, class Erase, class Answer, class Change>
void mo_paths(const HLD &t, const std::vector<std::pair<int, int>> &queries, Add &&insert,
              Erase &&erase, Answer &&answer, bool edges, const std::vector<int> &time,
              Change &&change) {
    if (queries.empty()) return;
    struct Query {
        int l, r, extra, id, time;
    };
    int n = t.n, q = queries.size(), block = std::max(1, int(2 * n / std::sqrt(q)));
    if (!time.empty()) block = std::max(1, int(std::pow(2 * n, 2.0 / 3)));
    std::vector<int> tour(2 * n);
    auto tin = [&](int v) { return 2 * t.in[v] - t.dep[v]; };
    auto tout = [&](int v) { return tin(v) + 2 * t.sz[v] - 1; };
    for (int v = 0; v < n; v++) tour[tin(v)] = tour[tout(v)] = v;
    std::vector<Query> order;
    order.reserve(q);
    for (int i = 0; i < q; i++) {
        auto [u, v] = queries[i];
        if (tin(u) > tin(v)) std::swap(u, v);
        int w = t.lca(u, v);
        int l = w == u ? tin(u) + edges : tout(u);
        order.push_back({l, tin(v) + 1, w == u || edges ? -1 : w, i, time.empty() ? 0 : time[i]});
    }
    std::sort(order.begin(), order.end(), [&](Query a, Query b) {
        int x = a.l / block, y = b.l / block;
        if (x != y) return x < y;
        if (!time.empty()) {
            int l = a.r / block, r = b.r / block;
            if (l != r) return x & 1 ? l > r : l < r;
            if (a.time != b.time) return (x ^ l) & 1 ? a.time > b.time : a.time < b.time;
        }
        return x & 1 ? a.r > b.r : a.r < b.r;
    });
    std::vector<bool> active(n);
    auto toggle = [&](int u) {
        if (edges && t.par[u] < 0) return;
        if (active[u])
            erase(u);
        else
            insert(u);
        active[u] = !active[u];
    };
    int l = 0, r = 0, now = 0;
    for (auto [a, b, x, id, at] : order) {
        while (now < at) change(now++, active);
        while (now > at) change(--now, active);
        while (l > a) toggle(tour[--l]);
        while (r < b) toggle(tour[r++]);
        while (l < a) toggle(tour[l++]);
        while (r > b) toggle(tour[--r]);
        if (x >= 0) toggle(x);
        answer(id);
        if (x >= 0) toggle(x);
    }
    while (l < r) toggle(tour[l++]);
}
} // namespace cp::detail
#endif
namespace cp {
// Record changes and paths in input order. Replay on a private copy of the initial labels.
template <class T = int> struct TreeMoUpdates : HLD {
    using HLD::HLD;
    void reset(int n) { *this = TreeMoUpdates(n); }
    void clear_queries() {
        changes.clear();
        queries.clear();
        time.clear();
    }
    void set(int u, T value) { changes.emplace_back(u, std::move(value)); }
    int query(int u, int v) {
        queries.emplace_back(u, v);
        time.push_back(changes.size());
        return (int)queries.size() - 1;
    }
    template <class Add, class Erase, class Answer>
    void run(std::vector<T> values, Add &&insert, Erase &&erase, Answer &&answer,
             bool edges = false) const {
        assert((int)values.size() == n);
        auto edits = changes;
        auto add = [&](int u) { insert(u, std::as_const(values)[u]); };
        auto del = [&](int u) { erase(u, std::as_const(values)[u]); };
        auto change = [&](int i, const auto &active) {
            auto &[u, x] = edits[i];
            if (active[u]) del(u);
            // Swapping makes redoing and undoing the same operation.
            T old = values[u];
            values[u] = x;
            x = std::move(old);
            if (active[u]) add(u);
        };
        detail::mo_paths(*this, queries, add, del, answer, edges, time, change);
    }

  private:
    std::vector<std::pair<int, T>> changes;
    std::vector<std::pair<int, int>> queries;
    std::vector<int> time;
};
} // namespace cp
#endif
