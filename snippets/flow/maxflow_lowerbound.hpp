#ifndef CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
#define CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
// hitonanode/cplib-cpp/flow/maxflow_lowerbound.hpp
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
#include <algorithm>
#include <cassert>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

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

        level.assign(_n, 0), iter.assign(_n, 0);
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

#include <cassert>
#include <limits>
#include <vector>

// MaxFlow with lower bound
// https://snuke.hatenablog.com/entry/2016/07/10/043918
// https://ei1333.github.io/library/graph/flow/maxflow-lower-bound.cpp
// All s-t values are nonnegative. Rebuild from the original bounds each time.
namespace cp {
template <typename Cap> struct MaxFlowLowerBound {
    using Maxflow = mf_graph<Cap>;
    int N;
    Maxflow mf;
    std::vector<Cap> in;
    MaxFlowLowerBound(int N = 0) : N(N), mf(N + 2), in(N) {}

    struct Input {
        int u, v;
        Cap lo, hi;
    };
    std::vector<Input> input;
    void reset(int n) { *this = MaxFlowLowerBound(n); }

    int arc(int u, int v, Cap lo, Cap hi) { return add_edge(u, v, lo, hi); }
    int add_edge(int from, int to, Cap cap_lo, Cap cap_hi) {
        assert(0 <= from and from < N);
        assert(0 <= to and to < N);
        assert(0 <= cap_lo and cap_lo <= cap_hi);
        in[from] -= cap_lo;
        in[to] += cap_lo;
        input.push_back({from, to, cap_lo, cap_hi});
        return (int)input.size() - 1;
    }

    bool feasible() { return prepare(-1, -1) >= 0; }
    Cap flow(int s, int t) {
        Cap base = start(s, t);
        if (base < 0) return -1;
        return base + mf.flow(s, t, std::numeric_limits<Cap>::max() - base);
    }
    Cap min_flow(int s, int t) {
        Cap base = start(s, t);
        if (base < 0) return -1;
        return base - mf.flow(t, s, base);
    }
    bool exact(int s, int t, Cap k) {
        assert(k >= 0);
        Cap base = start(s, t);
        if (base < 0) return false;
        if (base > k) return mf.flow(t, s, base - k) == base - k;
        return mf.flow(s, t, k - base) == k - base;
    }

    typename Maxflow::edge get_edge(int i) {
        Cap lo = input.at(i).lo;
        auto ret = mf.get_edge(i);
        ret.cap += lo;
        ret.flow += lo;
        return ret;
    }

    std::vector<typename Maxflow::edge> edges() {
        std::vector<typename Maxflow::edge> result;
        for (int i = 0; i < int(input.size()); ++i) result.push_back(get_edge(i));
        return result;
    }

  private:
    Cap start(int s, int t) {
        assert(0 <= s && s < N && 0 <= t && t < N && s != t);
        return prepare(s, t);
    }
    Cap prepare(int s, int t) {
        static_assert(std::numeric_limits<Cap>::is_signed);
        mf.reset(N + 2);
        for (auto [u, v, lo, hi] : input) mf.arc(u, v, hi - lo);
        Cap sum = 0;
        for (int i = 0; i < N; i++) {
            if (in[i] > 0) {
                mf.arc(N, i, in[i]);
                sum += in[i];
            }
            if (in[i] < 0) mf.arc(i, N + 1, -in[i]);
        }
        int back = s < 0 ? -1 : mf.arc(t, s, std::numeric_limits<Cap>::max());
        if (mf.flow(N, N + 1) < sum) return -1;
        if (back < 0) return 0;
        // Saturated super-terminal edges cannot carry any further s-t augmentation.
        Cap base = mf.get_edge(back).flow;
        mf.change_edge(back, 0, 0);
        return base;
    }
};
template <class T = long long> using BoundedFlow = MaxFlowLowerBound<T>;
} // namespace cp
#endif
