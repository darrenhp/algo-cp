#ifndef CP_DP_INDEPENDENT_PATH_HPP
#define CP_DP_INDEPENDENT_PATH_HPP
#include <algorithm>
#include <utility>
#include <vector>

namespace cp {
// Maximum weight non-adjacent subsequence, empty allowed. Returns original indices.
template <class T> std::pair<T, std::vector<int>> independent_path(const std::vector<T> &a) {
    int n = a.size();
    std::vector<T> dp(n + 2);
    for (int i = 0; i < n; ++i) dp[i + 2] = std::max(dp[i + 1], dp[i] + a[i]);
    std::vector<int> ans;
    for (int i = n - 1; i >= 0;) {
        if (dp[i + 1] < dp[i + 2])
            ans.push_back(i), i -= 2;
        else
            --i;
    }
    std::reverse(ans.begin(), ans.end());
    return {dp.back(), ans};
}
} // namespace cp
#endif
