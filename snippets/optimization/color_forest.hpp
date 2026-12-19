#ifndef CPG_COLOR_FOREST
#define CPG_COLOR_FOREST
#ifndef CPG_COMBINATORIAL_OPT_MATROID_INTERSECTION_HPP
#define CPG_COMBINATORIAL_OPT_MATROID_INTERSECTION_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroid_intersection.hpp
#ifndef CPG_GRAPH_SHORTEST_PATH_HPP
#define CPG_GRAPH_SHORTEST_PATH_HPP
// hitonanode/cplib-cpp/graph/shortest_path.hpp
#ifndef CPG_ARC_INPUT
#define CPG_ARC_INPUT
#include <iostream>
namespace cp::detail {
template <class W, class Graph>
void read_arcs(Graph &g, int m, bool weighted, int base, std::istream &in) {
    for (int i = 0; i < m; i++) {
        int u, v;
        W w = 1;
        if (!(in >> u >> v) || (weighted && !(in >> w))) return;
        g.arc(u - base, v - base, w);
    }
}
} // namespace cp::detail
#endif
#ifndef CPG_DIJKSTRA
#define CPG_DIJKSTRA
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
namespace cp::detail {
template <class W>
using MinHeap = std::priority_queue<std::pair<W, int>, std::vector<std::pair<W, int>>,
                                    std::greater<std::pair<W, int>>>;

// d starts at infinity. Each settled vertex is scanned once. Updating parents
// only on strict improvements prevents cycles even along zero-cost arcs.
template <class W, class Heap = MinHeap<W>, class Scan>
void heap_dijkstra(std::vector<W> &d, const std::vector<int> &sources, Scan scan, int target = -1) {
    Heap q;
    for (int s : sources) {
        assert(0 <= s && s < (int)d.size());
        if (d[s] == 0) continue;
        d[s] = 0;
        q.emplace(0, s);
    }
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (d[u] != du) continue;
        if (u == target) break;
        scan(u, [&](int v, W w) {
            assert(w >= 0);
            if (d[v] <= du || w >= d[v] - du) return false;
            d[v] = du + w;
            q.emplace(d[v], v);
            return true;
        });
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <deque>
#include <fstream>
#include <functional>
#include <limits>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {
template <typename T, T INF = std::numeric_limits<T>::max() / 2, int INVALID = -1>
struct shortest_path {
    int V, E;
    bool single_positive_weight;
    T wmin, wmax;

    struct Arc {
        int to, id;
        T w;
    };
    std::vector<Arc> tos;
    std::vector<int> ids;
    int next_id = 0;
    std::vector<int> head;
    std::vector<std::tuple<int, int, T>> edges;

    void build_() {
        if (int(tos.size()) == E and int(head.size()) == V + 1) return;
        tos.resize(E);
        head.assign(V + 1, 0);
        for (const auto &e : edges) ++head[std::get<0>(e) + 1];
        for (int i = 0; i < V; ++i) head[i + 1] += head[i];
        auto cur = head;
        for (int i = 0; i < E; ++i) {
            auto [u, v, w] = edges[i];
            tos[cur[u]++] = {v, ids[i], w};
        }
    }

    void reset(int vertices) { *this = shortest_path(vertices); }
    shortest_path(int V = 0) : V(V), E(0), single_positive_weight(true), wmin(0), wmax(0) {}
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        cp::detail::read_arcs<T>(*this, m, weighted, base, in);
    }
    int arc(int u, int v, T w = 1) { return add_edge(u, v, w); }
    int add(int u, int v, T w = 1) { return add_bi_edge(u, v, w); }
    // false means a negative cycle is reachable from s; discard the labels.
    bool work(int s, int t = INVALID) {
        if (wmin < 0) return bellman_ford(s, V);
        solve(s, t);
        return true;
    }
    bool reachable(int v) const { return dist[v] != INF; }
    std::vector<int> path(int v) const { return retrieve_path(v); }
    std::vector<int> edge_path(int v) const {
        auto vertices = path(v);
        std::vector<int> result;
        for (int i = 1; i < (int)vertices.size(); ++i) result.push_back(pe[vertices[i]]);
        return result;
    }
    int add_edge(int s, int t, T w) {
        append(s, t, w, next_id);
        return next_id++;
    }
    int add_bi_edge(int u, int v, T w) {
        append(u, v, w, next_id);
        append(v, u, w, next_id);
        return next_id++;
    }

  private:
    void append(int s, int t, T w, int id) {
        ids.push_back(id);
        assert(0 <= s and s < V);
        assert(0 <= t and t < V);
        edges.emplace_back(s, t, w);
        ++E;
        if (w > 0 and wmax > 0 and wmax != w) single_positive_weight = false;
        wmin = std::min(wmin, w);
        wmax = std::max(wmax, w);
    }

    void init() {
        build_();
        dist.assign(V, INF);
        prev.assign(V, INVALID);
        pe.assign(V, -1);
    }
    void record(int u, const Arc &e) {
        prev[e.to] = u;
        pe[e.to] = e.id;
    }
    bool relax(int u, const Arc &e) {
        if (dist[u] == INF) return false;
        if (e.w >= 0 && dist[u] >= 0 && e.w >= INF - dist[u]) return false;
        T d = dist[u] + e.w;
        if (d >= dist[e.to]) return false;
        dist[e.to] = d;
        record(u, e);
        return true;
    }

  public:
    std::vector<T> dist;
    std::vector<int> prev, pe;

    // Dijkstra algorithm
    // - Requirement: wmin >= 0
    // - Complexity: O(E log E)
    using Pque = cp::detail::MinHeap<T>;
    template <class Heap = Pque> void dijkstra(int s, int t = INVALID) {
        init();
        cp::detail::heap_dijkstra<T, Heap>(
            dist, {s},
            [&](int u, auto relax) {
                for (int i = head[u]; i < head[u + 1]; i++) {
                    auto &e = tos[i];
                    if (relax(e.to, e.w)) record(u, e);
                }
            },
            t);
    }

    // Dijkstra algorithm
    // - Requirement: wmin >= 0
    // - Complexity: O(V^2 + E)
    void dijkstra_vquad(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<char> fixed(V, false);
        while (true) {
            int r = INVALID;
            T dr = INF;
            for (int i = 0; i < V; i++) {
                if (!fixed[i] and dist[i] < dr) r = i, dr = dist[i];
            }
            if (r == INVALID or r == t) break;
            fixed[r] = true;
            for (int e = head[r]; e < head[r + 1]; ++e) relax(r, tos[e]);
        }
    }

    // Bellman-Ford algorithm
    // - Requirement: no negative loop
    // - Complexity: O(VE)
    bool bellman_ford(int s, int nb_loop) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        for (int l = 0; l < nb_loop; l++) {
            bool upd = false;
            for (int v = 0; v < V; v++) {
                if (dist[v] == INF) continue;
                for (int e = head[v]; e < head[v + 1]; ++e) upd |= relax(v, tos[e]);
            }
            if (!upd) return true;
        }
        return false;
    }

