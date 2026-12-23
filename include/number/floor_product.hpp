#pragma once
#include <cassert>
#include <utility>
#include "../ds/monoid.hpp"

// 取整路径的幺半群乘积 · O(log²(max(a,b,m,n)+2)) 次合并
// 水平步编号 1 到 n。返回从原点到 (n,floor((an+b)/m)) 的乘积，先走到该列高度再水平走。n、a、b 非负，m 正，允许非交换。
namespace cp {
template <class M>
typename M::S floor_product(long long n, long long a, long long b, long long m, typename M::S x,
                            typename M::S y) {
    using S = typename M::S;
    using I = __int128;
    assert(n >= 0 && a >= 0 && b >= 0 && m > 0);
    auto power = [](S v, I k) {
        S p = M::e();
        while (k) {
            if (k & 1)
                p = M::op(p, v);
            k /= 2;
            if (k)
                v = M::op(v, v);
        }
        return p;
    };
    auto solve = [&](auto &&self, I len, I slope, I offset, I den, S h, S v) -> S {
        S pre = power(v, offset / den);
        if (!len) return pre;
        h = M::op(power(v, slope / den), h);
        slope %= den;
        offset %= den;
        I levels = (slope * len + offset) / den;
        if (!levels)
            return M::op(pre, power(h, len));
        // 第 j 次剩余上升前已走 floor((j·den−offset−1)/slope) 个水平步。
        I last = (levels * den - offset - 1) / slope;
        I first = den - offset - 1;
        pre = M::op(pre, M::op(power(h, first / slope), v));
        S mid = self(self, levels - 1, den, first % slope, slope, v, h);
        return M::op(M::op(pre, mid), power(h, len - last));
    };
    return solve(solve, n, a, b, m, x, y);
}
} // namespace cp
