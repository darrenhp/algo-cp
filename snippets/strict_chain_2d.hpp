#ifndef CP_DP_LIS_HPP
#define CP_DP_LIS_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Indices of one longest strictly increasing (or nondecreasing) subsequence.
template <class Key>
std::vector<int> lis_indices_by(int n, Key &&key, bool strict = true) {
    std::vector<int> tail, prev(n, -1);
    for (int i = 0; i < n; ++i) {
        auto it = std::partition_point(tail.begin(), tail.end(), [&](int j) {
            return strict ? key(j) < key(i) : !(key(i) < key(j));
        });
        if (it != tail.begin()) prev[i] = it[-1];
        if (it == tail.end()) tail.push_back(i);
        else *it = i;
    }
    std::vector<int> ans;
    for (int i = tail.empty() ? -1 : tail.back(); i >= 0; i = prev[i])
        ans.push_back(i);
    std::reverse(ans.begin(), ans.end());
    return ans;
}

template <class T>
std::vector<int> lis_indices(const std::vector<T> &a, bool strict = true) {
    return lis_indices_by(a.size(), [&](int i) -> decltype(auto) { return a[i]; }, strict);
}
} // namespace cp
#endif
#ifndef CP_DP_STRICT_CHAIN_2D_HPP
#define CP_DP_STRICT_CHAIN_2D_HPP
#include <functional>
#include <numeric>
#include <ranges>
#include <vector>

namespace cp {
// C++23. Original indices of a longest chain strictly increasing in both keys.
// O(n log n) time, O(n) memory. Only indices move, never the input records.
template <std::ranges::random_access_range R, class X, class Y>
    requires std::ranges::sized_range<R>
std::vector<int> strict_chain_2d(R &&points, X x, Y y) {
    auto first = std::ranges::begin(points);
    std::vector<int> ids(std::ranges::size(points));
    std::ranges::iota(ids, 0);
    auto height = [&](int i) { return std::invoke(y, first[i]); };
    std::ranges::sort(ids, [&](int i, int j) {
        auto a = std::invoke(x, first[i]), b = std::invoke(x, first[j]);
        if (a < b) return true;
        if (b < a) return false;
        return height(j) < height(i);
    });
    auto chain = lis_indices_by(ids.size(), [&](int i) { return height(ids[i]); });
    for (int &i : chain) i = ids[i];
    return chain;
}
} // namespace cp
#endif
