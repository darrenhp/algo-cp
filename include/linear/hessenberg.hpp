#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "matrix.hpp"

// Hessenberg 化与特征多项式 · O(n³)
// 行消元同步执行逆列变换，保持相似性，按顺序主子矩阵递推特征多项式。
// 域上运算。系数按常数项到高次项返回。pencil_determinant 计算 det(A+xB)。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/characteristic_poly.hpp
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/determinant_of_first_degree_poly_mat.hpp
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/hessenberg_reduction.hpp
namespace cp {
template <class Tp> void hessenberg_reduction(Matrix<Tp> &M) {
    assert(M.n == M.m);
    const int N = M.n;
    for (int r = 0; r < N - 2; r++) {
        int piv = r + 1;
        while (piv < N && M[piv][r] == Tp{})
            ++piv;
        if (piv == N)
            continue;
        for (int i = 0; i < N; i++)
            std::swap(M[r + 1][i], M[piv][i]);
        for (int i = 0; i < N; i++)
            std::swap(M[i][r + 1], M[i][piv]);

        const auto rinv = Tp(1) / M[r + 1][r];
        for (int i = r + 2; i < N; i++) {
            const auto n = M[i][r] * rinv;
            for (int j = 0; j < N; j++)
                M[i][j] -= M[r + 1][j] * n;
            for (int j = 0; j < N; j++)
                M[j][r + 1] += M[j][i] * n;
        }
    }
}

template <class Tp> std::vector<Tp> characteristic_poly_of_hessenberg(Matrix<Tp> &M) {
    const int N = M.n;

    std::vector<std::vector<Tp>> p(N + 1);
    p[0] = {1};
    for (int i = 0; i < N; i++) {
        p[i + 1].assign(i + 2, Tp());
        for (int j = 0; j < i + 1; j++)
            p[i + 1][j + 1] += p[i][j];
        for (int j = 0; j < i + 1; j++)
            p[i + 1][j] -= p[i][j] * M[i][i];
        Tp betas = 1;
        for (int j = i - 1; j >= 0; j--) {
            betas *= M[j + 1][j];
            Tp hb = -M[j][i] * betas;
            for (int k = 0; k < j + 1; k++)
                p[i + 1][k] += hb * p[j][k];
        }
    }
    return p[N];
}

// 返回 det(xI-A) 的系数，常数项在前。要求元素构成域。
template <class T> std::vector<T> characteristic_poly(Matrix<T> a) {
    hessenberg_reduction(a);
    return characteristic_poly_of_hessenberg(a);
}

template <class T>
std::vector<T> pencil_determinant(std::vector<std::vector<T>> M0, std::vector<std::vector<T>> M1) {
    const int N = M0.size();

    int multiply_by_x = 0;
    T detAdetBinv = 1;

    for (int p = 0; p < N; ++p) {
        int pivot = -1;
        for (int row = p; row < N; ++row) {
            if (M1[row][p] != T()) {
                pivot = row;
                break;
            }
        }

        if (pivot < 0) {
            ++multiply_by_x;
            if (multiply_by_x > N)
                return std::vector<T>(N + 1);

            for (int row = 0; row < p; ++row) {
                T v = M1[row][p];
                M1[row][p] = 0;
                for (int i = 0; i < N; ++i)
                    M0[i][p] -= v * M0[i][row];
            }
            for (int i = 0; i < N; ++i)
                std::swap(M0[i][p], M1[i][p]);

            --p;
            continue;
        }

        if (pivot != p) {
            M1[pivot].swap(M1[p]);
            M0[pivot].swap(M0[p]);
            detAdetBinv *= -1;
        }

        T v = M1[p][p], vinv = v.inv();
        detAdetBinv *= v;
        for (int col = 0; col < N; ++col) {
            M0[p][col] *= vinv;
            M1[p][col] *= vinv;
        }

        for (int row = 0; row < N; ++row) {
            if (row == p)
                continue;
            T v = M1[row][p];
            for (int col = 0; col < N; ++col) {
                M0[row][col] -= M0[p][col] * v;
                M1[row][col] -= M1[p][col] * v;
            }
        }
    }

    for (auto &vec : M0) {
        for (auto &x : vec)
            x = -x;
    }
    Matrix<T> tmp_mat(N, N);
    tmp_mat.a = std::move(M0);
    hessenberg_reduction(tmp_mat);
    auto poly = characteristic_poly_of_hessenberg(tmp_mat);
    for (auto &x : poly)
        x *= detAdetBinv;

    poly.erase(poly.begin(), poly.begin() + multiply_by_x);
    poly.resize(N + 1);
    return poly;
}
} // namespace cp
