#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 二维树状数组 · O(log n log m) · darrenhp-ex/fenwick_trees/fenwick_2d_range_sum.hpp
// 参数按 r1,c1,r2,c2 排列，行列均从 0 开始，范围 [r1,r2) × [c1,c2)。
// cp::Fenwick2DRangeSum<long long> t(3,4);
// t.add_rect(0,1,2,4,2);
// assert(t.sum(0,0,3,4)==12);
// 10. 二维区间加 + 子矩阵求和 (0-based: [0, R - 1] x [0, C - 1])
// 注意：模板类型 T 建议使用 long long 防溢出
template <typename T> class Fenwick2DRangeSum {
  private:
    int lowbit(int x) const { return x & -x; }
    int R = 0, C = 0;
    std::vector<std::vector<T>> t1, t2, t3, t4;

    void add(int r, int c, T delta) {
        for (int i = r; i <= R; i += lowbit(i)) {
            for (int j = c; j <= C; j += lowbit(j)) {
                t1[i][j] += delta;
                t2[i][j] += delta * r;
                t3[i][j] += delta * c;
                t4[i][j] += delta * r * c;
            }
        }
    }

    T prefixSum(int r, int c) const {
        if (r < 0 || c < 0) return T{};
        r++;
        c++;
        T s1{}, s2{}, s3{}, s4{};
        for (int i = r; i > 0; i -= lowbit(i)) {
            for (int j = c; j > 0; j -= lowbit(j)) {
                s1 += t1[i][j];
                s2 += t2[i][j];
                s3 += t3[i][j];
                s4 += t4[i][j];
            }
        }
        return s1 * (r + 1) * (c + 1) - s2 * (c + 1) - s3 * (r + 1) + s4;
    }

  public:
    Fenwick2DRangeSum() = default;
    Fenwick2DRangeSum(int rows, int cols) { init(rows, cols); }
    explicit Fenwick2DRangeSum(const std::vector<std::vector<T>> &grid) { init(grid); }

    void init(int rows, int cols) {
        R = rows;
        C = cols;
        t1.assign(R + 1, std::vector<T>(C + 1, T{}));
        t2.assign(R + 1, std::vector<T>(C + 1, T{}));
        t3.assign(R + 1, std::vector<T>(C + 1, T{}));
        t4.assign(R + 1, std::vector<T>(C + 1, T{}));
    }

    // O(R * C) 线性建树
    void init(const std::vector<std::vector<T>> &grid) {
        R = static_cast<int>(grid.size());
        C = (R > 0) ? static_cast<int>(grid[0].size()) : 0;
        t1.assign(R + 1, std::vector<T>(C + 1, T{}));
        t2.assign(R + 1, std::vector<T>(C + 1, T{}));
        t3.assign(R + 1, std::vector<T>(C + 1, T{}));
        t4.assign(R + 1, std::vector<T>(C + 1, T{}));

        for (int i = 1; i <= R; ++i) {
            for (int j = 1; j <= C; ++j) {
                T d = grid[i - 1][j - 1] - (i > 1 ? grid[i - 2][j - 1] : T{}) -
                      (j > 1 ? grid[i - 1][j - 2] : T{}) +
                      (i > 1 && j > 1 ? grid[i - 2][j - 2] : T{});
                t1[i][j] += d;
                t2[i][j] += d * i;
                t3[i][j] += d * j;
                t4[i][j] += d * i * j;
                int nj = j + lowbit(j);
                if (nj <= C) {
                    t1[i][nj] += t1[i][j];
                    t2[i][nj] += t2[i][j];
                    t3[i][nj] += t3[i][j];
                    t4[i][nj] += t4[i][j];
                }
            }
        }
        for (int i = 1; i <= R; ++i) {
            int ni = i + lowbit(i);
            if (ni <= R) {
                for (int j = 1; j <= C; ++j) {
                    t1[ni][j] += t1[i][j];
                    t2[ni][j] += t2[i][j];
                    t3[ni][j] += t3[i][j];
                    t4[ni][j] += t4[i][j];
                }
            }
        }
    }

    // [r1,r2) × [c1,c2)
    void add_rect(int r1, int c1, int r2, int c2, T delta) {
        assert(0 <= r1 && r1 <= r2 && r2 <= R && 0 <= c1 && c1 <= c2 && c2 <= C);
        if (r1 == r2 || c1 == c2) return;
        add(r1 + 1, c1 + 1, delta);
        add(r1 + 1, c2 + 1, -delta);
        add(r2 + 1, c1 + 1, -delta);
        add(r2 + 1, c2 + 1, delta);
    }
    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= R && 0 <= c1 && c1 <= c2 && c2 <= C);
        return prefixSum(r2 - 1, c2 - 1) - prefixSum(r1 - 1, c2 - 1) - prefixSum(r2 - 1, c1 - 1) +
               prefixSum(r1 - 1, c1 - 1);
    }
};

} // namespace cp
