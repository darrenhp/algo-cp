#ifndef CP_DP_ONLINE_MONGE_HPP
#define CP_DP_ONLINE_MONGE_HPP
#include <algorithm>
#include <deque>
#include <utility>
#include <vector>

namespace cp {
// dp[i] = min_{j<i} dp[j]+cost(j,i), dp[0]=0.
// For a<b, cost(b,i)-cost(a,i) must be nonincreasing for i>b.
template <class T, class Cost>
std::vector<T> monge_dp(int n, Cost cost) {
    std::vector<T> dp(n + 1);
    std::deque<std::pair<int, int>> q; // (candidate, first winning position)
    auto eval = [&](int j, int i) { return dp[j] + cost(j, i); };
    for (int j = 0; j < n; ++j) {
        int l = j + 1, r = n + 1;
        while (!q.empty()) {
            auto [a, start] = q.back();
            int pos = std::max(start, j + 1);
            if (eval(j, pos) < eval(a, pos)) q.pop_back();
            else {
                l = pos;
                while (l < r) {
                    int mid = l + (r - l) / 2;
                    if (eval(j, mid) < eval(a, mid)) r = mid;
                    else l = mid + 1;
                }
                break;
            }
        }
        if (l <= n) q.emplace_back(j, l);
        while (q.size() > 1 && q[1].second <= j + 1) q.pop_front();
        dp[j + 1] = eval(q.front().first, j + 1);
    }
    return dp;
}
} // namespace cp
#endif
