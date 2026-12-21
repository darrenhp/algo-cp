#ifndef CP_DP_DEPENDENCY_KNAPSACK_HPP
#define CP_DP_DEPENDENCY_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <vector>

// 依赖背包与 DFS 序 · nW
// 选择节点必须选择全部祖先。
namespace cp {
template <class T>
std::vector<T> dependency_knapsack(int W, const std::vector<int> &parent, const std::vector<int> &weight,
                                   const std::vector<T> &value) {
    int n = parent.size();
    assert(W >= 0 && int(weight.size()) == n && int(value.size()) == n);
    std::vector<std::vector<int>> children(n + 1);
    for (int i = 0; i < n; ++i) {
        assert(weight[i] >= 0 && -1 <= parent[i] && parent[i] < n);
        children[parent[i] < 0 ? n : parent[i]].push_back(i);
    }
    std::vector<int> order, stack{n}, size(n + 1, 1);
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        if (u != n) order.push_back(u);
        for (int v : children[u]) stack.push_back(v);
    }
    assert(int(order.size()) == n);
    std::vector<std::vector<T>> dp(n + 1);
    dp[n].resize(W + 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (parent[u] >= 0) size[parent[u]] += size[u];
        dp[i] = dp[i + size[u]];
        for (int c = weight[u]; c <= W; ++c)
            dp[i][c] = std::max(dp[i][c], value[u] + dp[i + 1][c - weight[u]]);
    }
    return dp[0];
}
}
#endif
