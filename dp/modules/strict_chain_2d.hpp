#pragma once
#include "lis.hpp"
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
