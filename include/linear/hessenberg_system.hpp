#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "../number/dual_number.hpp"

// Hessenberg 方程组 · O(n²)
// 把每一块的首个未知数视为参数，先顺推线性表达式，遇到断点再确定参数并回填。
// 系数矩阵非奇异，下 Hessenberg 只允许主对角线上方一条非零副对角线。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/hessenberg_system.hpp
namespace cp {
template <class T>
std::vector<T> solve_lower_hessenberg(const std::vector<std::vector<T>> &A, const std::vector<T> &b) {
    const int N = A.size();
    if (!N)
        return {};
    assert(int(A[0].size()) == N and int(b.size()) == N);

    using dual = DualNumber<T>;
    std::vector<dual> sol(N);
    for (int h = 0; h < N;) {
        sol[h] = dual(0, 1);
        for (int i = h;; ++i) {
            dual y = b[i];
            for (int j = 0; j <= i; ++j)
                y -= sol[j] * A[i][j];
            T a = i + 1 < N ? A[i][i + 1] : T();
            if (a == T()) {
                T x0 = y.root();
                while (h <= i)
                    sol[h] = sol[h].eval(x0), ++h;
                break;
            } else {
                sol[i + 1] = y / a;
            }
        }
    }
    std::vector<T> ret(N);
    for (int i = 0; i < N; ++i)
        ret[i] = sol[i].a;
    return ret;
}

template <class T>
std::vector<T> solve_upper_hessenberg(std::vector<std::vector<T>> A, std::vector<T> b) {
    std::reverse(A.begin(), A.end());
    for (auto &v : A)
        std::reverse(v.begin(), v.end());
    std::reverse(b.begin(), b.end());
    auto ret = solve_lower_hessenberg(A, b);
    std::reverse(ret.begin(), ret.end());
    return ret;
}
} // namespace cp
