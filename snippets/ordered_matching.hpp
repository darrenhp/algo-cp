#ifndef CP_DP_ORDERED_MATCHING_HPP
#define CP_DP_ORDERED_MATCHING_HPP
#include <cassert>
#include <optional>
#include <vector>

namespace cp {
// Match each row to a distinct column in strictly increasing order.
// cost(i,j) uses zero-based indices. No feasible solution when n>m.
template <class T, class Cost> std::optional<T> ordered_matching(int n, int m, Cost cost) {
    assert(n >= 0 && m >= 0);
    if (n > m) return std::nullopt;
    std::vector<T> f(n + 1);
    for (int j = 0; j < m; ++j)
        for (int i = j < n ? j : n - 1; i >= 0; --i) {
            T x = f[i] + cost(i, j);
            if (i == j || x < f[i + 1]) f[i + 1] = x;
        }
    return f[n];
}
} // namespace cp
#endif