    // Bellman-ford algorithm using deque
    // - Requirement: no negative loop
    // - Complexity: O(VE)
    void spfa(int s) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::deque<int> q;
        std::vector<char> in_queue(V);
        q.push_back(s), in_queue[s] = 1;
        while (!q.empty()) {
            int now = q.front();
            q.pop_front(), in_queue[now] = 0;
            for (int e = head[now]; e < head[now + 1]; ++e) {
                const auto &nx = tos[e];
                int nxt = nx.to;
                if (relax(now, nx)) {
                    T dnx = dist[nxt];
                    if (!in_queue[nxt]) {
                        if (q.size() and dnx < dist[q.front()]) { // Small label first optimization
                            q.push_front(nxt);
                        } else {
                            q.push_back(nxt);
                        }
                        in_queue[nxt] = 1;
                    }
                }
            }
        }
    }

    // 01-BFS
    // - Requirement: all weights must be 0 or w (positive constant).
    // - Complexity: O(V + E)
    void zero_one_bfs(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<int> q(V * 4);
        int ql = V * 2, qr = V * 2;
        q[qr++] = s;
        while (ql < qr) {
            int v = q[ql++];
            if (v == t) return;
            for (int e = head[v]; e < head[v + 1]; ++e) {
                const auto &nx = tos[e];
                if (relax(v, nx)) {
                    if (nx.w) {
                        q[qr++] = nx.to;
                    } else {
                        q[--ql] = nx.to;
                    }
                }
            }
        }
    }

    // Dial's algorithm
    // - Requirement: wmin >= 0
    // - Complexity: O(wmax * V + E)
    void dial(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<std::vector<std::pair<int, T>>> q(wmax + 1);
        q[0].emplace_back(s, dist[s]);
        int ninq = 1;

        int cur = 0;
        T dcur = 0;
        for (; ninq; ++cur, ++dcur) {
            if (cur == wmax + 1) cur = 0;
            while (!q[cur].empty()) {
                int v = q[cur].back().first;
                T dnow = q[cur].back().second;
                q[cur].pop_back(), --ninq;
                if (v == t) return;
                if (dist[v] < dnow) continue;

                for (int e = head[v]; e < head[v + 1]; ++e) {
                    const auto &nx = tos[e];
                    if (relax(v, nx)) {
                        T dnx = dist[nx.to];
                        int nxtcur = cur + int(nx.w);
                        if (nxtcur >= int(q.size())) nxtcur -= q.size();
                        q[nxtcur].emplace_back(nx.to, dnx), ++ninq;
                    }
                }
            }
        }
    }

    // Solver for DAG
    // - Requirement: graph is DAG
    // - Complexity: O(V + E)
    bool dag_solver(int s) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        // Kahn order on the reachable subgraph only, including cycles back to s.
        std::vector<int> indeg(V), q{s};
        std::vector<bool> seen(V);
        seen[s] = true;
        for (int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];
            for (int j = head[u]; j < head[u + 1]; ++j) {
                int v = tos[j].to;
                ++indeg[v];
                if (!seen[v]) seen[v] = true, q.push_back(v);
            }
        }
        if (indeg[s]) return false;
        int count = q.size();
        q.resize(1);
        for (int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];
            for (int j = head[u]; j < head[u + 1]; ++j) {
                relax(u, tos[j]);
                int v = tos[j].to;
                if (--indeg[v] == 0) q.push_back(v);
            }
        }
        return (int)q.size() == count;
    }

    // Retrieve a sequence of vertex ids that represents shortest path [s, ..., goal]
    // If not reachable to goal, return {}
    std::vector<int> retrieve_path(int goal) const {
        assert(int(prev.size()) == V);
        assert(0 <= goal and goal < V);
        if (dist[goal] == INF) return {};
        std::vector<int> ret{goal};
        while (prev[goal] != INVALID) {
            if ((int)ret.size() >= V) return {}; // reachable negative cycle
            goal = prev[goal];
            ret.push_back(goal);
        }
        std::reverse(ret.begin(), ret.end());
        return ret;
    }

    void solve(int s, int t = INVALID) {
        if (wmin >= 0) {
            if (single_positive_weight) {
                zero_one_bfs(s, t);
            } else if (wmax <= 10) {
                dial(s, t);
            } else {
                if ((long long)V * V < 16LL * E) {
                    dijkstra_vquad(s, t);
                } else {
                    dijkstra(s, t);
                }
            }
        } else {
            bellman_ford(s, V);
        }
    }

    // Warshall-Floyd algorithm
    // - Requirement: no negative loop
    // - Complexity: O(E + V^3)
    std::vector<std::vector<T>> floyd_warshall() {
        build_();
        std::vector<std::vector<T>> dist2d(V, std::vector<T>(V, INF));
        for (int i = 0; i < V; ++i) dist2d[i][i] = 0;
        for (auto [u, v, w] : edges) dist2d[u][v] = std::min(dist2d[u][v], w);
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                if (dist2d[i][k] == INF) continue;
                for (int j = 0; j < V; j++) {
                    if (dist2d[k][j] == INF) continue;
                    dist2d[i][j] = std::min(dist2d[i][j], dist2d[i][k] + dist2d[k][j]);
                }
            }
        }
        return dist2d;
    }

    void to_dot(std::string filename = "shortest_path") const {
        std::ofstream ss(filename + ".DOT");
        ss << "digraph{\n";
        for (const auto &[u, v, w] : edges) ss << u << "->" << v << " [label=" << w << "];\n";
        ss << "}\n";
        ss.close();
        return;
    }
};
template <class T = long long> using ShortestPath = shortest_path<T>;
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
#include <vector>

