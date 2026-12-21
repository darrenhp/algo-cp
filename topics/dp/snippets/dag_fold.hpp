#ifndef CP_DP_DAG_FOLD_HPP
#define CP_DP_DAG_FOLD_HPP
#include <cassert>
#include <optional>
#include <vector>

namespace cp {
// Calls relax(u,v) in topological order. No callback is run on a cycle.
// Keep the DP table in the caller; parallel arcs are visited separately.
template <class Relax>
std::optional<std::vector<int>> dag_fold(const std::vector<std::vector<int>> &g, Relax relax) {
    int n = g.size();
    std::vector<int> indegree(n), order;
    for (auto &row : g)
        for (int v : row) {
            assert(0 <= v && v < n);
            ++indegree[v];
        }
    for (int i = 0; i < n; ++i)
        if (!indegree[i]) order.push_back(i);
    for (int i = 0; i < int(order.size()); ++i)
        for (int v : g[order[i]])
            if (!--indegree[v]) order.push_back(v);
    if (int(order.size()) != n) return std::nullopt;
    for (int u : order)
        for (int v : g[u]) relax(u, v);
    return order;
}
} // namespace cp
#endif
