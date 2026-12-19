#ifndef CPG_QUOTA_MATCHING
#define CPG_QUOTA_MATCHING
#ifndef CPG_FLOW_B_FLOW_HPP
#define CPG_FLOW_B_FLOW_HPP
// hitonanode/cplib-cpp/flow/b-flow.hpp
#ifndef CPG_FLOW_MAXFLOW_HPP
#define CPG_FLOW_MAXFLOW_HPP
// hitonanode/cplib-cpp/flow/maxflow.hpp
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
#include <fstream>
#include <limits>
#include <string>

// CUT begin
// MaxFlow based on AtCoder Library. Reference:
// <https://atcoder.github.io/ac-library/production/document_ja/maxflow.html>
namespace cp {
template <class Cap> struct mf_graph : cp::detail::ResidualOps<Cap, mf_graph<Cap>> {
    auto &residual() { return g; }
    const auto &residual() const { return g; }
    struct simple_queue_int {
        std::vector<int> payload;
        int pos = 0;
        void reserve(int n) { payload.reserve(n); }
        int size() const { return int(payload.size()) - pos; }
        bool empty() const { return pos == int(payload.size()); }
        void push(const int &t) { payload.push_back(t); }
        int &front() { return payload[pos]; }
        void clear() {
            payload.clear();
            pos = 0;
        }
        void pop() { pos++; }
    };

    mf_graph() : _n(0) {}
    mf_graph(int n) : _n(n), g(n) {}

    void reset(int n) { *this = mf_graph(n); }
    int arc(int u, int v, Cap cap) { return add_edge(u, v, cap); }
    int add_edge(int from, int to, Cap cap) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        assert(0 <= cap);
        int m = int(pos.size());
        pos.push_back({from, int(g[from].size())});
        int from_id = int(g[from].size());
        int to_id = int(g[to].size());
        if (from == to) to_id++;
        g[from].push_back(_edge{to, to_id, cap});
        g[to].push_back(_edge{from, from_id, 0});
        return m;
    }

    using edge = typename cp::detail::ResidualOps<Cap, mf_graph<Cap>>::FlowEdge;
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        assert(0 <= new_flow && new_flow <= new_cap);
        auto &_e = g[pos[i].first][pos[i].second];
        auto &_re = g[_e.to][_e.rev];
        _e.cap = new_cap - new_flow;
        _re.cap = new_flow;
    }

    std::vector<int> level, iter;
    simple_queue_int que;

    void _bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        level[s] = 0;
        que.clear();
        que.push(s);
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (auto e : g[v]) {
                if (e.cap == 0 || level[e.to] >= 0) continue;
                level[e.to] = level[v] + 1;
                if (e.to == t) return;
                que.push(e.to);
            }
        }
    }
    Cap flow(int s, int t) { return flow(s, t, std::numeric_limits<Cap>::max()); }
    Cap flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t);

        level.assign(_n, 0);
        iter.assign(_n, 0);
        que.clear();

        Cap flow = 0;
        while (flow < flow_limit) {
            _bfs(s, t);
            if (level[t] == -1) break;
            std::fill(iter.begin(), iter.end(), 0);
            Cap f = cp::detail::blocking_flow(g, level, iter, s, t, flow_limit - flow, Cap(1));
            if (!f) break;
            flow += f;
        }
        return flow;
    }

    void dump_graphviz(std::string filename = "maxflow") const {
        std::ofstream ss(filename + ".DOT");
        ss << "digraph{\n";
        for (int i = 0; i < _n; i++) {
            for (const auto &e : g[i]) {
                if (e.cap > 0) ss << i << "->" << e.to << "[label=" << e.cap << "];\n";
            }
        }
        ss << "}\n";
        ss.close();
        return;
    }

    int _n;
    struct _edge {
        int to, rev;
        Cap cap;
    };
    std::vector<std::pair<int, int>> pos;
    std::vector<std::vector<_edge>> g;
};
template <class Cap = long long> using Dinic = mf_graph<Cap>;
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
#include <optional>

#ifndef CPG_FLOW_MCF_COSTSCALING_HPP
#define CPG_FLOW_MCF_COSTSCALING_HPP
// hitonanode/cplib-cpp/flow/mcf_costscaling.hpp

