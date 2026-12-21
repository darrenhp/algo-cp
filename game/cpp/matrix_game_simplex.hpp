#pragma once
#include "zero_sum_complete.hpp"
#include <cassert>
#include <vector>

namespace cp {

// Solves 2-player zero-sum matrix game value V using Simplex / dominance reduction.
inline double solve_zero_sum_matrix_game(const std::vector<std::vector<double>> &A) {
    assert(!A.empty() && !A[0].empty());
    return solve_matrix_game_full(A).value;
}

} // namespace cp
