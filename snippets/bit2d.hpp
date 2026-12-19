#pragma once
#include "fenwick_monoid.hpp"
#include "rectangle_moment.hpp"
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 二维树状数组 · O(log n log m) · darrenhp-ex/fenwick_trees/fenwick_2d_range_sum.hpp
// 参数按 r1,c1,r2,c2 排列，行列均从 0 开始，范围 [r1,r2) × [c1,c2)。
// cp::Fenwick2DRangeSum<long long> t(3, 4);
// t.add_rect(0, 1, 2, 4, 2);
// assert(t.sum(0, 0, 3, 4) == 12);
// 10. 二维区间加 + 子矩阵求和 (0-based: [0, R - 1] x [0, C - 1])
// 注意：模板类型 T 建议使用 long long 防溢出
template <typename T> class Fenwick2DRangeSum {
    using M = RectangleMoment<T>;
    int R = 0, C = 0;
    std::vector<std::vector<M>> tree;
    T prefix(int r, int c) const {
        M total;
        auto collect_row = [&](int i) {
            detail::fenwick_down(c, [&](int j) { total += tree[i][j]; });
        };
        detail::fenwick_down(r, collect_row);
        return total.eval(r, c);
    }

  public:
    Fenwick2DRangeSum() = default;
    Fenwick2DRangeSum(int rows, int cols) { init(rows, cols); }
    explicit Fenwick2DRangeSum(const std::vector<std::vector<T>> &grid) { init(grid); }

    void init(int rows, int cols) {
        assert(rows >= 0 && cols >= 0);
        R = rows;
        C = cols;
        tree.assign(R, std::vector<M>(C));
    }
    // 先沿列再沿行传播二维差分，建树 O(R*C)。
    void init(const std::vector<std::vector<T>> &grid) {
        init(grid.size(), grid.empty() ? 0 : grid[0].size());
        for (int i = 0; i < R; ++i) {
            assert(int(grid[i].size()) == C);
            T prev{};
            for (int j = 0; j < C; ++j) {
                T cur = grid[i][j] - (i ? grid[i - 1][j] : T{});
                tree[i][j] += M::point(i, j, cur - prev);
                prev = cur;
                int p = j | (j + 1);
                if (p < C) tree[i][p] += tree[i][j];
            }
        }
        for (int i = 0; i < R; ++i) {
            int p = i | (i + 1);
            if (p >= R) continue;
            for (int j = 0; j < C; ++j)
                tree[p][j] += tree[i][j];
        }
    }
    void add_rect(int r1, int c1, int r2, int c2, T delta) {
        assert(0 <= r1 && r2 <= R && 0 <= c1 && c2 <= C);
        rectangle_corners(r1, r2, c1, c2, delta, [&](int r, int c, T w) {
            if (r == R || c == C) return;
            M point = M::point(r, c, w);
            detail::fenwick_up(r, R, [&](int i) {
                detail::fenwick_up(c, C, [&](int j) { tree[i][j] += point; });
            });
        });
    }
    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= R && 0 <= c1 && c1 <= c2 && c2 <= C);
        return prefix(r2, c2) - prefix(r1, c2) - prefix(r2, c1) + prefix(r1, c1);
    }
};
} // namespace cp
