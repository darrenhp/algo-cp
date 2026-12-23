#pragma once
#include <vector>
#include <algorithm>
#include <cassert>

// 相邻四格等和排列构造 · O(hw)
// 行列从 0 开始，h,w≥2，hw≤10⁹。支持中心值、有奇数边时偏差 ±1，以及一边奇数另一边为 4 的倍数时偏差 ±2。其余返回空，不作一般无解判定。
namespace cp {
inline std::vector<std::vector<int>> equal_square_grid(int h, int w, int sum) {
    assert(h >= 2 && w >= 2 && 1LL * h * w <= 1000000000);
    bool flip = h % 2 && w % 2 == 0;
    if (flip)
        std::swap(h, w);
    int n = h * w;
    long long delta = sum - 2LL * (n - 1);
    if (delta != 0 && (w % 2 == 0 || delta > 2 || delta < -2 || ((delta == 2 || delta == -2) && h % 4)))
        return {};
    std::vector a(flip ? w : h, std::vector<int>(flip ? h : w));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            int t = i * w + j, x;
            if (!delta) {
                int y = i / 2 * w + j;
                x = (i + j) % 2 ? n - 1 - y : y;
            } else if (delta == 1 || delta == -1) {
                x = t % 2 ? t / 2 : n - 1 - t / 2;
                if (delta > 0)
                    x = n - 1 - x;
            } else {
                int q = n / 4;
                if (t < 2 * q)
                    x = t % 2 ? n - 2 * t : 2 * t;
                else {
                    int r = (t - 2 * q) % q;
                    if (t >= 3 * q && q % 2 == 0)
                        r = r / w * w + w - 1 - r % w;
                    x = 2 * r + 1;
                    if ((r % 2) ^ (t >= 3 * q))
                        x = n - x;
                }
                if (delta < 0)
                    x = n - 1 - x;
            }
            a[flip ? j : i][flip ? i : j] = x;
        }
    return a;
}
} // namespace cp
