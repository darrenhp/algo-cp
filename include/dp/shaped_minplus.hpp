#pragma once
#include "monotone_minima.hpp"
#include <algorithm>
#include <limits>
// 一侧凸或凹的 min-plus 卷积 · O((n+m) log²(n+m))
// 第一列 a 的差分默认不降，若差分不升传 concave=true。输出第 k 项只考虑 0≤i<n 且 0≤k−i<m。两侧均凸时可用 convex_minplus 线性完成。
namespace cp {
template <class T>
std::vector<T> shaped_minplus(const std::vector<T> &a, const std::vector<T> &b, bool concave = false) {
    if (a.empty() || b.empty())
        return {};
    int n = a.size(), m = b.size(), N = n + m - 1, w = 1;
    while (w < N)
        w *= 2;
    std::vector<std::vector<int>> cols(2 * w);
    for (int j = 0; j < m; j++)
        for (int l = w + j, r = l + n; l < r; l /= 2, r /= 2) {
            if (l & 1)
                cols[l++].push_back(j);
            if (r & 1)
                cols[--r].push_back(j);
        }
    std::vector<T> c(N, std::numeric_limits<T>::max());
    auto visit = [&](auto &&self, int i, int l, int r) -> void {
        auto &v = cols[i];
        if (!v.empty()) {
            if (concave)
                std::ranges::reverse(v);
            auto at = [&](int k, int t) {
                int j = v[t];
                return a[k + l - j] + b[j];
            };
            auto p = monotone_argmin(r - l, v.size(),
                                     [&](int k, int x, int y) { return at(k, x) < at(k, y); });
            for (int k = l; k < r; k++)
                c[k] = std::min(c[k], at(k - l, p[k - l]));
        }
        if (l + 1 < r) {
            int mid = (l + r) / 2;
            self(self, 2 * i, l, mid);
            self(self, 2 * i + 1, mid, r);
        }
    };
    visit(visit, 1, 0, w);
    return c;
}
} // namespace cp
