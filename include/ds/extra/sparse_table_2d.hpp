#pragma once
#include <bit>
#include <cassert>
#include <cmath>
#include <vector>
#include "../monoid.hpp"

// 二维 ST 表 · 预处理 O(nm log n log m)，查询 O(1)
// 沿列和行分别倍增长方形。查询只取四角的块，允许重复覆盖。
// 需要交换、结合且幂等的运算。行 [xl,xr)，列 [yl,yr)，空矩形返回单位元。注意空间开销。
namespace cp {
// 交换幂等幺半群。行 [xl,xr)，列 [yl,yr)，均从 0 开始，空矩形返回单位元。
template <class M> struct SparseTable2D {
    using S = typename M::S;
    int n, m;
    using Grid = std::vector<std::vector<S>>;
    std::vector<std::vector<Grid>> t;
    explicit SparseTable2D(const Grid &a)
        : n(a.size()), m(n ? a.front().size() : 0), t(std::bit_width(unsigned(n))) {
        for (auto &row : a)
            assert(int(row.size()) == m);
        if (!n || !m)
            return;
        for (int x = 0; x < int(t.size()); ++x) {
            t[x].resize(std::bit_width(unsigned(m)));
            for (int y = 0; y < int(t[x].size()); ++y) {
                auto &b = t[x][y];
                if (!x && !y) {
                    b = a;
                    continue;
                }
                auto &prev = y ? t[x][y - 1] : t[x - 1][0];
                int dr = y ? 0 : 1 << (x - 1), dc = y ? 1 << (y - 1) : 0;
                b.assign(n - (1 << x) + 1, std::vector<S>(m - (1 << y) + 1));
                for (int i = 0; i < int(b.size()); ++i)
                    for (int j = 0; j < int(b[i].size()); ++j)
                        b[i][j] = M::op(prev[i][j], prev[i + dr][j + dc]);
            }
        }
    }
    // 行列均从 0 开始，查询 [xl,xr) × [yl,yr)，空矩形返回单位元。
    S prod(int xl, int xr, int yl, int yr) const {
        assert(0 <= xl && xl <= xr && xr <= n && 0 <= yl && yl <= yr && yr <= m);
        if (xl == xr || yl == yr)
            return M::e();
        int x = std::bit_width(unsigned(xr - xl)) - 1, y = std::bit_width(unsigned(yr - yl)) - 1;
        auto &a = t[x][y];
        xr -= 1 << x;
        yr -= 1 << y;
        return M::op(M::op(a[xl][yl], a[xr][yl]), M::op(a[xl][yr], a[xr][yr]));
    }
};
template <class T> using MinSparseTable2D = SparseTable2D<MinMonoid<T>>;
template <class T> using MaxSparseTable2D = SparseTable2D<MaxMonoid<T>>;
template <class T> using GcdSparseTable2D = SparseTable2D<GcdMonoid<T>>;
} // namespace cp
