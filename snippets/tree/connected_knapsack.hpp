#ifndef CPG_CONNECTED_KNAPSACK
#define CPG_CONNECTED_KNAPSACK
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <climits>
#include <vector>
namespace cp {
// best[k] = maximum weight of a connected k-vertex set containing the root.
struct ConnectedKnapsack {
    using W = long long;
    static constexpr W neg = LLONG_MIN / 4;
    int n;
    std::vector<W> weight;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = ConnectedKnapsack(vertices); }
    explicit ConnectedKnapsack(int n) : n(n), weight(n), g(n) {}
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<W> work(int k, int root = 0) const {
        assert(k >= 1 && k <= n);
        std::vector<int> par(n, -1), order{root};
        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : g[u]) if (v != par[u]) {
                par[v] = u;
                order.push_back(v);
            }
        }
        std::vector<std::vector<W>> dp(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            auto &a = dp[u];
            a = {neg, weight[u]};
            for (int v : g[u]) if (par[v] == u) {
                auto &b = dp[v];
                int p = a.size() - 1, q = b.size() - 1;
                a.resize(std::min(k, p + q) + 1, neg);
                // Descending order prevents reusing the same child twice.
                for (int x = p; x >= 1; x--)
                    for (int y = 1; y <= q && x + y <= k; y++)
                        a[x + y] = std::max(a[x + y], a[x] + b[y]);
                std::vector<W>().swap(b);
            }
        }
        return dp[root];
    }
};
} // namespace cp
#endif