// Find minimum weight augmenting path of matroid intersection.
// m1, m2: matroids
// I: independent set (will be updated if augmenting path is found)
//
// Return `true` iff augmenting path is found.
// Complexity: O(Cn + n^2) (C: circuit query)
namespace cp {
template <class Matroid1, class Matroid2, class T = int>
bool matroid_intersection_augment(Matroid1 &m1, Matroid2 &m2, std::vector<bool> &I,
                                  const std::vector<T> &weights = {}) {
    const int n = m1.size();
    assert(m2.size() == n);
    assert((int)I.size() == n);

    auto weight = [&](int e) { return weights.empty() ? T() : weights.at(e) * (n + 1); };

    const int gs = n, gt = n + 1;
    shortest_path<T> sssp(n + 2);
    m1.set(I);
    m2.set(I);
    for (int e = 0; e < n; ++e) {
        if (I.at(e)) continue;
        auto c1 = m1.circuit(e), c2 = m2.circuit(e);
        if (c1.empty()) sssp.add_edge(e, gt, T());
        for (int f : c1) {
            if (f != e) sssp.add_edge(e, f, -weight(f) + T(1));
        }
        if (c2.empty()) sssp.add_edge(gs, e, weight(e) + T(1));
        for (int f : c2) {
            if (f != e) sssp.add_edge(f, e, weight(e) + T(1));
        }
    }
    sssp.solve(gs, gt);

    if (auto aug_path = sssp.retrieve_path(gt); aug_path.empty()) {
        return false;
    } else {
        for (auto e : aug_path) {
            if (e != gs and e != gt) I.at(e) = !I.at(e);
        }
        return true;
    }
}

// Minimum weight matroid intersection solver
// Algorithm based on http://dopal.cs.uec.ac.jp/okamotoy/lect/2015/matroid/
// Complexity: O(Cn^2 + n^3) (C : circuit query, non-weighted)
template <class Matroid1, class Matroid2, class T = int>
std::vector<bool> MatroidIntersection(Matroid1 matroid1, Matroid2 matroid2,
                                      std::vector<T> weights = {}) {
    const int n = matroid1.size();
    assert(matroid2.size() == n);
    assert(weights.empty() or (int) weights.size() == n);

    std::vector<bool> I(n);

    if (weights.empty()) {
        matroid1.set(I);
        matroid2.set(I);
        for (int e = 0; e < n; ++e) {
            if (matroid1.circuit(e).empty() and matroid2.circuit(e).empty()) {
                I.at(e) = true;
                matroid1.set(I);
                matroid2.set(I);
            }
        }
    }

    while (matroid_intersection_augment(matroid1, matroid2, I, weights)) {
    }
    return I;
}
} // namespace cp
#endif
#ifndef CPG_COMBINATORIAL_OPT_MATROIDS_GRAPHIC_MATROID_HPP
#define CPG_COMBINATORIAL_OPT_MATROIDS_GRAPHIC_MATROID_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroids/graphic_matroid.hpp
#include <cassert>
#include <utility>
#include <vector>

