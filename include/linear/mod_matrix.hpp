#pragma once
#include <algorithm>
#include <cassert>
#include <ranges>
#include <utility>
#include <vector>
#include "../number/congruence.hpp"
#include "../number/modular.hpp"

// 运行时模数矩阵消元 · 方阵消元 O(n³)
// 用宽整数做模乘，再对每个主元进行归一化并消去其他行。另提供已知阶信息的 NTT 素数原根选择。
// 下标从 0 开始，消元要求素数模。原根接口须传入 p−1 的全部不同素因子。
namespace cp {
// 使用运行时正模数。矩阵消元要求素数模，所有行列下标从 0 开始。
struct ModMatrixOps {
    using I = long long;
    using Grid = std::vector<std::vector<I>>;
    I mod;
    explicit ModMatrixOps(I m) : mod(m) { assert(m > 1); }
    I norm(__int128 x) const { return (x % mod + mod) % mod; }
    I mul(I x, I y) const { return norm(__int128(x) * y); }
    I pow(I x, I n) const { return power_mod(x, n, mod); }
    I inverse(I x) const { return mod_inverse(x, mod); }
    // 原地化简为最简行阶梯形，返回秩与行列式。非方阵的行列式按零处理。
    std::pair<int, I> reduce(Grid &a) const {
        int h = a.size(), w = h ? a[0].size() : 0, r = 0;
        I det = 1;
        for (auto &row : a) {
            assert(int(row.size()) == w);
            for (auto &x : row)
                x = norm(x);
        }
        for (int j = 0; j < w && r < h; ++j) {
            int k = r;
            while (k < h && !a[k][j])
                ++k;
            if (k == h)
                continue;
            if (k != r) {
                std::swap(a[k], a[r]);
                det = norm(-det);
            }
            det = mul(det, a[r][j]);
            I inv = inverse(a[r][j]);
            assert(inv != -1);
            for (auto &x : a[r])
                x = mul(x, inv);
            for (int i = 0; i < h; ++i)
                if (i != r && a[i][j]) {
                    I x = a[i][j];
                    for (int col = j; col < w; ++col)
                        a[i][col] = norm(a[i][col] - __int128(x) * a[r][col]);
                }
            ++r;
        }
        return {r, r == h && r == w ? det : 0};
    }
    Grid multiply(const Grid &a, const Grid &b) const {
        int w = b.empty() ? 0 : b[0].size();
        Grid c(a.size(), std::vector<I>(w));
        for (int i = 0; i < int(a.size()); ++i) {
            assert(a[i].size() == b.size());
            for (int k = 0; k < int(b.size()); ++k)
                for (int j = 0; j < w; ++j)
                    c[i][j] = norm(c[i][j] + __int128(a[i][k]) * b[k][j]);
        }
        return c;
    }
    Grid power(Grid a, unsigned long long k) const {
        Grid r(a.size(), std::vector<I>(a.size()));
        for (int i = 0; i < int(a.size()); ++i)
            r[i][i] = 1;
        for (; k; k >>= 1) {
            if (k & 1)
                r = multiply(r, a);
            if (k > 1)
                a = multiply(a, a);
        }
        return r;
    }
};
// 在已知 p-1 的所有不同素因子时，为竞赛 NTT 素数选择原根。
inline int primitive_root_prime(int p, const std::vector<int> &primes) {
    if (p == 2)
        return 1;
    for (int g = 2; g < p; ++g)
        if (std::ranges::all_of(primes, [&](int q) { return power_mod(g, (p - 1) / q, p) != 1; }))
            return g;
    return -1;
}
} // namespace cp
