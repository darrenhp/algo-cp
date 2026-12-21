#ifndef CP_DP_SET_COVER_HPP
#define CP_DP_SET_COVER_HPP
#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
// Minimum cost and original indices of a cover. Costs must be nonnegative.
template <class T>
std::optional<std::pair<T, std::vector<int>>> set_cover(int n,
                                                        const std::vector<std::pair<int, T>> &items) {
    assert(0 <= n && n < 31);
    int size = 1 << n;
    std::vector<int> prev(size, -1), id(size);
    std::vector<T> dp(size);
    prev[0] = 0;
    for (int s = 0; s < size; ++s)
        if (prev[s] != -1) {
            for (int j = 0; j < int(items.size()); ++j) {
                auto [mask, c] = items[j];
                assert(0 <= mask && mask < size && c >= T{});
                int t = s | mask;
                if (prev[t] == -1 || dp[s] + c < dp[t]) {
                    dp[t] = dp[s] + c;
                    prev[t] = s;
                    id[t] = j;
                }
            }
        }
    if (prev.back() < 0) return std::nullopt;
    std::vector<int> selected;
    for (int s = size - 1; s; s = prev[s]) selected.push_back(id[s]);
    return std::make_pair(dp.back(), selected);
}
} // namespace cp
#endif
