#pragma once
#include <algorithm>
#include <utility>
#include <vector>
#include <numeric>
#include "../ds/unionfind.hpp"

// 有向区间的最小串接环费用 · O(n log n)
// 空输入返回 0。允许反向、重合与零长度区间。返回最小费用，使用 __int128 保存结果。
namespace cp {
inline __int128 interval_cycle_cost(const std::vector<std::pair<long long, long long>> &a) {
    if (a.empty())
        return 0;
    std::vector<long long> x;
    for (auto [l, r] : a) {
        x.push_back(l);
        x.push_back(r);
    }
    std::ranges::sort(x);
    x.erase(std::unique(x.begin(), x.end()), x.end());
    int n = x.size();
    UnionFind uf(n);
    std::vector<int> d(n), order(n - 1);
    auto id = [&](long long v) { return int(std::ranges::lower_bound(x, v) - x.begin()); };
    for (auto [l, r] : a) {
        int i = id(l), j = id(r);
        ++d[i];
        --d[j];
        uf.unite(i, j);
    }
    auto gap = [&](int i) { return __int128(x[i + 1]) - x[i]; };
    __int128 ans = 0, balance = 0;
    for (int i = 0; i < n - 1; ++i) {
        balance += d[i];
        if (balance)
            uf.unite(i, i + 1);
        ans += gap(i) * (balance > 0 ? balance : -balance);
    }
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order, {}, gap);
    for (int i : order)
        if (uf.unite(i, i + 1))
            ans += 2 * gap(i);
    return ans;
}
} // namespace cp
