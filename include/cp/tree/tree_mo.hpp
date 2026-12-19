#ifndef CPG_TREE_MO
#define CPG_TREE_MO
#include "../detail/heavy_light.hpp"
#include <cmath>
namespace cp {
// Static paths. In edge mode an active vertex represents the edge to its parent.
struct TreeMo : HLD {
    using HLD::HLD;
    using Queries = std::vector<std::pair<int, int>>;
    void reset(int n) { *this = TreeMo(n); }
    template <class Add, class Erase, class Answer>
    void run(const Queries &queries, Add &&insert, Erase &&erase, Answer &&answer,
             bool edges = false) const {
        solve(*this, queries, insert, erase, answer, edges);
    }
    template <class Add, class Erase, class Answer>
    static void solve(const HLD &t, const Queries &queries, Add &&insert, Erase &&erase,
                      Answer &&answer, bool edges = false) {
        if (queries.empty()) return;
        struct Query {
            int l, r, extra, id;
        };
        int n = t.n, q = queries.size(), block = std::max(1, int(2 * n / std::sqrt(q)));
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
            order.push_back({l, tin(v) + 1, w == u || edges ? -1 : w, i});
        }
        std::sort(order.begin(), order.end(), [&](Query a, Query b) {
            int x = a.l / block, y = b.l / block;
            if (x != y) return x < y;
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
        int l = 0, r = 0;
        for (auto [a, b, x, id] : order) {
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
};
} // namespace cp
#endif
