#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#define CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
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

template <typename T>
std::vector<int> offline_dag_reachability(const AdjGraph<T> &g,
                                          std::vector<std::pair<int, int>> &qs) {
    const int N = (int)g.size();
    const int Q = (int)qs.size();
    auto ord = topological_sort(g);
    std::vector<int> ans(Q);
    for (int l = 0; l < Q; l += 64) {
        int r = std::min(Q, l + 64);
        std::vector<std::uint64_t> dp(N);
        for (int k = l; k < r; k++) {
            dp[qs[k].first] |= std::uint64_t(1) << (k - l);
        }
        for (auto &idx : ord) {
            for (auto &to : g[idx]) dp[to] |= dp[idx];
        }
        for (int k = l; k < r; k++) {
            ans[k] = (dp[qs[k].second] >> (k - l)) & 1;
        }
    }
    return ans;
}
} // namespace cp
#endif
