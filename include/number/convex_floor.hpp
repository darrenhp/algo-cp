#pragma once
#include <cassert>
#include <numeric>
// 递增凸函数的下取整求和 · 最坏 O(n log U)，整斜率长段可整段跳过
// 求 [0,n) 内整数横坐标的和。above(x,y) 表示 y>f(x)，slope(x,k) 表示 f 在 x 的右导数至少为 k。函数值须小于 2⁶²。回调须能精确判定。
namespace cp {
template <class Above, class Slope> __int128 convex_floor_sum(long long n, Above above, Slope slope) {
    using T = long long;
    using W = __int128;
    if (n <= 0)
        return 0;
    auto value = [&](T x) {
        T l = 0, r = 1;
        while (!above(x, r)) {
            assert(r < (T(1) << 62));
            l = r;
            r *= 2;
        }
        while (r - l > 1) {
            T m = std::midpoint(l, r);
            if (above(x, m))
                r = m;
            else
                l = m;
        }
        return l;
    };
    auto solve = [&](auto &&self, T l, T r, T a, T b) -> W {
        if (l == r || a == b)
            return W(a) * (r - l + 1);
        if ((b - a) % (r - l) == 0) {
            T k = (b - a) / (r - l), x = l, y = r;
            while (x < y) {
                T m = std::midpoint(x, y);
                if (slope(m, k))
                    y = m;
                else
                    x = m + 1;
            }
            if (!above(x, a + k * (x - l)) && (x == l || !above(x - 1, a + k * (x - l - 1))))
                return W(a + b) * (r - l + 1) / 2;
        }
        T m = std::midpoint(l, r);
        return self(self, l, m, a, value(m)) + self(self, m + 1, r, value(m + 1), b);
    };
    return solve(solve, 0, n - 1, value(0), value(n - 1));
}
} // namespace cp
