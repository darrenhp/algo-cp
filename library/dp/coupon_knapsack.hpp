#ifndef CP_DP_COUPON_KNAPSACK_HPP
#define CP_DP_COUPON_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

namespace cp {
// parent[0]=-1, parent[i]<i. A coupon requires the parent's coupon.
// Full price is always allowed. Return exact-count minima for 0..n.
// O(n^2) time, O(n) live storage. All intermediate sums must fit T.
template <class T>
std::vector<T> coupon_knapsack(const std::vector<int> &parent, const std::vector<T> &price,
                               const std::vector<T> &discount) {
    int n = parent.size();
    assert(price.size() == parent.size() && discount.size() == parent.size());
    if (!n) return {T{}};
    assert(parent[0] == -1);
    // plain[i]: no coupon at this root. used[i-1]: coupon used, i>=1.
    struct State {
        std::vector<T> plain, used;
    };
    std::vector<State> dp(n);
    for (int v = 0; v < n; ++v) dp[v] = {{T{}, price[v]}, {price[v] - discount[v]}};
    auto merge = [](std::vector<T> &a, const std::vector<T> &b) {
        std::vector<T> c(a.size() + b.size() - 1, std::numeric_limits<T>::max());
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j)
                c[i + j] = std::min(c[i + j], a[i] + b[j]);
        a.swap(c);
    };
    auto allow_coupon = [](State &s) {
        for (int i = 0; i < int(s.used.size()); ++i)
            s.plain[i + 1] = std::min(s.plain[i + 1], s.used[i]);
    };
    for (int v = n - 1; v > 0; --v) {
        assert(0 <= parent[v] && parent[v] < v);
        auto &a = dp[parent[v]], &b = dp[v];
        merge(a.plain, b.plain);
        allow_coupon(b);
        merge(a.used, b.plain);
        b = State{};
    }
    allow_coupon(dp[0]);
    return std::move(dp[0].plain);
}
} // namespace cp
#endif
