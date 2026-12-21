#ifndef CPG_GRAPH_BIPARTITE_MATCHING_HPP
#define CPG_GRAPH_BIPARTITE_MATCHING_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/bipartite_matching.hpp
#include "../detail/hopcroft_karp.hpp"
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// 参考并致谢 https://ei1333.github.io/luzhiled/snippets/graph/hopcroft-karp.html
// 返回最大匹配数，输入非二分图时返回 -1。
// 二分图最大匹配 · O((V + E)√V)
// 自动二染色，分层寻找多条增广路。
// 左右两侧分别从 0 开始编号。
namespace cp {
struct BipartiteMatching {
    int V = 0;
    std::vector<std::vector<int>> to;
    std::vector<int> dist;
    std::vector<int> match;
    std::vector<int> color;
    BipartiteMatching() = default;
    BipartiteMatching(int V_) : V(V_), to(V_), match(V_, -1), color(V_, -1) {}

    void add(int u, int v) { add_edge(u, v); }
    void add_edge(int u, int v) {
        assert(u >= 0 and u < V and v >= 0 and v < V);
        to[u].push_back(v);
        to[v].push_back(u);
    }

    bool _color_bfs(int root) {
        color[root] = 0;
        std::vector<int> q{root};
        int lq = 0;
        while (lq < int(q.size())) {
            int now = q[lq++], c = color[now];
            for (auto nxt : to[now]) {
                if (color[nxt] == -1) {
                    color[nxt] = !c;
                    q.push_back(nxt);
                } else if (color[nxt] == c) {
                    return false;
                }
            }
        }
        return true;
    }

    auto work() { return solve(); }
    void reset(int n) { *this = BipartiteMatching(n); }
    std::vector<std::pair<int, int>> pairs() const {
        std::vector<std::pair<int, int>> ans;
        for (int i = 0; i < V; i++) if (i < match[i]) ans.emplace_back(i, match[i]);
        return ans;
    }
    int solve() {
        match.assign(V, -1);
        dist.clear();
        color.assign(V, -1);
        for (int i = 0; i < V; i++) {
            if (color[i] == -1 and !_color_bfs(i)) return -1;
        }
        return cp::detail::hopcroft_karp(to, match, match, dist, color);
    }
    std::vector<int> min_vertex_cover() const {
        assert((int)dist.size() == V);
        std::vector<int> ans;
        for (int u = 0; u < V; u++)
            if (!color[u] ? dist[u] < 0 : match[u] >= 0 && dist[match[u]] >= 0) ans.push_back(u);
        return ans;
    }
    std::vector<int> max_independent_set() const {
        std::vector<bool> covered(V);
        for (int u : min_vertex_cover()) covered[u] = true;
        std::vector<int> ans;
        for (int u = 0; u < V; u++) if (!covered[u]) ans.push_back(u);
        return ans;
    }

    template <class OStream> friend OStream &operator<<(OStream &os, const BipartiteMatching &bm) {
        os << "{N=" << bm.V << ':';
        for (int i = 0; i < bm.V; i++) {
            if (bm.match[i] > i) os << '(' << i << '-' << bm.match[i] << "),";
        }
        return os << '}';
    }
};
}
#endif
