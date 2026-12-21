#ifndef CP_DP_SMAWK_HPP
#define CP_DP_SMAWK_HPP
#include <cassert>
#include <numeric>
#include <vector>

namespace cp {
// Every submatrix must have nondecreasing leftmost row minima.
// better(i,x,y) compares column x against y, always with x > y.
template <class Better>
std::vector<int> smawk_argmin(int n, int m, Better &&better) {
    assert(m > 0 || !n);
    using V = std::vector<int>;
    V ans(n), rows(n), cols(m);
    std::iota(rows.begin(), rows.end(), 0);
    std::iota(cols.begin(), cols.end(), 0);
    auto solve = [&](auto &self, const V &r, const V &c) -> void {
        if (r.empty()) return;
        V s, odd;
        for (int j : c) {
            while (!s.empty()) {
                int i = r[s.size() - 1];
                if (!better(i, j, s.back())) break;
                s.pop_back();
            }
            if (s.size() < r.size()) s.push_back(j);
        }
        for (int k = 1; k < int(r.size()); k += 2) odd.push_back(r[k]);
        self(self, odd, s);
        int p = 0;
        for (int k = 0; k < int(r.size()); k += 2) {
            int i = r[k], j = s[p];
            int stop = k + 1 < int(r.size()) ? ans[r[k + 1]] : s.back();
            while (s[p] != stop) {
                ++p;
                if (better(i, s[p], j)) j = s[p];
            }
            ans[i] = j;
        }
    };
    solve(solve, rows, cols);
    return ans;
}

template <class Cost>
std::vector<int> smawk(int n, int m, Cost &&cost) {
    return smawk_argmin(n, m, [&](int i, int x, int y) { return cost(i, x) < cost(i, y); });
}
} // namespace cp
#endif
#ifndef CP_DP_MONGE_PARTITION_HPP
#define CP_DP_MONGE_PARTITION_HPP
#include <cassert>
#include <vector>

namespace cp {
// Exactly k nonempty segments, cost(j,i) for [j,i). Complete Monge cost.
// O(kn) time, O(n) space, or O(kn) space to return k+1 boundaries.
template <class T, class Cost>
T monge_partition(int n, int k, Cost &&cost, std::vector<int> *cuts = nullptr) {
    assert(1 <= k && k <= n);
    std::vector<T> dp(n+1);
    std::vector<std::vector<int>> parent(cuts ? k+1 : 0);
    for (int i = 1; i <= n; ++i) dp[i] = cost(0, i);
    for (int t = 2; t <= k; ++t) {
        int m = n-t+1;
        auto value = [&](int r, int c) { return dp[c+t-1] + cost(c+t-1, r+t); };
        auto opt = smawk_argmin(m, m, [&](int r, int x, int y) {
            return x <= r && value(r, x) < value(r, y);
        });
        for (int r = m-1; r >= 0; --r) dp[r+t] = value(r, opt[r]);
        if (cuts) parent[t].swap(opt);
    }
    if (cuts) {
        cuts->assign(k+1, 0);
        (*cuts)[k] = n;
        for (int t = k; t >= 2; --t)
            (*cuts)[t-1] = parent[t][(*cuts)[t]-t] + t-1;
    }
    return dp[n];
}
} // namespace cp
#endif
