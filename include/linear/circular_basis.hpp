#pragma once
#include <utility>
#include "matrix.hpp"

// 周期二值基展开 · O(n²)
// 依次生成周期为二的幂的正负一方波与逆变换矩阵。
// 参数 k 对应维数 2^k，维数需要可逆。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/circular_binary_expansion.hpp
namespace cp {
template <typename MODINT>
std::pair<Matrix<MODINT>, Matrix<MODINT>> circular_binary_expansion(int lgdim) {
    const int D = 1 << lgdim;
    const MODINT invD = MODINT(1) / D;
    Matrix<MODINT> trans(D, D), transinv(D, D);
    for (int i = 0; i < D; i++)
        trans[i][0] = transinv[0][i] = 1;
    int h = 1;
    for (int d = 1; d * 2 <= D; d *= 2) {
        int z = d * 2;
        for (int xl = -d + 1; xl <= 0; xl++) {
            for (int i = 0; i < D; i++)
                trans[i][h] = (!(((i - xl) / d) & 1) ? 1 : -1);
            if (h == 1) {
                for (int i = 0; i < D; i++)
                    transinv[h][i] = i % 2 ? -1 : 1;
            } else {
                for (int i = 0; i < D; i++) {
                    int md = (i + z) % (d * 2);
                    if (md == 0 or md == d + 1)
                        transinv[h][i] = d / 2;
                    if (md == 1 or md == d)
                        transinv[h][i] = -d / 2;
                }
            }
            h++;
            z--;
        }
    }
    for (int i = 0; i < D; i++) {
        for (int j = 0; j < D; j++)
            transinv[i][j] *= invD;
    }
    return {trans, transinv};
}
} // namespace cp
