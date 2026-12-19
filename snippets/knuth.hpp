#ifndef CP_DP_KNUTH_HPP
#define CP_DP_KNUTH_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Inclusive intervals. Require opt[l][r-1] <= opt[l][r] <= opt[l+1][r].
template <class T> struct Knuth {
    std::vector<std::vector<T>> dp;
    std::vector<std::vector<int>> opt;
    template <class Cost>
    Knuth(int n, Cost cost) : dp(n, std::vector<T>(n)), opt(n, std::vector<int>(n)) {
        for (int i = 0; i < n; ++i) opt[i][i] = i;
        for (int d = 1; d < n; ++d) for (int l = 0, r = d; r < n; ++l, ++r) {
            int &j = opt[l][r];
            j = opt[l][r - 1];
            auto eval = [&](int k) { return dp[l][k] + dp[k + 1][r]; };
            for (int k = j + 1; k <= std::min(r - 1, opt[l + 1][r]); ++k)
                if (eval(k) < eval(j)) j = k;
            dp[l][r] = eval(j) + cost(l, r);
        }
    }
};
} // namespace cp
#endif
