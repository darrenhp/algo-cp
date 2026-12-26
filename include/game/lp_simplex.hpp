#pragma once
#include "stochastic_game.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 单纯形法。区分无可行解、无界与取得有限最优值三种情况。
namespace cp {

struct TwoPhaseSimplex {
    // 让第 col 列的变量换入第 row 行的基，消去其余行的该列系数。行列从 0 开始，主元须非零。
    static void pivot(std::vector<std::vector<double>> &tab,
                      std::vector<int> &basis,
                      int row,
                      int col) {
        int R = static_cast<int>(tab.size()) - 1;
        int rhs_col = static_cast<int>(tab[0].size()) - 1;
        double inv = 1.0 / tab[row][col];
        for (int j = 0; j <= rhs_col; ++j) {
            if (std::abs(tab[row][j]) > 1e-15) tab[row][j] *= inv;
            else tab[row][j] = 0.0;
        }
        tab[row][col] = 1.0;
        for (int i = 0; i <= R; ++i) if (i != row && std::abs(tab[i][col]) > 1e-15) {
            double f = tab[i][col];
            for (int j = 0; j <= rhs_col; ++j) if (std::abs(tab[row][j]) > 1e-15) tab[i][j] -= f * tab[row][j];
            tab[i][col] = 0.0;
        }
        basis[row] = col;
    }

    // 在前 active_cols 列内寻找能改进目标的换基。找不到离基行时返回 false。
    // 返回 true 表示已无改进方向或达到迭代上限，后者不保证最优。
    static bool run_simplex(std::vector<std::vector<double>> &tab,
                            std::vector<int> &basis,
                            int active_cols,
                            int max_iter = 200000) {
        int R = static_cast<int>(tab.size()) - 1;
        int rhs_col = static_cast<int>(tab[0].size()) - 1;
        constexpr double EPS = 1e-9;
        int stall = 0;
        double last_rhs = tab[R][rhs_col];
        for (int iter = 0; iter < max_iter; ++iter) {
            bool use_bland = (stall >= 24);
            int col = -1;
            if (use_bland) {
                for (int j = 0; j < active_cols; ++j) if (tab[R][j] < -EPS) {
                    col = j;
                    break;
                }
            } else {
                double best_c = -EPS;
                for (int j = 0; j < active_cols; ++j) if (tab[R][j] < best_c) {
                    best_c = tab[R][j];
                    col = j;
                }
            }
            if (col == -1) return true;

            int row = -1;
            double best_ratio = std::numeric_limits<double>::infinity();
            for (double piv_thresh : {1e-10, 1e-12}) {
                for (int i = 0; i < R; ++i) if (tab[i][col] > piv_thresh) {
                    double r = std::max(0.0, tab[i][rhs_col]) / tab[i][col];
                    if (r < best_ratio - 1e-12 ||
                        (std::abs(r - best_ratio) <= 1e-12 &&
                         (row == -1 || basis[i] < basis[row]))) {
                        best_ratio = r;
                        row = i;
                    }
                }
                if (row != -1) break;
            }
            if (row == -1) return false;

            pivot(tab, basis, row, col);
            if (tab[R][rhs_col] > last_rhs + 1e-11) {
                last_rhs = tab[R][rhs_col];
                stall = 0;
            } else {
                ++stall;
            }
        }
        return true;
    }

    // 第一阶段结束后，尽量用编号小于 col_art_start 的列替换仍在基中的人工变量。
    static void drive_out_artificial(std::vector<std::vector<double>> &tab,
                                     std::vector<int> &basis,
                                     int col_art_start) {
        int R = static_cast<int>(tab.size()) - 1;
        for (int i = 0; i < R; ++i) if (basis[i] >= col_art_start) {
            int piv_col = -1;
            double best_abs = 1e-9;
            for (int j = 0; j < col_art_start; ++j) if (std::abs(tab[i][j]) > best_abs) {
                best_abs = std::abs(tab[i][j]);
                piv_col = j;
            }
            if (piv_col != -1) pivot(tab, basis, i, piv_col);
        }
    }

    // 切换优化目标时重建目标行，按当前基消去基本变量的系数，得到新的检验数。
    static void set_objective(std::vector<std::vector<double>> &tab,
                              const std::vector<int> &basis,
                              const std::vector<double> &cost,
                              int active_cols) {
        int R = static_cast<int>(tab.size()) - 1;
        int rhs_col = static_cast<int>(tab[0].size()) - 1;
        std::ranges::fill(tab[R], 0.0);
        for (int j = 0; j < active_cols && j < static_cast<int>(cost.size()); ++j) tab[R][j] = cost[j];
        for (int i = 0; i < R; ++i) if (basis[i] >= 0 && basis[i] < active_cols) {
            double cb = tab[R][basis[i]];
            if (std::abs(cb) > 1e-13) {
                for (int j = 0; j < active_cols; ++j) tab[R][j] -= cb * tab[i][j];
                tab[R][rhs_col] -= cb * tab[i][rhs_col];
            }
        }
    }
};

struct LinearProgram {
    enum class Sense { LE, EQ, GE };