// GraphicMatroid: subgraph of undirected graphs, without loops
namespace cp {
class GraphicMatroid {
    using Vertex = int;
    using Element = int;
    int M;
    int V; // # of vertices of graph
    std::vector<std::vector<std::pair<Vertex, Element>>> to;
    std::vector<std::pair<Vertex, Vertex>> edges;
    std::vector<Element> backtrack;
    std::vector<Vertex> vprev;
    std::vector<int> depth, root;

  public:
    GraphicMatroid(int V, const std::vector<std::pair<Vertex, Vertex>> &edges_)
        : M(edges_.size()), V(V), to(V), edges(edges_) {
        for (int e = 0; e < int(edges_.size()); e++) {
            int u = edges_[e].first, v = edges_[e].second;
            assert(0 <= u and u < V);
            assert(0 <= v and v < V);
            if (u != v) {
                to[u].emplace_back(v, e);
                to[v].emplace_back(u, e);
            }
        }
    }
    int size() const { return M; }

    std::vector<Vertex> que;
    template <class State> void set(State I) {
        assert(int(I.size()) == M);
        backtrack.assign(V, -1);
        vprev.assign(V, -1);
        depth.assign(V, -1);
        root.assign(V, -1);
        que.resize(V);
        int qb = 0, qe = 0;
        for (Vertex i = 0; i < V; i++) {
            if (backtrack[i] >= 0) continue;
            que[qb = 0] = i, qe = 1, depth[i] = 0;
            while (qb < qe) {
                Vertex now = que[qb++];
                root[now] = i;
                for (auto nxt : to[now]) {
                    if (depth[nxt.first] < 0 and I[nxt.second]) {
                        backtrack[nxt.first] = nxt.second;
                        vprev[nxt.first] = now;
                        depth[nxt.first] = depth[now] + 1;
                        que[qe++] = nxt.first;
                    }
                }
            }
        }
    }

