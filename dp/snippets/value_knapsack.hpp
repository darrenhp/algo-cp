#ifndef CP_DP_VALUE_KNAPSACK_HPP
#define CP_DP_VALUE_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 交换状态与答案 · nΣv
// 容量巨大但总价值小，改存达到价值所需的最小重量。
namespace cp {
template <class W> int value_knapsack(W capacity, const std::vector<std::pair<W, int>> &items) {
    assert(capacity >= W{});
    int sum = 0;
    for (auto [w, v] : items) {
        assert(w >= W{} && v >= 0);
        sum += v;
    }
    std::vector<W> cost(sum + 1);
    std::vector<bool> ok(sum + 1);
    ok[0] = true;
    int best = 0;
    for (auto [w, v] : items) {
        for (int j = best; j >= 0; --j)
            if (ok[j] && w <= capacity - cost[j]) {
                W x = cost[j] + w;
                if (!ok[j + v] || x < cost[j + v]) cost[j + v] = x;
                ok[j + v] = true;
                best = std::max(best, j + v);
            }
    }
    return best;
}
}
#endif
