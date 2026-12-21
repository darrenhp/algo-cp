#ifndef CP_DP_INDEPENDENT_PATH_HPP
#define CP_DP_INDEPENDENT_PATH_HPP
#include <algorithm>
#include <utility>
#include <vector>

// 不相邻选取与状态机 · n
// 今天的合法操作只取决于昨天是否选中。
namespace cp {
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
}
#endif
