#ifndef CPG_EI_GRAPH_SHORTEST_PATH_COMPLEMENT_SHOTEST_PATH_HPP
#define CPG_EI_GRAPH_SHORTEST_PATH_COMPLEMENT_SHOTEST_PATH_HPP
#include "../detail/adj_graph.hpp"
#include <cassert>
// 参考并致谢 ei1333/library/graph/shortest-path/complement-shotest-path.hpp
#include <algorithm>
#include <iterator>
#include <queue>
#include <vector>
// 补图最短路 · 按高度点预处理
// 不显式建立补图，回答无权补图的点对距离。
// 顶点从 0 开始编号。
namespace cp {

template <typename T> struct ComplementShortestPath : AdjGraph<T> {
    using AdjGraph<T>::AdjGraph;
    void reset(int vertices) { *this = ComplementShortestPath(vertices); }
    using AdjGraph<T>::g;

    std::vector<std::vector<T>> dists;

    auto work() { return build(); }
    void build() {
        for (auto &es : g) std::ranges::sort(es, {}, &Edge<T>::to);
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
}
#endif
