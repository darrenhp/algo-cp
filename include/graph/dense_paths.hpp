#pragma once
#include "../ds/dynamic_bitset.hpp"
#include <algorithm>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {
// 稠密图按行存邻接位集。顶点从 0 编号，允许有向边、自环。不可达的距离和前驱为 −1。
// 单源或多源 BFS，O(n⌈n/64⌉)。每行只扫描一次，发现新点时记录前驱。
struct BitsetBFS {
    std::vector<int> dist, parent;
    BitsetBFS(const std::vector<DynamicBitset> &g, int source)
        : BitsetBFS(g, std::vector<int>{source}) {}
    BitsetBFS(const std::vector<DynamicBitset> &g, const std::vector<int> &sources)
        : dist(g.size(), -1), parent(g.size(), -1) {
        int n = g.size();
        auto unseen = ~DynamicBitset(n);
        std::vector<int> q;
        auto discover = [&](int v, int u) {
            unseen.set(v, false);
            dist[v] = u < 0 ? 0 : dist[u] + 1;
            parent[v] = u;
            q.push_back(v);
        };
        for (int s : sources)
            if (unseen.test(s))
                discover(s, -1);
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            g[u].each_intersection(unseen, [&](int v) { discover(v, u); });
        }
    }
};

// O(n²⌈n/64⌉)。默认只计非空路径，对角为真表示顶点在环上（包括自环）。
inline std::vector<DynamicBitset> bitset_closure(std::vector<DynamicBitset> g, bool reflexive = false) {
    int n = g.size();
    for (int u = 0; u < n; ++u) {
        assert(g[u].size() == n);
        if (reflexive)
            g[u].set(u);
    }
    for (int k = 0; k < n; ++k)
        for (int u = 0; u < n; ++u)
            if (g[u].test(k))
                g[u] |= g[k];
    return g;
}

// 全源瓶颈路，返回非空路径上的最小最大边权。greater<> 改求最大最小边权。
// 输入完整方阵，无边和空路径的约定由调用者填入（最小最大值时无边填正无穷）。
// 边按权排序 O(n² log n)，位集传播 O(n²⌈n/64⌉)，空间 O(n²)。
// 参考并致谢 suisen-cp/cp-library-cpp/library/graph/minmax_floyd_warshall.hpp。
template <class T, class Compare = std::less<>>
std::vector<std::vector<T>> bottleneck_paths(const std::vector<std::vector<T>> &cost, Compare cmp = {}) {
    int n = cost.size();
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        assert(int(cost[i].size()) == n);
        for (int j = 0; j < n; ++j)
            edges.emplace_back(i, j);
    }
    std::ranges::sort(edges, cmp, [&](auto e) { return cost[e.first][e.second]; });
    std::vector<DynamicBitset> out(n, DynamicBitset(n)), in = out;
    auto ans = cost;
    for (auto [u, v] : edges) {
        if (out[u].test(v))
            continue;
        // 新增路径恰由 u 的前驱和 v 的后继配对。已有到 v 的路径则整行无需更新。
        auto rows = in[u] & ~in[v];
        rows.set(u);
        auto cols = out[v];
        cols.set(v);
        for (int i = rows.next(0); i < n; i = rows.next(i + 1)) {
            cols.each_intersection(~out[i], [&](int j) {
                ans[i][j] = cost[u][v];
                in[j].set(i);
            });
            out[i] |= cols;
        }
    }
    return ans;
}
} // namespace cp
