#pragma once
#include <array>
#include <cassert>
#include <algorithm>
#include "../comb/modint.hpp"
// 带权整除和与格路幺半群 · 固定次数时 O(log² U)
// sum(l,r,a,b,m) 覆盖整数 [l,r)，m>0，p、q 默认为 1。指数可能为负时权重须可逆，使用质数模整数。参数为 long long，中间坐标运算须在有符号 128 位内。
namespace cp {
// 非负参数。输出 n 次横步和若干纵步的有序积。恰好走完 i 个横步后，先补足到第 i 个高度，再走下一横步。
template <class S, class Op>
S floor_path(__int128 n, __int128 a, __int128 b, __int128 m, S x, S y, S unit, Op op) {
    assert(n >= 0 && a >= 0 && b >= 0 && m > 0);
    auto repeat = [&](S v, __int128 k) {
        S ans = unit;
        for (; k; k >>= 1, v = op(v, v))
            if (k & 1)
                ans = op(ans, v);
        return ans;
    };
    S pre = repeat(y, b / m);
    b %= m;
    x = op(x, repeat(y, a / m));
    a %= m;
    auto h = (a * n + b) / m;
    if (!h)
        return op(pre, repeat(x, n));
    // 第 j 次上升发生在横坐标 ceil((m*j-b)/a)，j 从 1 开始。
    auto middle = floor_path(h - 1, m, m - b + a - 1, a, y, x, unit, op);
    auto tail = n - (m * h - b + a - 1) / a;
    return op(op(pre, middle), op(y, repeat(x, tail)));
}
template <class M, int I, int J> class FloorMoments {
    using W = __int128;
    using Table = std::array<std::array<M, J + 1>, I + 1>;
    struct Part {
        M dx = 0, dy = 0, weight = 1;
        Table s{};
    };
    M p, q;
    static M power(M x, W k) {
        if (k < 0) {
            x = x.inv();
            k = -k;
        }
        M r = 1;
        for (; k; k >>= 1, x *= x)
            if (k & 1)
                r *= x;
        return r;
    }
    template <int D> static auto shift(M x) {
        std::array<std::array<M, D + 1>, D + 1> c{};
        c[0][0] = 1;
        for (int i = 1; i <= D; i++)
            for (int j = 0; j <= i; j++)
                c[i][j] = x * c[i - 1][j] + (j ? c[i - 1][j - 1] : M{});
        return c;
    }
    static Part join(Part a, const Part &b) {
        auto u = shift<I>(a.dx);
        auto v = shift<J>(a.dy);
        Table t{};
        for (int i = 0; i <= I; i++)
            for (int j = 0; j <= J; j++) {
                for (int k = 0; k <= i; k++)
                    t[i][j] += u[i][k] * b.s[k][j];
                for (int k = 0; k <= j; k++)
                    a.s[i][j] += a.weight * v[j][k] * t[i][k];
            }
        a.dx += b.dx;
        a.dy += b.dy;
        a.weight *= b.weight;
        return a;
    }

  public:
    FloorMoments(M p = 1, M q = 1) : p(p), q(q) {}
    Table sum(long long l, long long r, long long a, long long b, long long m) const {
        assert(l <= r && m > 0);
        if (l == r)
            return {};
        W d = a < 0 ? -1 : 1, start = a < 0 ? r - 1 : l, z = W(a) * start + b;
        W rem = (z % m + m) % m, base = (z - rem) / m;
        Part offset{M((long long)(start % M::mod())), M((long long)(base % M::mod())),
                    power(p, start) * power(q, base)};
        Part x{M((int)d), 0, power(p, d)}, y{0, 1, q};
        x.s[0][0] = 1;
        auto path = floor_path(W(r) - l, d * a, rem, m, x, y, Part{}, join);
        return join(offset, path).s;
    }
};
} // namespace cp
