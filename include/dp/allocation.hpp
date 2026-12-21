#ifndef CP_DP_ALLOCATION_HPP
#define CP_DP_ALLOCATION_HPP
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

// 凸资源分配 ·  (n+k) log n
// 总预算固定，各项目每多投一单位的代价不减。
namespace cp {
template <class T, class Delta>
std::pair<T, std::vector<int>> allocate_convex(const std::vector<int> &cap, int k, Delta delta) {
    using Item = std::pair<T, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    std::vector<int> x(cap.size());
    for (int i = 0; i < int(cap.size()); ++i)
        if (cap[i]) q.emplace(delta(i, 1), i);
    T sum{};
    for (int t = 0; t < k; ++t) {
        assert(!q.empty());
        auto [cost, i] = q.top();
        q.pop();
        sum += cost;
        if (++x[i] < cap[i]) q.emplace(delta(i, x[i] + 1), i);
    }
    return {sum, x};
}
}
#endif
