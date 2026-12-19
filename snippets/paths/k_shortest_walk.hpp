#ifndef CPG_K_SHORTEST_WALK
#define CPG_K_SHORTEST_WALK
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
#include <cassert>
#include <climits>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {
// Eppstein with persistent leftist heaps. Walks may repeat vertices and edges.
// Each parallel edge counts separately. All requested lengths must be < INF.
struct KShortestWalk {
    using W = long long;
    static constexpr W INF = LLONG_MAX / 4;
    struct Edge {
        int u, v;
        W w;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<std::vector<int>> out, in;
    void reset(int vertices) { *this = KShortestWalk(vertices); }
    explicit KShortestWalk(int n) : n(n), out(n), in(n) {}
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        cp::detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    int arc(int u, int v, W w) { return add(u, v, w); }
    int add(int u, int v, W w) {
        assert(0 <= w && w < INF);
        int i = edges.size();
        edges.push_back({u, v, w});
        out[u].push_back(i);
        in[v].push_back(i);
        return i;
    }
    std::vector<W> work(int s, int t, int k) const {
        if (k <= 0) return {};
        std::vector<W> d(n, INF);
        std::vector<int> tree(n, -1), order;
        detail::heap_dijkstra(d, {t}, [&](int v, auto relax) {
            order.push_back(v);
            for (int i : in[v]) {
                auto [u, _, w] = edges[i];
                if (relax(u, w)) tree[u] = i;
            }
        });
        if (d[s] == INF) return {};
        std::vector<W> ans{d[s]};
        if (k == 1) return ans;
        struct Node {
            W delta;
            int to, l, r, rank;
        };
        std::vector<Node> heap{{0, 0, 0, 0, 0}};
        auto meld = [&](auto &&self, int a, int b) -> int {
            if (!a || !b) return a ? a : b;
            if (heap[a].delta > heap[b].delta) std::swap(a, b);
            Node x = heap[a];
            x.r = self(self, x.r, b);
            if (heap[x.l].rank < heap[x.r].rank) std::swap(x.l, x.r);
            x.rank = heap[x.r].rank + 1;
            heap.push_back(x);
            return (int)heap.size() - 1;
        };
        // root[u] contains all deviations along the shortest tree path u -> t.
        std::vector<int> root(n);
        for (int u : order) {
            if (u != t) root[u] = root[edges[tree[u]].v];
            for (int i : out[u]) {
                auto [_, v, w] = edges[i];
                if (i == tree[u] || d[v] == INF) continue;
                heap.push_back({d[v] + w - d[u], v, 0, 0, 1});
                root[u] = meld(meld, root[u], (int)heap.size() - 1);
            }
        }
        detail::MinHeap<W> q;
        auto offer = [&](W base, int x) {
            if (x && base + heap[x].delta < INF) q.emplace(base + heap[x].delta, x);
        };
        offer(d[s], root[s]);
        while (!q.empty() && (int)ans.size() < k) {
            auto [len, i] = q.top();
            q.pop();
            ans.push_back(len);
            auto x = heap[i];
            // Replace the last deviation or append another one.
            offer(len - x.delta, x.l);
            offer(len - x.delta, x.r);
            offer(len, root[x.to]);
        }
        return ans;
    }
};
} // namespace cp
#endif
