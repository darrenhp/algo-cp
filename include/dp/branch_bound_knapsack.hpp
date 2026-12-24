#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 0/1 背包分支限界。每项为 {重量,价值}，重量非负，允许空集，正价值总和须能用 long long 表示。
// 容量和总价值都大且单位价值差异明显时适用。访问 s 个状态耗时 O((n+s) log(n+1))，最坏指数，空间 O(n)。
inline long long branch_bound_knapsack(long long capacity,
                                       std::vector<std::pair<long long, long long>> items) {
    using I = long long;
    using Wide = __int128;
    assert(capacity >= 0);
    I base = 0;
    std::erase_if(items, [&](auto item) {
        auto [w, v] = item;
        assert(w >= 0);
        if (w == 0 && v > 0)
            base += v;
        return !w || w > capacity || v <= 0;
    });
    std::ranges::sort(
        items, [](auto a, auto b) { return Wide(a.second) * b.first > Wide(b.second) * a.first; });
    int n = items.size();
    std::vector<Wide> weight(n + 1);
    std::vector<I> value(n + 1);
    for (int i = 0; i < n; ++i) {
        weight[i + 1] = weight[i] + items[i].first;
        value[i + 1] = value[i] + items[i].second;
    }
    struct State {
        int i;
        I left, gain;
    };
    std::vector<State> stack{{0, capacity, base}};
    I best = base;
    while (!stack.empty()) {
        auto [i, left, gain] = stack.back();
        stack.pop_back();
        // 贪心装入能整件放下的连续前缀，给出可行下界。下一件允许切分就得到上界。
        auto limit = weight[i] + left;
        int j = int(std::upper_bound(weight.begin() + i, weight.end(), limit) - weight.begin()) - 1;
        I lower = gain + (value[j] - value[i]);
        best = std::max(best, lower);
        if (j == n)
            continue;
        auto [w, v] = items[j];
        if ((limit - weight[j]) * v / w <= best - lower)
            continue;
        // 前缀中第一个装不下的物品后面，可能还有更轻的物品。
        stack.push_back({i + 1, left, gain});
        if (auto [wi, vi] = items[i]; wi <= left)
            stack.push_back({i + 1, left - wi, gain + vi});
    }
    return best;
}
} // namespace cp
