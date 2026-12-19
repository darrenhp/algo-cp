#ifndef CPG_BLOCKING_FLOW
#define CPG_BLOCKING_FLOW
#include <algorithm>
#include <vector>
namespace cp::detail {
// One blocking flow. Traverse admissible edges backwards from t.
template <class Graph, class Cap>
Cap blocking_flow(Graph &g, std::vector<int> &level, std::vector<int> &iter, int s, int t,
                  Cap limit, Cap threshold) {
    struct Frame {
        int v;
        Cap limit, sent;
    };
    std::vector<Frame> stack{{t, limit, 0}};
    while (true) {
        auto &cur = stack.back();
        int v = cur.v;
        int &i = iter[v];
        if (v == s) cur.sent = cur.limit;
        if (cur.sent < cur.limit) {
            while (i < (int)g[v].size()) {
                auto &e = g[v][i];
                if (level[e.to] + 1 == level[v] && g[e.to][e.rev].cap >= threshold) break;
                ++i;
            }
            if (i < (int)g[v].size()) {
                auto &e = g[v][i];
                Cap take = std::min(cur.limit - cur.sent, g[e.to][e.rev].cap);
                stack.push_back({e.to, take, 0});
                continue;
            }
            level[v] = (int)g.size();
        }
        Cap sent = cur.sent;
        stack.pop_back();
        if (stack.empty()) return sent;
        auto &parent = stack.back();
        auto &e = g[parent.v][iter[parent.v]];
        e.cap += sent;
        g[v][e.rev].cap -= sent;
        parent.sent += sent;
        if (parent.sent < parent.limit) ++iter[parent.v];
    }
}

} // namespace cp::detail
#endif
#ifndef CPG_RESIDUAL
#define CPG_RESIDUAL
#include <cassert>
#include <utility>
#include <vector>
namespace cp::detail {
// pos maps each input id to its forward residual arc, including parallel arcs and loops.
template <class Cap, class Solver> struct ResidualOps {
    struct FlowEdge {
        int from, to;
        Cap cap, flow;
    };
    FlowEdge get_edge(int id) const {
        const auto &s = static_cast<const Solver &>(*this);
        const auto &g = s.residual();
        auto [u, i] = s.pos.at(id);
        const auto &e = g[u][i];
        Cap f = g[e.to][e.rev].cap;
        return {u, e.to, e.cap + f, f};
    }
    std::vector<FlowEdge> edges() const {
        std::vector<FlowEdge> out(static_cast<const Solver &>(*this).pos.size());
        for (int i = 0; i < (int)out.size(); i++) out[i] = get_edge(i);
        return out;
    }
    void clear_flow() {
        auto &s = static_cast<Solver &>(*this);
        auto &g = s.residual();
        for (auto [u, i] : s.pos) {
            auto &e = g[u][i], &r = g[e.to][e.rev];
            e.cap += r.cap;
            r.cap = 0;
        }
    }
    // The reachable set is a minimum cut only after maximum flow.
    std::vector<bool> min_cut(int source) const {
        const auto &g = static_cast<const Solver &>(*this).residual();
        assert(0 <= source && source < (int)g.size());
        std::vector<bool> seen(g.size());
        std::vector<int> q{source};
        seen[source] = true;
        for (int i = 0; i < (int)q.size(); i++) {
            for (const auto &e : g[q[i]]) if (e.cap > 0 && !seen[e.to]) {
                seen[e.to] = true;
                q.push_back(e.to);
            }
        }
        return seen;
    }
};
} // namespace cp::detail
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_FLOW_DINIC_CAPACITY_SCALING_HPP
#define CPG_EI_GRAPH_FLOW_DINIC_CAPACITY_SCALING_HPP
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