// Cost scaling
// https://people.orie.cornell.edu/dpw/orie633/
namespace cp {
template <class Cap, class Cost, int SCALING = 1, int REFINEMENT_ITER = 20> struct mcf_costscaling {
    mcf_costscaling() = default;
    mcf_costscaling(int n) : _n(n), to(n), b(n), p(n) {}

    int _n;
    std::vector<Cap> cap;
    std::vector<Cost> cost;
    std::vector<int> opposite;
    std::vector<std::vector<int>> to;
    std::vector<Cap> b;
    std::vector<Cost> p;

    int add_edge(int from_, int to_, Cap cap_, Cost cost_) {
        assert(0 <= from_ and from_ < _n);
        assert(0 <= to_ and to_ < _n);
        assert(0 <= cap_);
        cost_ *= (_n + 1);
        const int e = int(cap.size());
        to[from_].push_back(e);
        cap.push_back(cap_);
        cost.push_back(cost_);
        opposite.push_back(to_);

        to[to_].push_back(e + 1);
        cap.push_back(0);
        cost.push_back(-cost_);
        opposite.push_back(from_);
        return e / 2;
    }
    void add_supply(int v, Cap supply) { b[v] += supply; }
    void add_demand(int v, Cap demand) { add_supply(v, -demand); }

    template <typename RetCost = Cost> RetCost solve() {
        // Even an all-zero cost network must route its supplies once.
        Cost eps = Cost(1) << SCALING;
        std::vector<int> que;
        for (const auto c : cost) {
            while (eps <= -c) eps <<= SCALING;
        }
        for (; eps >>= SCALING;) {
            auto no_admissible_cycle = [&]() -> bool {
                for (int i = 0; i < _n; i++) {
                    if (b[i]) return false;
                }
                std::vector<Cost> pp = p;
                for (int iter = 0; iter < REFINEMENT_ITER; iter++) {
                    bool flg = false;
                    for (int e = 0; e < int(cap.size()); e++) {
                        if (!cap[e]) continue;
                        int i = opposite[e ^ 1], j = opposite[e];
                        if (pp[j] > pp[i] + cost[e] + eps) {
                            pp[j] = pp[i] + cost[e] + eps;
                            flg = true;
                        }
                    }
                    if (!flg) {
                        p = pp;
                        return true;
                    }
                }
                return false;
            };
            if (no_admissible_cycle()) continue; // Refine

            for (int e = 0; e < int(cap.size()); e++) {
                const int i = opposite[e ^ 1], j = opposite[e];
                const Cost cp_ij = cost[e] + p[i] - p[j];
                if (cap[e] and cp_ij < 0) {
                    b[i] -= cap[e];
                    b[j] += cap[e];
                    cap[e ^ 1] += cap[e];
                    cap[e] = 0;
                }
            }
            que.clear();
            int qh = 0;
            for (int i = 0; i < _n; i++) {
                if (b[i] > 0) que.push_back(i);
            }
            std::vector<int> iters(_n);
            while (qh < int(que.size())) {
                const int i = que[qh++];
                for (; iters[i] < int(to[i].size()) and b[i]; ++iters[i]) { // Push
                    int e = to[i][iters[i]];
                    if (!cap[e]) continue;
                    int j = opposite[e];
                    Cost cp_ij = cost[e] + p[i] - p[j];
                    if (cp_ij >= 0) continue;
                    Cap f = b[i] > cap[e] ? cap[e] : b[i];
                    if (b[j] <= 0 and b[j] + f > 0) que.push_back(j);
                    b[i] -= f;
                    b[j] += f;
                    cap[e] -= f;
                    cap[e ^ 1] += f;
                }

                if (b[i] > 0) { // Relabel
                    bool flg = false;
                    for (int e : to[i]) {
                        if (!cap[e]) continue;
                        Cost x = p[opposite[e]] - cost[e] - eps;
                        if (!flg or x > p[i]) {
                            flg = true;
                            p[i] = x;
                        }
                    }
                    que.push_back(i);
                    iters[i] = 0;
                }
            }
        }
        RetCost ret = 0;
        for (int e = 0; e < int(cap.size()); e += 2) ret += RetCost(cost[e]) * cap[e ^ 1];
        return ret / (_n + 1);
    }
    std::vector<Cost> potential() const {
        std::vector<Cost> ret = p, c0 = cost;
        for (auto &x : ret) x /= (_n + 1);
        for (auto &x : c0) x /= (_n + 1);
        while (true) {
            bool flg = false;
            for (int i = 0; i < _n; i++) {
                for (const auto e : to[i]) {
                    if (!cap[e]) continue;
                    int j = opposite[e];
                    auto y = ret[i] + c0[e];
                    if (ret[j] > y) {
                        ret[j] = y;
                        flg = true;
                    }
                }
            }
            if (!flg) break;
        }
        return ret;
    }
    struct edge {
        int from, to;
        Cap cap, flow;
        Cost cost;
    };
    edge get_edge(int e) const {
        int m = cap.size() / 2;
        assert(e >= 0 and e < m);
        return {opposite[e * 2 + 1], opposite[e * 2], cap[e * 2] + cap[e * 2 + 1], cap[e * 2 + 1],
                cost[e * 2] / (_n + 1)};
    }
    std::vector<edge> edges() const {
        int m = cap.size() / 2;
        std::vector<edge> result(m);
        for (int i = 0; i < m; i++) result[i] = get_edge(i);
        return result;
    }
};
} // namespace cp
#endif


