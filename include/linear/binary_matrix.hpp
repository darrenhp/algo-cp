#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <tuple>
#include <utility>
#include <vector>

// 位集矩阵与二元消元 · 按机器字并行异或
// 用异或消去主元列，得到秩、方程组解和自由方向。
// 行列从 0 开始，实际列数不得超过模板宽度。向量空间基也可用 XorBasis。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/linalg_bitset.hpp
namespace cp {
template <size_t Wmax>
std::vector<std::bitset<Wmax>> f2_gauss_jordan(int W, std::vector<std::bitset<Wmax>> M) {
    assert(W <= Wmax);
    int H = M.size(), c = 0;
    for (int h = 0; h < H and c < W; ++h, ++c) {
        int piv = -1;
        for (int j = h; j < H; ++j) {
            if (M[j][c]) {
                piv = j;
                break;
            }
        }
        if (piv == -1) {
            --h;
            continue;
        }
        std::swap(M[piv], M[h]);
        for (int hh = 0; hh < H; ++hh) {
            if (hh != h and M[hh][c])
                M[hh] ^= M[h];
        }
    }
    return M;
}

template <size_t Wmax> int f2_rank_gauss_jordan(int W, const std::vector<std::bitset<Wmax>> &M) {
    assert(W <= Wmax);
    for (int h = (int)M.size() - 1; h >= 0; h--) {
        int j = 0;
        while (j < W and !M[h][j])
            ++j;
        if (j < W)
            return h + 1;
    }
    return 0;
}

template <size_t Wmax> int f2_determinant(const std::vector<std::bitset<Wmax>> &M) {
    const int H = M.size();
    if (H > Wmax)
        return 0;

    auto tmp = M;
    for (int h = 0; h < H; ++h) {
        int piv = -1;
        for (int j = h; j < H; ++j) {
            if (tmp.at(j).test(h)) {
                piv = j;
                break;
            }
        }
        if (piv == -1)
            return 0;

        if (piv != h)
            std::swap(tmp.at(piv), tmp.at(h));
        for (int hh = h + 1; hh < H; ++hh) {
            if (tmp.at(hh).test(h))
                tmp.at(hh) ^= tmp.at(h);
        }
    }

    return 1;
}

template <size_t W1, size_t W2>
std::vector<std::bitset<W2>> f2_matmul(const std::vector<std::bitset<W1>> &A,
                                       const std::vector<std::bitset<W2>> &B) {
    int H = A.size(), K = B.size();
    std::vector<std::bitset<W2>> C(H);
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < K; j++) {
            if (A.at(i).test(j))
                C.at(i) ^= B.at(j);
        }
    }
    return C;
}

template <size_t Wmax>
std::vector<std::bitset<Wmax>> f2_matpower(std::vector<std::bitset<Wmax>> X, long long n) {
    int D = X.size();
    std::vector<std::bitset<Wmax>> ret(D);
    for (int i = 0; i < D; i++)
        ret[i][i] = 1;
    while (n) {
        if (n & 1)
            ret = f2_matmul<Wmax, Wmax>(ret, X);
        X = f2_matmul<Wmax, Wmax>(X, X), n >>= 1;
    }
    return ret;
}

template <size_t Wmax, class Vec>
std::tuple<bool, std::bitset<Wmax>, std::vector<std::bitset<Wmax>>>
f2_system_of_linear_equations(std::vector<std::bitset<Wmax>> A, Vec b, int W) {
    int H = A.size();
    assert(W <= Wmax);
    assert(A.size() == b.size());

    std::vector<std::bitset<Wmax + 1>> M(H);
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j)
            M[i][j] = A[i][j];
        M[i][W] = b[i];
    }
    M = f2_gauss_jordan<Wmax + 1>(W + 1, M);
    std::vector<int> ss(W, -1);
    std::vector<int> ss_nonneg_js;
    for (int i = 0; i < H; i++) {
        int j = 0;
        while (j <= W and !M[i][j])
            ++j;
        if (j == W)
            return {false, 0, {}};
        if (j < W) {
            ss_nonneg_js.push_back(j);
            ss[j] = i;
        }
    }
    std::bitset<Wmax> x;
    std::vector<std::bitset<Wmax>> D;
    for (int j = 0; j < W; ++j) {
        if (ss[j] == -1) {

            std::bitset<Wmax> d;
            d[j] = 1;
            for (int jj : ss_nonneg_js)
                d[jj] = M[ss[jj]][j];
            D.emplace_back(d);
        } else {
            x[j] = M[ss[j]][W];
        }
    }
    return std::make_tuple(true, x, D);
}
// 二元域方阵求逆，行列从 0 开始，仅低 n 位有效，奇异时返回空。
template <std::size_t W> std::vector<std::bitset<W>> f2_inverse(std::vector<std::bitset<W>> a) {
    int n = a.size();
    assert(a.size() <= W);
    std::vector<std::bitset<W>> b(n);
    for (int i = 0; i < n; ++i)
        b[i].set(i);
    for (int j = 0; j < n; ++j) {
        int p = j;
        while (p < n && !a[p][j])
            ++p;
        if (p == n)
            return {};
        std::swap(a[p], a[j]);
        std::swap(b[p], b[j]);
        for (int i = 0; i < n; ++i)
            if (i != j && a[i][j]) {
                a[i] ^= a[j];
                b[i] ^= b[j];
            }
    }
    return b;
}
// 布尔半环乘法，存在一条路径即为真。A 的有效列数为 B 的行数。
template <std::size_t K, std::size_t W>
std::vector<std::bitset<W>> boolean_matmul(const std::vector<std::bitset<K>> &a,
                                           const std::vector<std::bitset<W>> &b) {
    assert(b.size() <= K);
    std::vector<std::bitset<W>> c(a.size());
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < b.size(); ++j)
            if (a[i][j])
                c[i] |= b[j];
    return c;
}
// 位矩阵快速转置，行列从 0 开始，第 j 列对应从低到高的第 j 位。行列均不超过 64。
inline std::vector<std::uint64_t> bit_transpose(std::vector<std::uint64_t> a, int cols) {
    using U = std::uint64_t;
    assert(a.size() <= 64 && 0 <= cols && cols <= 64);
    unsigned n = std::bit_ceil(std::max(unsigned(a.size()), unsigned(cols)));
    a.resize(n);
    if (cols < 64)
        for (auto &row : a) row &= (U(1) << cols) - 1;
    for (unsigned k = 1; k < n; k *= 2) {
        U mask = ~U(0) / ((U(1) << k) + 1);
        for (unsigned i = 0; i < n; ++i)
            if (!(i & k)) {
                U x = ((a[i] >> k) ^ a[i + k]) & mask;
                a[i] ^= x << k;
                a[i + k] ^= x;
            }
    }
    a.resize(cols);
    return a;
}
} // namespace cp
