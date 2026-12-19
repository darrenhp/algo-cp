#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_SHORTEST_PATH_COMPLEMENT_SHOTEST_PATH_HPP
#define CPG_EI_GRAPH_SHORTEST_PATH_COMPLEMENT_SHOTEST_PATH_HPP
// Adapted from ei1333/library/graph/shortest-path/complement-shotest-path.hpp (Unlicense)
#include <algorithm>
#include <iterator>
#include <queue>
#include <vector>
namespace cp {
/**
 * @brief Complement-Shortest-Path(補グラフ最短路)
 */
template <typename T> struct ComplementShortestPath : AdjGraph<T> {
    using AdjGraph<T>::AdjGraph;
    void reset(int vertices) { *this = ComplementShortestPath(vertices); }
    using AdjGraph<T>::g;

    std::vector<std::vector<T>> dists;

    auto work() { return build(); }
    void build() {
        for (auto &es : g) {
            std::sort(std::begin(es), std::end(es),
                      [&](const Edge<T> &a, const Edge<T> &b) { return a.to < b.to; });
        }
        const int N = (int)g.size();
        dists.resize(N);
        for (int i = 0; i < N; i++) {
            if ((int)g[i].size() >= N / 2 - 1) {
                dists[i] = complement_bfs(i);
            }
        }
    }

    T query(int s, int t) const {
        if (s == t) return 0;
        if (!dists[s].empty()) {
            return dists[s][t];
        } else if (!dists[t].empty()) {
            return dists[t][s];
        } else if ([&]() -> bool {
                       int ok = 0, ng = (int)g[s].size();
                       while (ng - ok > 1) {
                           int mid = (ok + ng) >> 1;
                           if (g[s][mid].to <= t)
                               ok = mid;
                           else
                               ng = mid;
                       }
                       return ok < (int)g[s].size() and g[s][ok].to == t;
                   }()) {
            return 2;
        } else {
            return 1;
        }
    }

    std::vector<T> complement_bfs(int s) {
        std::vector<T> dist(g.size(), -1);
        std::queue<int> que;
        dist[s] = 0;
        que.emplace(s);
        std::vector<int> not_visited;
        for (int i = 0; i < g.size(); i++) {
            if (s != i) {
                not_visited.emplace_back(i);
            }
        }
        while (!que.empty()) {
            int idx = que.front();
            que.pop();
            int ptr = 0;
            std::vector<int> nxt_visited;
            for (auto &to : not_visited) {
                while (ptr < (int)g[idx].size() and g[idx][ptr].to < to) {
                    ++ptr;
                }
                if (ptr < (int)g[idx].size() and to == g[idx][ptr].to) {
                    nxt_visited.emplace_back(to);
                } else {
                    dist[to] = dist[idx] + 1;
                    que.emplace(to);
                }
            }
            not_visited = std::move(nxt_visited);
        }
        return dist;
    }
};
} // namespace cp
#endif
