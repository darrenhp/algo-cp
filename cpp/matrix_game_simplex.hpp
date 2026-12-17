#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace cpgame {

// Solves 2-player zero-sum matrix game value V using Simplex on the LP reduction.
inline double solve_zero_sum_matrix_game(const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    double min_val = A[0][0];
    for (const auto &row : A)
        for (double v : row) min_val = std::min(min_val, v);
    double shift = (min_val <= 1.0) ? (1.0 - min_val) : 0.0;

    std::vector<std::vector<double>> tab(m + 1, std::vector<double>(n + 1, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) tab[i][j] = A[i][j] + shift;
        tab[i][n] = 1.0;
    }
    for (int j = 0; j < n; ++j) tab[m][j] = -1.0;

    constexpr double EPS = 1e-10;
    while (true) {
        int col = -1;
        for (int j = 0; j < n; ++j) {
            if (tab[m][j] < -EPS && (col == -1 || tab[m][j] < tab[m][col])) col = j;
        }
        if (col == -1) break;
        int row = -1;
        double best_ratio = std::numeric_limits<double>::infinity();
        for (int i = 0; i < m; ++i) {
            if (tab[i][col] > EPS) {
                double r = tab[i][n] / tab[i][col];
                if (r < best_ratio) { best_ratio = r; row = i; }
            }
        }
        if (row == -1) break;
        double piv = tab[row][col];
        for (int j = 0; j <= n; ++j) tab[row][j] /= piv;
        for (int i = 0; i <= m; ++i) {
            if (i == row || std::abs(tab[i][col]) < EPS) continue;
            double f = tab[i][col];
            for (int j = 0; j <= n; ++j) tab[i][j] -= f * tab[row][j];
        }
    }
    double max_sum_y = tab[m][n];
    return 1.0 / max_sum_y - shift;
}

} // namespace cpgame
