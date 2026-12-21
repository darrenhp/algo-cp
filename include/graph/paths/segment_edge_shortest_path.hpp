#ifndef CPG_GRAPH_SEGMENT_EDGE_SHORTEST_PATH_HPP
#define CPG_GRAPH_SEGMENT_EDGE_SHORTEST_PATH_HPP
#include <algorithm>
#include <bit>
#include <cassert>
#include <deque>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// 区间最短路。参考并致谢 hitonanode/cplib-cpp/graph/segment_edge_shortest_path.hpp
// 两棵树共用叶子，每次连边只增加一个中转点和 O(log n) 条边。
// 线段树优化建图 · 每次加边 O(log n)
// 压缩区间到区间的连边，再求非负权最短路。
// 顶点从 0 开始编号。区间边从 [l,r) 指向 [a,b)。
namespace cp {
template <class T = long long> struct SegmentEdgeShortestPath {
    using Edge = std::pair<T, int>;
    int V = 0, h = 1;
    std::vector<T> dist;

    SegmentEdgeShortestPath() = default;
    explicit SegmentEdgeShortestPath(int n) { reset(n); }

    void reset(int n) {
        assert(n >= 0);
        V = n;
        h = std::bit_ceil(unsigned(std::max(n, 1)));
        adj.assign(3*h, {});
        dist.clear();
        for (int child = 2; child < 2*h; ++child) {
            adj[child/2].emplace_back(T{}, child);
            adj[up(child)].emplace_back(T{}, up(child/2));
        }
    }

    // 从 [l,r) 中任一点到 [a,b) 中任一点，费用均为 w。
    void arc(int l, int r, int a, int b, T w) {
        assert(0 <= l && l <= r && r <= V && 0 <= a && a <= b && b <= V && w >= 0);
        if (l == r || a == b) return;
        int mid = adj.size();
        adj.emplace_back();
        cover(l, r, [&](int u) { adj[up(u)].emplace_back(w, mid); });
        cover(a, b, [&](int v) { adj[mid].emplace_back(T{}, v); });
    }
    void add_edge(int l, int r, int a, int b, T w) { arc(l, r, a, b, w); }
    void work(int s) { solve_dijkstra(s); }
    void solve_dijkstra(int s) { run<false>(s); }
    void solve01dfs(int s) { run<true>(s); }

  private:
    std::vector<std::vector<Edge>> adj;
    int up(int i) const { return i < h ? i + 2*h : i; }
    void cover(int l, int r, auto visit) const {
        for (l += h, r += h; l < r; l /= 2, r /= 2) {
            if (l & 1) visit(l++);
            if (r & 1) visit(--r);
        }
    }

    template <bool binary> void run(int s) {
        assert(0 <= s && s < V);
        constexpr T inf = std::numeric_limits<T>::max()/2;
        std::vector<T> d(adj.size(), inf);
        std::deque<Edge> q;
        std::priority_queue<Edge, std::vector<Edge>, std::greater<>> heap;
        auto push = [&](int v, T x, T w) {
            d[v] = x;
            if constexpr (binary) {
                assert(w == 0 || w == 1);
                if (w == 0) q.emplace_front(x, v);
                else q.emplace_back(x, v);
            } else heap.emplace(x, v);
        };
        push(h+s, T{}, T{});
        while (binary ? !q.empty() : !heap.empty()) {
            auto [x, u] = binary ? q.front() : heap.top();
            if constexpr (binary) q.pop_front();
            else heap.pop();
            if (x != d[u]) continue;
            for (auto [w, v] : adj[u])
                if (x < d[v] && w < d[v] - x) push(v, x+w, w);
        }
        dist.assign(d.begin()+h, d.begin()+h+V);
    }
};
}
#endif
