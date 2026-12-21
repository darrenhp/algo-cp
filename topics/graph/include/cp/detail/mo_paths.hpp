#ifndef CPG_MO_PATHS
#define CPG_MO_PATHS
#include "heavy_light.hpp"
#include <algorithm>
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
    std::ranges::sort(order, [&](Query a, Query b) {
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
