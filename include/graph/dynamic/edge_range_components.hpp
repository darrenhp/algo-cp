#pragma once
#include "incremental_mst.hpp"
#include "../../ds/fenwick.hpp"
// 边序列区间的连通块数 · O((m+q) log(n+m))
// 顶点和边号均为 0 基，询问边范围 [l,r)。允许重边、自环、空区间，按询问输入顺序返回。
namespace cp {
inline std::vector<int> edge_range_components(int n, const std::vector<std::pair<int, int>> &edges,
                                              const std::vector<std::pair<int, int>> &qs) {
    int m = edges.size();
    std::vector<std::vector<int>> at(m + 1);
    for (int i = 0; i < int(qs.size()); ++i) {
        auto [l, r] = qs[i];
        assert(0 <= l && l <= r && r <= m);
        at[r].push_back(i);
    }
    IncrementalMST forest(n);
    Fenwick<int> bit(m);
    std::vector<int> ans(qs.size(), n);
    for (int r = 1; r <= m; ++r) {
        auto [u, v] = edges[r - 1];
        if (u != v) {
            int j = forest.max_edge(u, v);
            if (j >= 0)
                bit.add(j, -1);
            bit.add(r - 1, 1);
        }
        forest.add(u, v, -r);
        for (int i : at[r])
            ans[i] -= bit.sum(qs[i].first, r);
    }
    return ans;
}
} // namespace cp
