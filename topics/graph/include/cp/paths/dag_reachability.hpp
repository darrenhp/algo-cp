#ifndef CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#define CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#include "../detail/adj_graph.hpp"
#include "../detail/condensation.hpp"
#include <cassert>
// Adapted from ei1333/library/graph/others/topological-sort.hpp (Unlicense)
#include <stack>
#include <vector>
namespace cp {
/**
 * @brief Topological Sort(トポロジカルソート)
 *
 */
template <typename T> std::vector<int> topological_sort(const AdjGraph<T> &g) {
    const int N = (int)g.size();
    std::vector<int> deg(N);
    for (int i = 0; i < N; i++) {
        for (auto &to : g[i]) ++deg[to];
    }
    std::stack<int> st;
    for (int i = 0; i < N; i++) {
        if (deg[i] == 0) st.emplace(i);
    }
    std::vector<int> ord;
    while (!st.empty()) {
        auto p = st.top();
        st.pop();
        ord.emplace_back(p);
        for (auto &to : g[p]) {
            if (--deg[to] == 0) st.emplace(to);
        }
    }
    return ord;
}
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
#define CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
// Adapted from ei1333/library/graph/others/offline-dag-reachability.hpp (Unlicense)
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Offline Dag Reachability(DAGの到達可能性クエリ)
 *
 */

template <class T>
std::vector<int> offline_dag_reachability(const AdjGraph<T> &g, const detail::ReachQueries &qs) {
    auto order = topological_sort(g);
    assert(order.size() == g.size());
    return detail::dag_batch(g, order, qs);
}
// General directed graphs. Query endpoints always use original vertex ids.
template <class T>
std::vector<int> offline_reachability(const AdjGraph<T> &g, detail::ReachQueries qs) {
    return Condensation::solve(g).reachable(std::move(qs));
}
} // namespace cp
#endif
