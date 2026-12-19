#ifndef CPG_VERTEX_CUT
#define CPG_VERTEX_CUT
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
#include <climits>
#include <optional>
namespace cp {
// Minimum cost of deleting internal vertices to block every path s -> t.
struct VertexCut {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> vertices;
    };
    explicit VertexCut(int n) : cost(n, 1) {}
    void reset(int n) { *this = VertexCut(n); }
    void set(int u, W w) {
        assert(w >= 0);
        cost[u] = w;
    }
    void arc(int u, int v) { arcs.emplace_back(u, v); }
    void add(int u, int v) {
        arc(u, v);
        arc(v, u);
    }
    std::optional<Result> work(int s, int t) const { return work(s, t, cost); }
    std::optional<Result> work(int s, int t, const std::vector<W> &prices) const {
        int n = cost.size();
        assert((int)prices.size() == n && 0 <= s && s < n && 0 <= t && t < n && s != t);
        using Cap = __int128;
        Cap inf = 1;
        for (int u = 0; u < n; u++) if (u != s && u != t) {
            assert(prices[u] >= 0);
            inf += prices[u];
        }
        // Use the source's exit and the sink's entrance, bypassing their capacities.
        Dinic<Cap> f(2 * n);
        for (int u = 0; u < n; u++) if (u != s && u != t) f.arc(u, u + n, prices[u]);
        for (auto [u, v] : arcs) if (u != v && v != s && u != t) {
            if (u == s && v == t) return std::nullopt;
            f.arc(u + n, v, inf);
        }
        Cap value = f.flow(s + n, t);
        assert(value <= LLONG_MAX);
        auto side = f.min_cut(s + n);
        Result ans{W(value), {}};
        for (int u = 0; u < n; u++)
            if (u != s && u != t && side[u] && !side[u + n]) ans.vertices.push_back(u);
        return ans;
    }

  private:
    std::vector<W> cost;
    std::vector<std::pair<int, int>> arcs;
};
} // namespace cp
#endif
