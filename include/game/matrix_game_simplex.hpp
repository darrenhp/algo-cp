#pragma once
#include "zero_sum_complete.hpp"
#include <cassert>
#include <vector>

// 用线性规划求解零和矩阵博弈。矩阵元素为行玩家的收益。
namespace cp {

// 只求非空零和矩阵 A 的博弈值。行玩家最大化收益，列玩家最小化收益。
inline double solve_zero_sum_matrix_game(const std::vector<std::vector<double>> &A) {
    assert(!A.empty() && !A[0].empty());
    return solve_matrix_game_full(A).value;
}

}
