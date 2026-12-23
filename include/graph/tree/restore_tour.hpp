#pragma once
#include <vector>
#include <algorithm>
// 补全未知树的欧拉游走 · 时间 O(n³)，空间 O(n²)
// 适合小规模。顶点 0 基，长度为 2n−1，未知位置填 −1。返回一种补全，无解返回空数组。根不限于 0。
namespace cp {
inline std::vector<int> restore_tour(int n, std::vector<int> a) {
    int m = a.size();
    if (n <= 0 || m != 2 * n - 1)
        return {};
    std::vector<int> first(n, m), last(n, -1), unused;
    for (int i = 0; i < m; i++)
        if (a[i] != -1) {
            if (a[i] < 0 || a[i] >= n)
                return {};
            first[a[i]] = std::min(first[a[i]], i);
            last[a[i]] = i;
        }
    for (int i = 0; i < n; i++)
        if (last[i] < 0)
            unused.push_back(i);
    // 根可匿名时优先选匿名，外层合并可以再给它指定编号。
    struct State {
        int root = -1, split = -1;
        bool closed = false;
    };
    std::vector dp(m, std::vector<State>(m));
    for (int l = m - 1; l >= 0; l--) {
        dp[l][l] = {a[l], l, a[l] < 0 || (first[a[l]] == l && last[a[l]] == l)};
        for (int r = l + 2; r < m; r += 2) {
            int cross = -1;
            for (int i = l; i <= r; i++) {
                int v = a[i];
                if (v < 0 || (first[v] >= l && last[v] <= r))
                    continue;
                if (cross >= 0 && cross != v) {
                    cross = -2;
                    break;
                }
                cross = v;
            }
            if (cross == -2)
                continue;
            for (int k = l + 2; k <= r; k += 2) {
                const auto &tail = dp[k][r];
                if (!dp[l + 1][k - 1].closed || tail.split < 0)
                    continue;
                int v = std::max(a[l], tail.root);
                if ((a[l] >= 0 && a[l] != v) || (tail.root >= 0 && tail.root != v) ||
                    (cross >= 0 && cross != v))
                    continue;
                dp[l][r] = {v, k, cross < 0};
                if (v < 0)
                    break;
            }
        }
    }
    if (!dp[0][m - 1].closed)
        return {};
    auto fill = [&](auto &&self, int l, int r) -> void {
        int v = dp[l][r].root;
        if (v < 0) {
            v = unused.back();
            unused.pop_back();
        }
        a[l] = v;
        while (l < r) {
            int k = dp[l][r].split;
            self(self, l + 1, k - 1);
            l = k;
            a[l] = v;
        }
    };
    fill(fill, 0, m - 1);
    return a;
}
} // namespace cp
