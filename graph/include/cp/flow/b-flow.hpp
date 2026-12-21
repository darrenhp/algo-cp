#ifndef CPG_FLOW_B_FLOW_HPP
#define CPG_FLOW_B_FLOW_HPP
// hitonanode/cplib-cpp/flow/b-flow.hpp
#include "maxflow.hpp"
#include <optional>

#ifndef CPG_FLOW_MCF_COSTSCALING_HPP
#define CPG_FLOW_MCF_COSTSCALING_HPP
// hitonanode/cplib-cpp/flow/mcf_costscaling.hpp
#include <cassert>
#include <vector>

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

#include <algorithm>
#include <vector>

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