    struct Constraint {
        std::vector<double> a;
        Sense sense = Sense::LE;
        double b = 0.0;
    };

    struct Result {
        bool feasible = false;
        bool bounded = true;
        double objective = 0.0;
        std::vector<double> x;
    };

    int n_vars = 0;
    std::vector<Constraint> cons;

    // 创建含 n_vars_ 个非负变量的线性规划，变量编号为 [0,n_vars_)。
    explicit LinearProgram(int n_vars_ = 0) : n_vars(n_vars_) { assert(n_vars >= 0); }

    // 添加约束 a·x ≤、= 或 ≥ b，系数按变量编号排列。若 b 为负则整行变号并反转不等号。
    void add_constraint(std::vector<double> a, Sense sense, double b) {
        assert(static_cast<int>(a.size()) == n_vars);
        if (b < 0.0) {
            for (double &v : a) v = -v;
            b = -b;
            if (sense == Sense::LE) sense = Sense::GE;
            else if (sense == Sense::GE) sense = Sense::LE;
        }
        cons.push_back({std::move(a), sense, b});
    }

    // 在所有约束下最小化 c·x，maximize 为真时改为最大化。
    // 先检查 feasible 和 bounded 均为真，再读取目标值 objective 与解向量 x。
    Result solve(const std::vector<double> &c, bool maximize = false) const {
        assert(static_cast<int>(c.size()) == n_vars);
        int R = static_cast<int>(cons.size());
        if (R == 0) {
            Result res;
            res.feasible = true;
            res.x.assign(n_vars, 0.0);
            for (int j = 0; j < n_vars; ++j) {
                double cj = maximize ? -c[j] : c[j];
                if (cj < -1e-12) res.bounded = false;
            }
            return res;
        }

        int n_slk = 0, n_art = 0;
        std::vector<int> slk_col(R, -1), art_col(R, -1);
        for (int i = 0; i < R; ++i) {
            if (cons[i].sense == Sense::LE) {
                slk_col[i] = n_vars + n_slk++;
            } else if (cons[i].sense == Sense::EQ) {
                art_col[i] = n_art++;
            } else {
                slk_col[i] = n_vars + n_slk++;
                if (cons[i].b > 1e-12) art_col[i] = n_art++;
            }
        }

        int col_art = n_vars + n_slk;
        int rhs_col = col_art + n_art;
        std::vector<std::vector<double>> tab(R + 1, std::vector<double>(rhs_col + 1, 0.0));
        std::vector<int> basis(R, -1);

        for (int i = 0; i < R; ++i) {
            const auto &con = cons[i];
            if (con.sense == Sense::GE && con.b <= 1e-12) {
                for (int j = 0; j < n_vars; ++j) tab[i][j] = -con.a[j];
                tab[i][slk_col[i]] = 1.0;
                basis[i] = slk_col[i];
            } else {
                for (int j = 0; j < n_vars; ++j) tab[i][j] = con.a[j];
                if (con.sense == Sense::LE) {
                    tab[i][slk_col[i]] = 1.0;
                    basis[i] = slk_col[i];
                } else if (con.sense == Sense::EQ) {
                    int ac = col_art + art_col[i];
                    tab[i][ac] = 1.0;
                    basis[i] = ac;
                } else {
                    tab[i][slk_col[i]] = -1.0;
                    int ac = col_art + art_col[i];
                    tab[i][ac] = 1.0;
                    basis[i] = ac;
                }
                tab[i][rhs_col] = con.b;
            }
        }

        // 第一阶段最小化人工变量之和。若最小值仍为正，原约束无可行解。
        if (n_art > 0) {
            for (int j = col_art; j < rhs_col; ++j) tab[R][j] = 1.0;
            for (int i = 0; i < R; ++i) if (basis[i] >= col_art) {
                for (int j = 0; j <= rhs_col; ++j) tab[R][j] -= tab[i][j];
            }
            TwoPhaseSimplex::run_simplex(tab, basis, rhs_col);
            if (std::abs(tab[R][rhs_col]) > 1e-5) return {false, true, 0.0, {}};
            TwoPhaseSimplex::drive_out_artificial(tab, basis, col_art);
        }

        // 第二阶段只允许原变量和松弛、剩余变量入基，按原目标继续优化。
        std::vector<double> cost(col_art, 0.0);
        for (int j = 0; j < n_vars; ++j) cost[j] = maximize ? -c[j] : c[j];
        TwoPhaseSimplex::set_objective(tab, basis, cost, col_art);
        bool bounded = TwoPhaseSimplex::run_simplex(tab, basis, col_art);

        Result res;
        res.feasible = true;
        res.bounded = bounded;
        res.x.assign(n_vars, 0.0);
        for (int i = 0; i < R; ++i) if (basis[i] >= 0 && basis[i] < n_vars) res.x[basis[i]] = std::max(0.0, tab[i][rhs_col]);
        res.objective = maximize ? tab[R][rhs_col] : -tab[R][rhs_col];
        return res;
    }
};

}
