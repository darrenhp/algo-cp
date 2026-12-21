#ifndef CP_DP_DESCENDANT_DP_HPP
#define CP_DP_DESCENDANT_DP_HPP
#include <cassert>
#include <utility>
#include <vector>

// 子树直线与启发式合并 · n log² n
// 每个非叶节点可跳到后代 j，代价 aᵢbⱼ，最终到叶子。
// 顶点从 0 开始编号。
namespace cp {
template <class T, class Bag, class Query, class Insert>
std::vector<T> descendant_dp(const std::vector<int> &parent, const std::vector<int> &order, Query query,
                             Insert insert) {
    int n = parent.size();
    assert(int(order.size()) == n);
    std::vector<Bag> bag(n);
    std::vector<std::vector<int>> ids(n);
    std::vector<T> dp(n);
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i], p = parent[v];
        dp[v] = query(v, std::as_const(bag[v]), ids[v].empty());
        if (p < 0) continue;
        insert(bag[v], v, dp[v]);
        ids[v].push_back(v);
        if (ids[p].size() < ids[v].size()) {
            std::swap(bag[p], bag[v]);
            ids[p].swap(ids[v]);
        }
        for (int u : ids[v]) {
            insert(bag[p], u, dp[u]);
            ids[p].push_back(u);
        }
        bag[v] = Bag{};
        std::vector<int>().swap(ids[v]);
    }
    return dp;
}
}
#endif
