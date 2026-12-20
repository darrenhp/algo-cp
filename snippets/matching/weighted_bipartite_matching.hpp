#ifndef CPG_WEIGHTED_BIPARTITE_MATCHING
#define CPG_WEIGHTED_BIPARTITE_MATCHING
#ifndef CPG_WEIGHTED_PAIRS
#define CPG_WEIGHTED_PAIRS
#include <climits>
#include <stdexcept>
#include <vector>
namespace cp::detail {
struct WeightedPairs {
    long long weight;
    std::vector<int> ids, match_l, match_r;
    int size() const { return int(ids.size()); }
    static long long narrow(__int128 x) {
        if (x < LLONG_MIN || x > LLONG_MAX) throw std::overflow_error("matching weight");
        return (long long)x;
    }
    WeightedPairs(int n, int m, __int128 w = 0)
        : weight(narrow(w)), match_l(n, -1), match_r(m, -1) {}
    void select(int u, int v, int id) {
        ids.push_back(id);
        match_l[u] = v;
        match_r[v] = u;
    }
};
} // namespace cp::detail
#endif
#ifndef CPG_FLOW_MINCOSTFLOW_NONEGATIVELOOP_HPP
#define CPG_FLOW_MINCOSTFLOW_NONEGATIVELOOP_HPP
// hitonanode/cplib-cpp/flow/mincostflow_nonegativeloop.hpp
#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <queue>

