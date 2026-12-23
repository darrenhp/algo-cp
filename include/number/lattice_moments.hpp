#pragma once
#include "floor_moments.hpp"
#include <tuple>
#include <vector>
// 半平面交内的带权格点矩 · 固定次数 O(n²+n log² U)
// 半平面含边界，空集与无界区域返回零表。系数绝对值不超过 10⁹，权重 p、q 非零，模数为大于 J+1 的质数。结果下标 i∈[0,I]，j∈[0,J]。
namespace cp {
template <class M, int I, int J>
std::array<std::array<M, J + 1>, I + 1>
lattice_moments(const std::vector<std::tuple<long long, long long, long long>> &planes, M p = 1,
                M q = 1) {
    using W = __int128;
    using T = long long;
    assert(p != 0 && q != 0 && M::mod() > J + 1);
    std::array<std::array<M, J + 1>, I + 1> ans{};
    // P(t)−P(t−1)/q = t^j。q=1 时次数升一，常数项取零。
    std::array<std::array<M, J + 2>, J + 2> bin{};
    std::array<std::array<M, J + 2>, J + 1> poly{};
    M inv = M(1) / q;
    for (int i = 0; i <= J + 1; i++) {
        bin[i][0] = bin[i][i] = 1;
        for (int j = 1; j < i; j++)
            bin[i][j] = bin[i - 1][j] + bin[i - 1][j - 1];
    }
    for (int j = 0; j <= J; j++)
        for (int d = j; d >= 0; d--) {
            M v = d == j;
            for (int k = d + 1; k <= j + 1; k++)
                v += (((k - d) & 1) ? -inv : inv) * bin[k][d] * poly[j][k];
            if (q == 1)
                poly[j][d + 1] = v / M(d + 1);
            else
                poly[j][d] = v / (1 - inv);
        }
    struct Line {
        T a, b, m;
        int sign;
    };
    std::vector<Line> lines;
    constexpr W inf = W(1) << 100;
    W lo = -inf, hi = inf;
    auto restrict_x = [](W &l, W &r, W a, W c) {
        // ax ≤ c，区间用 [l,r) 表示。
        if (!a) {
            if (c < 0)
                r = l;
            return;
        }
        auto floor = [](W x, W y) { return x / y - (x % y < 0); };
        if (a > 0)
            r = std::min(r, floor(c, a) + 1);
        else
            l = std::max(l, -floor(c, -a));
    };
    bool lower = false, upper = false;
    for (auto [a, b, c] : planes) {
        if (!b)
            restrict_x(lo, hi, a, c);
        else if (b > 0) {
            lines.push_back({-a, c, b, 1});
            upper = true;
        } else {
            lines.push_back({a, -c, -b, -1});
            lower = true;
        }
    }
    if (!lower || !upper || lo >= hi)
        return {};
    FloorMoments<M, I, J + 1> sum(p, q);
    for (int i = 0; i < int(lines.size()); i++) {
        auto [a, b, m, s] = lines[i];
        W l = lo, r = hi;
        for (int j = 0; j < int(lines.size()); j++) {
            auto [u, v, w, t] = lines[j];
            // 选中上界须低于其他上界且高于全部下界。下界同理。
            restrict_x(l, r, t * (W(a) * w - W(u) * m), t * (W(v) * m - W(b) * w) - (t == s && j < i));
        }
        if (l >= r)
            continue;
        if (l == -inf || r == inf)
            return {};
        // 下界取 ceil(y)−1，相当于分子减一再向下取整。
        auto part = sum.sum(T(l), T(r), a, b - (s < 0), m);
        for (int x = 0; x <= I; x++)
            for (int y = 0; y <= J; y++)
                for (int k = 0; k <= y + 1; k++)
                    ans[x][y] += M(s) * part[x][k] * poly[y][k];
    }
    return ans;
}
} // namespace cp
