#ifndef CPG_FLOW_MINCOSTFLOW_NONEGATIVELOOP_HPP
#define CPG_FLOW_MINCOSTFLOW_NONEGATIVELOOP_HPP
// 参考并致谢 hitonanode/cplib-cpp/flow/mincostflow_nonegativeloop.hpp
#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <queue>
#include <stdexcept>
#include <vector>

// 参考 https://community.topcoder.com/stat?c=problem_statement&pm=15702
// 参考 https://www.codechef.com/problems/ANCT
// 最小费用流 · 按增广次数计
// 允许负费用边，在无负环网络上求指定流量。
// 顶点从 0 开始编号。
namespace cp {
template <class Cap, class Cost, Cost INF_COST = std::numeric_limits<Cost>::max() / 2>
struct MinCostFlow {
    template <class E> struct Csr {
        std::vector<int> start;
        std::vector<E> elist;
        explicit Csr(int n, const std::vector<std::pair<int, E>> &edges)
            : start(n + 1), elist(edges.size()) {
            for (auto e : edges) {
                start[e.first + 1]++;
            }
            for (int i = 1; i <= n; i++) {
                start[i] += start[i - 1];
            }
            auto counter = start;
            for (auto e : edges) {
                elist[counter[e.first]++] = e.second;
            }
        }
    };

  public:
    MinCostFlow() : MinCostFlow(0) {}
    explicit MinCostFlow(int n) : _n(n) {
        static_assert(std::numeric_limits<Cap>::max() > 0, "max() must be greater than 0");
    }

    void clear_flow() {
        for (auto &e : _edges) e.flow = 0;
    }
    void reset(int n) { *this = MinCostFlow(n); }
    int arc(int u, int v, Cap cap, Cost cost) { return add_edge(u, v, cap, cost); }
    int add_edge(int from, int to, Cap cap, Cost cost) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        assert(0 <= cap);
        int m = int(_edges.size());
        _edges.push_back({from, to, cap, 0, cost});
        return m;
    }

    // 离散凸费用边。每段传 {容量, 每单位边际费用}，费用须非降。返回展开后的边号区间 [l,r)。
    // 各段共用端点，最优解总能先使用便宜段。原有的无负环前提仍适用。
    std::pair<int,int> add_convex(int u, int v, const std::vector<std::pair<Cap,Cost>> &parts) {
        int l = _edges.size();
        for (int i = 0; i < int(parts.size()); ++i) {
            auto [cap, cost] = parts[i];
            assert(i == 0 || parts[i-1].second <= cost);
            add_edge(u, v, cap, cost);
        }
        return {l, int(_edges.size())};
    }
    struct Edge {
        int from, to;
        Cap cap, flow;
        Cost cost;
    };

    Edge get_edge(int i) {
        int m = int(_edges.size());
        assert(0 <= i && i < m);
        return _edges[i];
    }
    std::vector<Edge> edges() { return _edges; }

