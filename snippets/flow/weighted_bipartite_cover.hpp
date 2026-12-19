#ifndef CPG_WEIGHTED_BIPARTITE_COVER
#define CPG_WEIGHTED_BIPARTITE_COVER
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

#ifndef CPG_MAX_CLOSURE
#define CPG_MAX_CLOSURE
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


#include <climits>
namespace cp {

// Picking u forces picking v. Only the optimum must fit in signed 64 bits.
struct MaxClosure {
    using W = long long;
    int n;
    std::vector<W> weight;
    std::vector<std::pair<int, int>> deps;
    void reset(int vertices) { *this = MaxClosure(vertices); }
    explicit MaxClosure(int n) : n(n), weight(n) {}
    void set(int u, W w) { weight[u] = w; }
    int node(W w) {
        weight.push_back(w);
        return n++;
    }
    void imply(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        deps.emplace_back(u, v);
    }
    // A project earns its profit when selected and needs every prerequisite.
    int project(W profit, const std::vector<int> &prerequisites) {
        int u = node(profit);
        for (int v : prerequisites) imply(u, v);
        return u;
    }
    std::pair<W, std::vector<int>> work() const {
        assert((int)weight.size() == n);
        using Cap = __int128;
        Dinic<Cap> f(n + 2);
        Cap total = 0;
        for (int i = 0; i < n; i++) {
            Cap w = weight[i];
            if (w > 0) {
                f.arc(n, i, w);
                total += w;
            }
            if (w < 0) f.arc(i, n + 1, -w);
        }
        for (auto [u, v] : deps) if (u != v) f.arc(u, v, total + 1);
        Cap value = total - f.flow(n, n + 1);
        assert(value <= LLONG_MAX);
        // Residual source side is the smallest minimum cut. If value=0 it is empty.
        auto side = f.min_cut(n);
        std::vector<int> picked;
        for (int i = 0; i < n; i++) if (side[i]) picked.push_back(i);
        return {W(value), std::move(picked)};
    }
};
} // namespace cp
#endif
namespace cp {
// Each side is independently 0-based, including both returned certificates.
struct WeightedBipartiteCover {
    using W = long long;
    using Sides = std::pair<std::vector<int>, std::vector<int>>;
    struct Result {
        W cost, independent_weight;
        Sides cover, independent;
    };
    int n, m;
    explicit WeightedBipartiteCover(int n, int m) : n(n), m(m) {}
    void reset(int n, int m) { *this = WeightedBipartiteCover(n, m); }
    void add(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < m);
        edges.emplace_back(u, v);
    }
    Result work(const std::vector<W> &left, const std::vector<W> &right) const {
        assert((int)left.size() == n && (int)right.size() == m);
        // A selected left vertex is outside the cover and forces all neighbors in.
        MaxClosure g(n + m);
        __int128 a = 0, b = 0;
        for (int i = 0; i < n; i++) {
            assert(left[i] >= 0);
            a += left[i];
            g.weight[i] = left[i];
        }
        for (int i = 0; i < m; i++) {
            assert(right[i] >= 0);
            b += right[i];
            g.weight[n + i] = -right[i];
        }
        for (auto [u, v] : edges) g.imply(u, n + v);
        auto [gain, ids] = g.work();
        assert(a - gain <= LLONG_MAX && b + gain <= LLONG_MAX);
        Result ans{W(a - gain), W(b + gain), {}, {}};
        std::vector<bool> chosen(n + m);
        for (int i : ids) chosen[i] = true;
        for (int i = 0; i < n; i++) (chosen[i] ? ans.independent : ans.cover).first.push_back(i);
        for (int i = 0; i < m; i++)
            (chosen[n + i] ? ans.cover : ans.independent).second.push_back(i);
        return ans;
    }

  private:
    std::vector<std::pair<int, int>> edges;
};
} // namespace cp
#endif
