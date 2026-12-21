#ifndef CPG_EI_GRAPH_FLOW_DINIC_CAPACITY_SCALING_HPP
#define CPG_EI_GRAPH_FLOW_DINIC_CAPACITY_SCALING_HPP
#include "../detail/blocking_flow.hpp"
#include "../detail/residual.hpp"
#include <cassert>
// Adapted from ei1333/library/graph/flow/dinic-capacity-scaling.hpp (Unlicense)
#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <type_traits>
#include <vector>
namespace cp {
/**
 * @brief Dinic Capacity Scaling(最大流)
 *
 */
template <typename flow_t = long long>
struct DinicCapacityScaling : cp::detail::ResidualOps<flow_t, DinicCapacityScaling<flow_t>> {
    auto &residual() { return graph; }
    const auto &residual() const { return graph; }
    static_assert(std::is_integral<flow_t>::value,
                  "template parameter flow_t must be integral type");

    const flow_t INF;

    struct edge {
        int to;
        flow_t cap;
        int rev;
        bool isrev;
        int idx;
    };

    std::vector<std::vector<edge>> graph;
    std::vector<std::pair<int, int>> pos;
    std::vector<int> min_cost, iter;
    flow_t max_cap;

    explicit DinicCapacityScaling(int V)
        : INF(std::numeric_limits<flow_t>::max()), graph(V), max_cap(0) {}

    void reset(int n) {
        graph.assign(n, {});
        pos.clear();
        max_cap = 0;
    }
    int arc(int u, int v, flow_t c) { return add_edge(u, v, c); }
    flow_t flow(int s, int t) { return max_flow(s, t); }
    int add_edge(int from, int to, flow_t cap, int idx = -1) {
        assert(0 <= from && from < (int)graph.size() && 0 <= to && to < (int)graph.size() &&
               cap >= 0);
        int id = pos.size(), i = graph[from].size(), j = graph[to].size();
        pos.emplace_back(from, i);
        max_cap = std::max(max_cap, cap);
        graph[from].push_back({to, cap, j + (from == to), false, idx});
        graph[to].push_back({from, 0, i, true, idx});
        return id;
    }
    bool build_augment_path(int s, int t, const flow_t &base) {
        min_cost.assign(graph.size(), -1);
        std::queue<int> que;
        min_cost[s] = 0;
        que.push(s);
        while (!que.empty() && min_cost[t] == -1) {
            int p = que.front();
            que.pop();
            for (auto &e : graph[p]) {
                if (e.cap >= base && min_cost[e.to] == -1) {
                    min_cost[e.to] = min_cost[p] + 1;
                    que.push(e.to);
                }
            }
        }
        return min_cost[t] != -1;
    }

    flow_t max_flow(int s, int t) { return flow(s, t, INF); }
    flow_t flow(int s, int t, flow_t limit) {
        if (s == t || !max_cap || !limit) return 0;
        flow_t sent = 0;
        for (int i = 63 - __builtin_clzll(max_cap); i >= 0 && sent < limit; --i) {
            flow_t threshold = flow_t(1) << i;
            while (sent < limit && build_augment_path(s, t, threshold)) {
                iter.assign(graph.size(), 0);
                sent += detail::blocking_flow(graph, min_cost, iter, s, t, limit - sent, threshold);
            }
        }
        return sent;
    }

    void output() {
        for (int i = 0; i < graph.size(); i++) {
            for (auto &e : graph[i]) {
                if (e.isrev) continue;
                auto &rev_e = graph[e.to][e.rev];
                std::cout << i << "->" << e.to << " (flow: " << rev_e.cap << "/"
                          << e.cap + rev_e.cap << ")" << std::endl;
            }
        }
    }
};
} // namespace cp
#endif
