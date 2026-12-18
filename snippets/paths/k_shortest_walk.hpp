#ifndef CPG_K_SHORTEST_WALK
#define CPG_K_SHORTEST_WALK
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
    explicit KShortestWalk(int n) : n(n), out(n), in(n) {}
    void add(int u, int v, W w) {
        assert(0 <= w && w < INF);
        int i = edges.size();
        edges.push_back({u, v, w});
        out[u].push_back(i);
        in[v].push_back(i);
    }
    std::vector<W> work(int s, int t, int k) const {
        if (k <= 0)
            return {};
        using P = std::pair<W, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> q;
        std::vector<W> d(n, INF);
        std::vector<int> tree(n, -1), order;
        d[t] = 0;
        q.emplace(0, t);
        while (!q.empty()) {
            auto [dist, v] = q.top();
            q.pop();
            if (dist != d[v])
                continue;
            order.push_back(v);
            for (int i : in[v]) {
                auto [u, _, w] = edges[i];
                // Strict improvement keeps even zero-weight tree edges acyclic.
                if (d[u] > dist + w) {
                    d[u] = dist + w;
                    tree[u] = i;
                    q.emplace(d[u], u);
                }
            }
        }
        if (d[s] == INF)
            return {};
        std::vector<W> ans{d[s]};
        if (k == 1)
            return ans;
        struct Node {
            W delta;
            int to, l, r, rank;
        };
        std::vector<Node> heap{{0, 0, 0, 0, 0}};
        auto meld = [&](auto &&self, int a, int b) -> int {
            if (!a || !b)
                return a ? a : b;
            if (heap[a].delta > heap[b].delta)
                std::swap(a, b);
            Node x = heap[a];
            x.r = self(self, x.r, b);
            if (heap[x.l].rank < heap[x.r].rank)
                std::swap(x.l, x.r);
            x.rank = heap[x.r].rank + 1;
            heap.push_back(x);
            return (int)heap.size() - 1;
        };
        // root[u] contains all deviations along the shortest tree path u -> t.
        std::vector<int> root(n);
        for (int u : order) {
            if (u != t)
                root[u] = root[edges[tree[u]].v];
            for (int i : out[u]) {
                auto [_, v, w] = edges[i];
                if (i == tree[u] || d[v] == INF)
                    continue;
                heap.push_back({d[v] + w - d[u], v, 0, 0, 1});
                root[u] = meld(meld, root[u], (int)heap.size() - 1);
            }
        }
        auto offer = [&](W base, int x) {
            if (x && base + heap[x].delta < INF)
                q.emplace(base + heap[x].delta, x);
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
