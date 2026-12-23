#pragma once
#include <vector>
#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
// 树上独立集背包 · O(nW²)，空间 O(nW)
// 顶点 0 基，输入连通无向树，重量非负。返回 [0,W] 各容量的最优值，无解为 long long 最小值。适合容量不大的题。
namespace cp {
inline std::vector<long long> independent_knapsack(const std::vector<int> &weight,
                                                   const std::vector<long long> &val,
                                                   const std::vector<std::pair<int, int>> &edges,
                                                   int W) {
    int n = weight.size();
    assert(n && int(val.size()) == n && W >= 0);
    using V = std::vector<long long>;
    constexpr auto neg = std::numeric_limits<long long>::lowest();
    std::vector<std::vector<int>> a(n);
    for (auto [u, v] : edges) {
        a[u].push_back(v);
        a[v].push_back(u);
    }
    std::vector<int> order{0}, p(n, -1);
    for (int i = 0; i < int(order.size()); ++i) {
        int u = order[i];
        for (int v : a[u])
            if (v != p[u])
                p[v] = u, order.push_back(v);
    }
    assert(int(order.size()) == n);
    std::vector<V> no(n), yes(n);
    auto merge = [&](V &f, const V &g) {
        V h(std::min<int>(W + 1, f.size() + g.size() - 1), neg);
        for (int i = 0; i < int(f.size()); i++)
            if (f[i] != neg)
                for (int j = 0; j < int(g.size()) && i + j <= W; j++)
                    if (g[j] != neg)
                        h[i + j] = std::max(h[i + j], f[i] + g[j]);
        f.swap(h);
    };
    for (int j = n - 1; j >= 0; --j) {
        int u = order[j];
        no[u] = {0};
        yes[u].assign(std::min(W, weight[u]) + 1, neg);
        if (weight[u] <= W)
            yes[u][weight[u]] = val[u];
        for (int v : a[u])
            if (p[v] == u) {
                merge(yes[u], no[v]);
                no[v].resize(std::max(no[v].size(), yes[v].size()), neg);
                for (int i = 0; i < int(yes[v].size()); i++)
                    no[v][i] = std::max(no[v][i], yes[v][i]);
                merge(no[u], no[v]);
            }
    }
    no[0].resize(W + 1, neg);
    for (int i = 0; i < int(yes[0].size()); ++i)
        no[0][i] = std::max(no[0][i], yes[0][i]);
    return no[0];
}
} // namespace cp
