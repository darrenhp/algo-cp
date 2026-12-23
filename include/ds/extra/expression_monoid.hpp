#pragma once
#include <array>
#include <cassert>
#include <string>
// 十进制加乘表达式的区间合并 · 每次合并 O(1)
// 支持十进制数字、+ 和 *。仅对合法表达式求值，乘法优先。中间值须能用 T 表示，建议使用模整数。
namespace cp {
template <class T> struct ExpressionMonoid {
    using S = std::array<std::array<T, 4>, 4>;
    static S e() {
        S m{};
        for (int i = 0; i < 4; i++)
            m[i][i] = 1;
        return m;
    }
    static S leaf(char c) {
        auto m = e();
        if (c == '+' || c == '*') {
            m[1] = {};
            m[2] = {};
            if (c == '+') {
                m[0][2] = 1;
                m[1][3] = 1;
            } else
                m[1][2] = 1;
        } else {
            assert('0' <= c && c <= '9');
            m[2][2] = 10;
            m[2][1] = c - '0';
        }
        return m;
    }
    static S op(const S &f, const S &g) {
        S h{};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                for (int k = 0; k < 4; k++)
                    h[i][j] += g[i][k] * f[k][j];
        return h;
    }
    static T eval(const S &m) { return m[0][1] + m[0][3] + m[2][1] + m[2][3]; }
};
} // namespace cp