// CUT begin
namespace cp {
template <typename CAP, typename COST> struct B_Flow {
    struct Input {
        int u, v;
        CAP lo, hi;
        COST cost;
    };
    int N;
    std::vector<Input> input;
    std::vector<CAP> supply, f;
    std::vector<COST> potential;
    explicit B_Flow(int n = 0) : N(n), supply(n) {}
    void reset(int n) { *this = B_Flow(n); }
    void add_supply(int v, CAP x) { supply[v] += x; }
    void add_demand(int v, CAP x) { supply[v] -= x; }
    int arc(int u, int v, CAP lo, CAP hi, COST cost) {
        assert(0 <= u && u < N && 0 <= v && v < N);
        input.push_back({u, v, lo, hi, cost});
        return (int)input.size() - 1;
    }
    int add_edge(int u, int v, CAP lo, CAP hi, COST cost) { return arc(u, v, lo, hi, cost); }
    auto work() { return solve(); }
    std::pair<bool, COST> solve() { return solve_with(supply); }
    // Extra demand for this solve only. Keep the original balances unchanged.
    std::optional<COST> exact(int s, int t, CAP k) {
        assert(s != t && 0 <= s && s < N && 0 <= t && t < N && k >= 0);
        auto b = supply;
        b[s] += k;
        b[t] -= k;
        auto [ok, cost] = solve_with(std::move(b));
        if (!ok) return std::nullopt;
        return cost;
    }

  private:
    std::pair<bool, COST> solve_with(std::vector<CAP> b) {
        f.clear();
        potential.clear();
        mf_graph<CAP> mf(N + 2);
        mcf_costscaling<CAP, COST> mcf(N + 2);
        COST cost_bias = 0;
        // Start at the cheaper bound. Deviations always have nonnegative cost.
        for (auto [u, v, lo, hi, c] : input) {
            if (lo > hi) return {false, 0};
            CAP base = c < 0 ? hi : lo;
            b[u] -= base;
            b[v] += base;
            cost_bias += base * c;
            if (c < 0) std::swap(u, v);
            CAP cap = u == v ? 0 : hi - lo;
            mf.arc(u, v, cap);
            mcf.add_edge(u, v, cap, c < 0 ? -c : c);
        }
        CAP bsum = 0, bsum_negative = 0;
        for (int i = 0; i < N; i++) {
            if (b[i] > 0) {
                mf.add_edge(N, i, b[i]);
                mcf.add_edge(N, i, b[i], 0);
                bsum += b[i];
            } else {
                mf.add_edge(i, N + 1, -b[i]), mcf.add_edge(i, N + 1, -b[i], 0),
                    bsum_negative -= b[i];
            }
        }
        if (bsum != bsum_negative or mf.flow(N, N + 1) < bsum) return std::make_pair(false, 0);
        mcf.add_supply(N, bsum);
        mcf.add_demand(N + 1, bsum);
        COST ret = mcf.solve();
        potential = mcf.potential();
        potential.resize(N);
        for (int i = 0; i < (int)input.size(); i++) {
            auto &e = input[i];
            CAP d = mcf.get_edge(i).flow;
            f.push_back(e.cost < 0 ? e.hi - d : e.lo + d);
        }
        return {true, cost_bias + ret};
    }
};
template <class C = long long, class W = long long> using BFlow = B_Flow<C, W>;
} // namespace cp
#endif


#include <climits>
namespace cp {
// Minimum cost bipartite b-matching. Parallel offers are independently selectable.
struct QuotaMatching {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> ids;
    };
    explicit QuotaMatching(int n, int m) : left(n, {0, 1}), right(m, {0, 1}) {}
    void reset(int n, int m) { *this = QuotaMatching(n, m); }
    void set_left(int i, int lo, int hi) {
        assert(0 <= lo && lo <= hi);
        left.at(i) = {lo, hi};
    }
    void set_right(int i, int lo, int hi) {
        assert(0 <= lo && lo <= hi);
        right.at(i) = {lo, hi};
    }
    int add(int u, int v, W cost) {
        assert(0 <= u && u < (int)left.size() && 0 <= v && v < (int)right.size());
        offers.push_back({u, v, cost});
        return int(offers.size()) - 1;
    }
    std::optional<Result> work() const { return solve(0, offers.size()); }
    std::optional<Result> work(int k) const {
        assert(k >= 0);
        return solve(k, k);
    }

  private:
    struct Offer {
        int u, v;
        W cost;
    };
    std::vector<std::pair<int, int>> left, right;
    std::vector<Offer> offers;
    std::optional<Result> solve(int lo, int hi) const {
        int n = left.size(), m = right.size(), s = n + m, t = s + 1;
        BFlow<W, __int128> g(t + 1);
        for (auto [u, v, w] : offers) g.arc(u, n + v, 0, 1, w);
        for (int i = 0; i < n; i++) g.arc(s, i, left[i].first, left[i].second, 0);
        for (int i = 0; i < m; i++) g.arc(n + i, t, right[i].first, right[i].second, 0);
        g.arc(t, s, lo, hi, 0);
        auto [ok, w] = g.work();
        if (!ok) return std::nullopt;
        assert(LLONG_MIN <= w && w <= LLONG_MAX);
        Result r{W(w), {}};
        for (int i = 0; i < (int)offers.size(); i++) if (g.f[i]) r.ids.push_back(i);
        return r;
    }
};
} // namespace cp
#endif