    std::vector<Element> circuit(const Element e) const {
        assert(0 <= e and e < M);
        Vertex s = edges[e].first, t = edges[e].second;
        if (root[s] != root[t]) return {};
        std::vector<Element> ret{e};
        auto step = [&](Vertex &i) { ret.push_back(backtrack[i]), i = vprev[i]; };
        int ddepth = depth[s] - depth[t];
        for (; ddepth > 0; --ddepth) step(s);
        for (; ddepth < 0; ++ddepth) step(t);
        while (s != t) step(s), step(t);
        return ret;
    }
};
} // namespace cp
#endif
#ifndef CPG_COMBINATORIAL_OPT_MATROIDS_PARTITION_MATROID_HPP
#define CPG_COMBINATORIAL_OPT_MATROIDS_PARTITION_MATROID_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroids/partition_matroid.hpp
#include <cassert>
#include <vector>

// Partition matroid (partitional matroid) : direct sum of uniform matroids
namespace cp {
class PartitionMatroid {
    using Element = int;
    int M;
    std::vector<std::vector<Element>> parts;
    std::vector<int> belong, R;
    std::vector<int> cnt;
    std::vector<std::vector<Element>> circuits;

  public:
    // parts: partition of [0, 1, ..., M - 1]
    // R: only R[i] elements from parts[i] can be chosen for each i.
    PartitionMatroid(int M, const std::vector<std::vector<int>> &parts_, const std::vector<int> &R_)
        : M(M), parts(parts_), belong(M, -1), R(R_) {
        assert(parts.size() == R.size());
        for (int i = 0; i < int(parts.size()); i++) {
            for (Element e : parts[i]) belong[e] = i;
        }
        for (Element e = 0; e < M; e++) {
            // assert(belong[e] != -1);
            if (belong[e] == -1) {
                belong[e] = parts.size();
                parts.push_back({e});
                R.push_back(1);
            }
        }
    }
    int size() const { return M; }

    template <class State> void set(const State &I) {
        cnt = R;
        for (int e = 0; e < M; e++) {
            if (I[e]) cnt[belong[e]]--;
        }
        circuits.assign(cnt.size(), {});
        for (int e = 0; e < M; e++) {
            if (I[e] and cnt[belong[e]] == 0) circuits[belong[e]].push_back(e);
        }
    }

    std::vector<Element> circuit(const Element e) const {
        assert(0 <= e and e < M);
        int p = belong[e];
        if (cnt[p] == 0) {
            auto ret = circuits[p];
            ret.push_back(e);
            return ret;
        }
        return {};
    }
};
} // namespace cp
#endif


#include <climits>
namespace cp {
// Maximum cardinality first, then minimum cost subject to per-color upper bounds.
struct ColorForest {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> ids;
        int components;
    };
    explicit ColorForest(int n, int colors) : n(n), groups(colors), limit(colors, 1) {}
    void reset(int n, int colors) { *this = ColorForest(n, colors); }
    void set_limit(int color, int k) {
        assert(k >= 0);
        limit.at(color) = k;
    }
    int add(int u, int v, int color, W cost = 0) {
        int id = edges.size();
        groups.at(color).push_back(id);
        edges.emplace_back(u, v);
        weights.push_back(cost);
        return id;
    }
    Result work() const {
        int m = edges.size();
        GraphicMatroid forest(n, edges);
        PartitionMatroid quota(m, groups, limit);
        std::vector<bool> take(m);
        while (matroid_intersection_augment(forest, quota, take, weights)) {
        }
        __int128 total = 0;
        Result r{0, {}, n};
        for (int i = 0; i < m; i++) if (take[i]) {
            r.ids.push_back(i);
            total += weights[i];
            --r.components;
        }
        assert(LLONG_MIN <= total && total <= LLONG_MAX);
        r.cost = W(total);
        return r;
    }

  private:
    int n;
    std::vector<std::vector<int>> groups;
    std::vector<int> limit;
    std::vector<std::pair<int, int>> edges;
    std::vector<__int128> weights;
};
} // namespace cp
#endif
