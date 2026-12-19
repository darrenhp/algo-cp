#ifndef CP_DP_STACKING_HPP
#define CP_DP_STACKING_HPP
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>

namespace cp {
// Blocks (weight, maximum weight above, value), in any order. Empty allowed.
template <class T> T best_stack(std::vector<std::tuple<int, int, T>> blocks) {
    auto limit = [](const auto &b) { return (long long)std::get<0>(b) + std::get<1>(b); };
    std::sort(blocks.begin(), blocks.end(),
              [&](const auto &a, const auto &b) { return limit(a) < limit(b); });
    int cap = 0;
    for (auto [w, s, v] : blocks) {
        assert(w >= 0 && s >= 0);
        cap = std::max(cap, s);
    }
    // f[c] is best value with total weight at most c. Only capacities
    // queried by a future supporting block must be retained.
    std::vector<T> f(cap + 1);
    T ans{};
    for (auto [w, s, v] : blocks) {
        ans = std::max(ans, f[s] + v);
        for (int c = cap; c >= w; --c) f[c] = std::max(f[c], f[std::min(c - w, s)] + v);
    }
    return ans;
}
} // namespace cp
#endif
