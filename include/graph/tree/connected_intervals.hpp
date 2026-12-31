#pragma once
#include "../../ds/actions.hpp"
#include "../../ds/lazy_segtree.hpp"
// 树上连续编号的连通诱导子图 · O(n log n)
// 输入必须是无向森林，顶点从 0 开始。统计区间 [l,r)，包括所有单点。
namespace cp {
inline long long connected_intervals(int n, const std::vector<std::pair<int, int>> &edges) {
    using A = AddMinCountAction<int>;
    LazySegTree<A> t(n, A::e()); // 尚未启用的左端点不参与最小值及计数。
    std::vector<std::vector<int>> prev(n);
    for (auto [u, v] : edges)
        prev[std::max(u, v)].push_back(std::min(u, v));
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        t.set(i, A::leaf(0));
        t.apply(0, i + 1, 1);
        for (int u : prev[i])
            t.apply(0, u + 1, -1);
        ans += t.all_prod().count;
    }
    return ans;
}
} // namespace cp