// CUT begin
// Minimum cost flow WITH NO NEGATIVE CYCLE (just negative cost edge is allowed)
// Verified:
// - SRM 770 Div1 Medium https://community.topcoder.com/stat?c=problem_statement&pm=15702
// - CodeChef LTIME98 Ancient Magic https://www.codechef.com/problems/ANCT
namespace cp {
template <class Cap, class Cost, Cost INF_COST = std::numeric_limits<Cost>::max() / 2>
struct MinCostFlow {
    template <class E> struct csr {
        std::vector<int> start;
        std::vector<E> elist;
        explicit csr(int n, const std::vector<std::pair<int, E>> &edges)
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

    struct edge {
        int from, to;
        Cap cap, flow;
        Cost cost;
    };

    edge get_edge(int i) {
        int m = int(_edges.size());
        assert(0 <= i && i < m);
        return _edges[i];
    }
    std::vector<edge> edges() { return _edges; }

    // Unlike incremental flow(), exact always solves from zero.
    std::optional<Cost> exact(int s, int t, Cap k) {
        assert(k >= 0);
        clear_flow();
        auto [sent, cost] = flow(s, t, k);
        if (sent == k) return cost;
        clear_flow();
        return std::nullopt;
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
            std::vector<std::pair<int, _edge>> elist;
            elist.reserve(2 * m);
            for (int i = 0; i < m; i++) {
                auto e = _edges[i];
                edge_idx[i] = degree[e.from]++;
                redge_idx[i] = degree[e.to]++;
                elist.push_back({e.from, {e.to, -1, e.cap - e.flow, e.cost}});
                elist.push_back({e.to, {e.from, -1, e.flow, -e.cost}});
            }
            auto _g = csr<_edge>(_n, elist);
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
    std::vector<edge> _edges;

    // inside edge
    struct _edge {
        int to, rev;
        Cap cap;
        Cost cost;
    };

    std::vector<std::pair<Cap, Cost>> slope(csr<_edge> &g, int s, int t, Cap flow_limit) {
        // variants (C = maxcost):
        // -(n-1)C <= dual[s] <= dual[i] <= dual[t] = 0
        // reduced cost (= e.cost + dual[e.from] - dual[e.to]) >= 0 for all edge

        // dual_dist[i] = (dual[i], dist[i])
        std::vector<std::pair<Cost, Cost>> dual_dist(_n);
        // A previous flow() may have enabled negative-cost reverse edges.
        if (std::any_of(g.elist.begin(), g.elist.end(),
                        [](const auto &e) { return e.cap > 0 && e.cost < 0; })) {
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
                    if (int(st.size()) == n) return false; // Not DAG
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
                // Retain the fast DAG path. Otherwise initialize from a virtual
                // source with zero-cost arcs to all vertices.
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

            // que[0..heap_r) was heapified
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
                // dist[v] = shortest(s, v) + dual[s] - dual[v]
                // dist[v] >= 0 (all reduced cost are positive)
                // dist[v] <= (n-1)C
                Cost dual_v = dual_dist[v].first, dist_v = dual_dist[v].second;
                for (int i = g.start[v]; i < g.start[v + 1]; i++) {
                    auto e = g.elist[i];
                    if (!e.cap) continue;
                    // |-dual[e.to] + dual[v]| <= (n-1)C
                    // cost <= C - -(n-1)C + 0 = nC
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
                // dual[v] = dual[v] - dist[t] + dist[v]
                //         = dual[v] - (shortest(s, t) + dual[s] - dual[t]) +
                //         (shortest(s, v) + dual[s] - dual[v]) = - shortest(s,
                //         t) + dual[t] + shortest(s, v) = shortest(s, v) -
                //         shortest(s, t) >= 0 - (n-1)C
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
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
namespace cp {
// Sparse bipartite matching. Only added edges are allowed, including parallel edges.
struct WeightedBipartiteMatching {
    using W = long long;
    using Result = detail::WeightedPairs;
    WeightedBipartiteMatching(int n, int m) : n(n), m(m) { assert(n >= 0 && m >= 0); }
    void reset(int n, int m) { *this = WeightedBipartiteMatching(n, m); }
    int add(int u, int v, W w) {
        assert(0 <= u && u < n && 0 <= v && v < m);
        edges.push_back({u, v, w});
        return int(edges.size()) - 1;
    }
    // Maximum weight, with no lower bound on cardinality.
    Result work() const { return solve(std::min(n, m), true); }
    // Maximum cardinality first, then maximum weight.
    Result max_cardinality() const { return solve(std::min(n, m), false); }
    std::optional<Result> work(int k) const {
        if (k < 0 || k > std::min(n, m)) return std::nullopt;
        auto g = network();
        auto cost = g.exact(n + m, n + m + 1, k);
        if (!cost) return std::nullopt;
        return recover(g, *cost);
    }
    // Entry k is the best weight using exactly k edges, starting with 0.
    std::vector<W> weights() const {
        auto points = network().slope(n + m, n + m + 1);
        std::vector<W> ans{0};
        for (int i = 1; i < int(points.size()); ++i) {
            auto [l, a] = points[i - 1];
            auto [r, b] = points[i];
            Wide gain = (a - b) / (r - l);
            for (int k = l + 1; k <= r; ++k) ans.push_back(Result::narrow(-a + gain * (k - l)));
        }
        return ans;
    }

  private:
    using Wide = __int128;
    using Flow = MinCostFlow<int, Wide>;
    struct Edge {
        int u, v;
        W w;
    };
    int n, m;
    std::vector<Edge> edges;
    Flow network() const {
        int s = n + m, t = s + 1;
        Flow g(t + 1);
        for (auto [u, v, w] : edges) g.arc(u, n + v, 1, -Wide(w));
        for (int u = 0; u < n; ++u) g.arc(s, u, 1, 0);
        for (int v = 0; v < m; ++v) g.arc(n + v, t, 1, 0);
        return g;
    }
    Result solve(int k, bool optional) const {
        auto g = network();
        int s = n + m, t = s + 1;
        if (optional) g.arc(s, t, k, 0); // Skip any number of pairs at zero cost.
        Wide cost = g.flow(s, t, k).second;
        return recover(g, cost);
    }
    Result recover(Flow &g, Wide cost) const {
        Result r(n, m, -cost);
        for (int i = 0; i < int(edges.size()); ++i) if (g.get_edge(i).flow) {
            r.select(edges[i].u, edges[i].v, i);
        }
        return r;
    }
};
} // namespace cp
#endif