    // 恰好运输 k 单位，返回 {是否可行, 费用}，费用可以为负。
    std::pair<bool, Cost> exact(int s, int t, Cap k) {
        assert(k >= 0);
        clear_flow();
        auto [sent, cost] = flow(s, t, k);
        if (sent == k) return {true, cost};
        clear_flow();
        return {false, 0};
    }
    std::pair<Cap, Cost> flow(int s, int t) { return flow(s, t, std::numeric_limits<Cap>::max()); }
    std::pair<Cap, Cost> flow(int s, int t, Cap flow_limit) {
        return slope(s, t, flow_limit).back();
    }
    std::vector<std::pair<Cap, Cost>> slope(int s, int t) {
        return slope(s, t, std::numeric_limits<Cap>::max());
    }
    std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t);

        int m = int(_edges.size());
        std::vector<int> edge_idx(m);

        auto g = [&]() {
            std::vector<int> degree(_n), redge_idx(m);
            std::vector<std::pair<int, ResidualEdge>> elist;
            elist.reserve(2 * m);
            for (int i = 0; i < m; i++) {
                auto e = _edges[i];
                edge_idx[i] = degree[e.from]++;
                redge_idx[i] = degree[e.to]++;
                elist.push_back({e.from, {e.to, -1, e.cap - e.flow, e.cost}});
                elist.push_back({e.to, {e.from, -1, e.flow, -e.cost}});
            }
            auto _g = Csr<ResidualEdge>(_n, elist);
            for (int i = 0; i < m; i++) {
                auto e = _edges[i];
                edge_idx[i] += _g.start[e.from];
                redge_idx[i] += _g.start[e.to];
                _g.elist[edge_idx[i]].rev = redge_idx[i];
                _g.elist[redge_idx[i]].rev = edge_idx[i];
            }
            return _g;
        }();

        auto result = slope(g, s, t, flow_limit);

        for (int i = 0; i < m; i++) {
            auto e = g.elist[edge_idx[i]];
            _edges[i].flow = _edges[i].cap - e.cap;
        }

        return result;
    }

  private:
    int _n;
    std::vector<Edge> _edges;

    struct ResidualEdge {
        int to, rev;
        Cap cap;
        Cost cost;
    };

    std::vector<std::pair<Cap, Cost>> slope(Csr<ResidualEdge> &g, int s, int t, Cap flow_limit) {

        std::vector<std::pair<Cost, Cost>> dual_dist(_n);
        if (std::ranges::any_of(g.elist, [](const auto &e) { return e.cap > 0 && e.cost < 0; })) {
            auto check_dag = [&]() {
                std::vector<int> deg_in(_n);
                for (int v = 0; v < _n; v++) {
                    for (int i = g.start[v]; i < g.start[v + 1]; i++) {
                        deg_in[g.elist[i].to] += g.elist[i].cap > 0;
                    }
                }
                std::vector<int> st;
                st.reserve(_n);
                for (int i = 0; i < _n; i++) {
                    if (!deg_in[i]) st.push_back(i);
                }
                for (int n = 0; n < _n; n++) {
                    if (int(st.size()) == n) return false;
                    int now = st[n];
                    for (int i = g.start[now]; i < g.start[now + 1]; i++) {
                        const auto &e = g.elist[i];
                        if (!e.cap) continue;
                        deg_in[e.to]--;
                        if (deg_in[e.to] == 0) st.push_back(e.to);
                        if (dual_dist[e.to].first >= dual_dist[now].first + e.cost)
                            dual_dist[e.to].first = dual_dist[now].first + e.cost;
                    }
                }
                return true;
            }();
            if (!check_dag) {
                for (auto &d : dual_dist) d.first = 0;
                for (int pass = 0; pass < _n; ++pass) {
                    bool changed = false;
                    for (int u = 0; u < _n; ++u) {
                        for (int i = g.start[u]; i < g.start[u + 1]; ++i) {
                            const auto &e = g.elist[i];
                            if (!e.cap) continue;
                            Cost cand = dual_dist[u].first + e.cost;
                            if (cand < dual_dist[e.to].first) {
                                dual_dist[e.to].first = cand;
                                changed = true;
                            }
                        }
                    }
                    if (!changed) break;
                    if (pass == _n - 1) throw std::domain_error("negative cost cycle");
                }
            }
            auto dt = dual_dist[t].first;
            for (int v = 0; v < _n; v++) dual_dist[v].first -= dt;
        }
        std::vector<int> prev_e(_n);
        std::vector<bool> vis(_n);
        struct Q {
            Cost key;
            int to;
            bool operator<(Q r) const { return key > r.key; }
        };
        std::vector<int> que_min;
        std::vector<Q> que;
        auto dual_ref = [&]() {
            for (int i = 0; i < _n; i++) {
                dual_dist[i].second = std::numeric_limits<Cost>::max();
            }
            std::fill(vis.begin(), vis.end(), false);
            que_min.clear();
            que.clear();

            unsigned heap_r = 0;

            dual_dist[s].second = 0;
            que_min.push_back(s);
            while (!que_min.empty() || !que.empty()) {
                int v;
                if (!que_min.empty()) {
                    v = que_min.back();
                    que_min.pop_back();
                } else {
                    while (heap_r < que.size()) {
                        heap_r++;
                        std::push_heap(que.begin(), que.begin() + heap_r);
                    }
                    v = que.front().to;
                    std::pop_heap(que.begin(), que.end());
                    que.pop_back();
                    heap_r--;
                }
                if (vis[v]) continue;
                vis[v] = true;
                if (v == t) break;
                Cost dual_v = dual_dist[v].first, dist_v = dual_dist[v].second;
                for (int i = g.start[v]; i < g.start[v + 1]; i++) {
                    auto e = g.elist[i];
                    if (!e.cap) continue;
                    Cost cost = e.cost - dual_dist[e.to].first + dual_v;
                    if (dual_dist[e.to].second - dist_v > cost) {
                        Cost dist_to = dist_v + cost;
                        dual_dist[e.to].second = dist_to;
                        prev_e[e.to] = e.rev;
                        if (dist_to == dist_v) {
                            que_min.push_back(e.to);
                        } else {
                            que.push_back(Q{dist_to, e.to});
                        }
                    }
                }
            }
            if (!vis[t]) return false;

            for (int v = 0; v < _n; v++) {
                if (!vis[v]) continue;
                dual_dist[v].first -= dual_dist[t].second - dual_dist[v].second;
            }
            return true;
        };
        Cap flow = 0;
        Cost cost = 0, prev_cost_per_flow = -1;
        bool first_aug = true;
        std::vector<std::pair<Cap, Cost>> result = {{Cap(0), Cost(0)}};
        while (flow < flow_limit) {
            if (!dual_ref()) break;
            Cap c = flow_limit - flow;
            for (int v = t; v != s; v = g.elist[prev_e[v]].to) {
                c = std::min(c, g.elist[g.elist[prev_e[v]].rev].cap);
            }
            for (int v = t; v != s; v = g.elist[prev_e[v]].to) {
                auto &e = g.elist[prev_e[v]];
                e.cap += c;
                g.elist[e.rev].cap -= c;
            }
            Cost d = -dual_dist[s].first;
            flow += c;
            cost += c * d;
            if (!first_aug && prev_cost_per_flow == d) {
                result.pop_back();
            }
            result.push_back({flow, cost});
            prev_cost_per_flow = d;
            first_aug = false;
        }
        return result;
    }
};
template <class Cap = long long, class Cost = long long> using CostFlow = MinCostFlow<Cap, Cost>;
}
#endif
