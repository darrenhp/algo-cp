

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. Gaussian Elimination (Square Linear Systems & Partial-Pivot Solver)
// -----------------------------------------------------------------------------

/// Solves M * x = b via partial pivoting. Returns {false, {}} if near-singular.
inline std::pair<bool, std::vector<double>> solve_square_linear(
    std::vector<std::vector<double>> M, std::vector<double> b, double eps = 1e-11) {
    int n = static_cast<int>(M.size());
    if (n == 0) return {true, {}};
    assert(static_cast<int>(b.size()) == n);
    for (int col = 0; col < n; ++col) {
        int piv = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::abs(M[row][col]) > std::abs(M[piv][col])) piv = row;
        }
        if (std::abs(M[piv][col]) <= eps) return {false, {}};
        std::swap(M[col], M[piv]);
        std::swap(b[col], b[piv]);
        double inv = 1.0 / M[col][col];
        for (int j = col; j < n; ++j) M[col][j] *= inv;
        b[col] *= inv;
        for (int row = 0; row < n; ++row) if (row != col && std::abs(M[row][col]) > 1e-15) {
            double f = M[row][col];
            for (int j = col; j < n; ++j) M[row][j] -= f * M[col][j];
            b[row] -= f * b[col];
        }
    }
    return {true, std::move(b)};
}

/// Solves A * x = b with partial pivoting (skipping zero-pivot columns, suitable
/// for stochastic / Markov expectation systems).
inline std::vector<double> solve_linear_system(std::vector<std::vector<double>> A,
                                               std::vector<double> b) {
    int n = static_cast<int>(A.size());
    assert(static_cast<int>(b.size()) == n);
    for (int col = 0; col < n; ++col) {
        int piv = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::abs(A[row][col]) > std::abs(A[piv][col])) piv = row;
        }
        std::swap(A[col], A[piv]);
        std::swap(b[col], b[piv]);
        double diag = A[col][col];
        if (std::abs(diag) < 1e-12) continue;
        for (int j = col; j < n; ++j) A[col][j] /= diag;
        b[col] /= diag;
        for (int row = 0; row < n; ++row) if (row != col && std::abs(A[row][col]) >= 1e-12) {
            double f = A[row][col];
            for (int j = col; j < n; ++j) A[row][j] -= f * A[col][j];
            b[row] -= f * b[col];
        }
    }
    return b;
}

// -----------------------------------------------------------------------------
// 2. Shared Two-Phase Simplex Engine (Hybrid Dantzig + Bland Anti-Cycling)
// -----------------------------------------------------------------------------

struct TwoPhaseSimplex {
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
            if (row == -1) return false; // Unbounded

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

/// Standard-form LP solver for x >= 0: supports <=, =, >= constraints and minimize/maximize.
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
        double objective = 0.0; // min c^T x (or max c^T x if maximize=true)
        std::vector<double> x;
    };

    int n_vars = 0;
    std::vector<Constraint> cons;

    explicit LinearProgram(int n_vars_ = 0) : n_vars(n_vars_) { assert(n_vars >= 0); }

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
            } else { // GE with b >= 0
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
                // -a^T x + s = 0 gives slack s basic immediately with RHS = 0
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

        if (n_art > 0) {
            for (int j = col_art; j < rhs_col; ++j) tab[R][j] = 1.0;
            for (int i = 0; i < R; ++i) if (basis[i] >= col_art) {
                for (int j = 0; j <= rhs_col; ++j) tab[R][j] -= tab[i][j];
            }
            TwoPhaseSimplex::run_simplex(tab, basis, rhs_col);
            if (std::abs(tab[R][rhs_col]) > 1e-5) return {false, true, 0.0, {}};
            TwoPhaseSimplex::drive_out_artificial(tab, basis, col_art);
        }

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

} // namespace cp


#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

struct MatrixGameSolution {
    double value = 0.0;
    std::vector<double> p; // Row player optimal mixed strategy (length m)
    std::vector<double> q; // Col player optimal mixed strategy (length n)
};

// Iterated Elimination of Strictly Dominated Strategies (for 2-player zero-sum matrix A).
// Also returns surviving original row and column indices.
struct DominanceResult {
    std::vector<int> rows, cols;
    std::vector<std::vector<double>> A_reduced;
};

inline DominanceResult reduce_dominated_zero_sum(const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    auto rows = std::views::iota(0, m) | std::ranges::to<std::vector>();
    auto cols = std::views::iota(0, n) | std::ranges::to<std::vector>();

    constexpr double EPS = 1e-11;
    bool changed = true;
    while (changed) {
        changed = false;
        // Row i weakly/strictly dominated by row k if A[i][j] <= A[k][j] for all active j
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            bool dom = false;
            for (int k = 0; k < static_cast<int>(rows.size()); ++k) if (i != k) {
                bool le = true;
                for (int c : cols) if (A[rows[i]][c] > A[rows[k]][c] + EPS) { le = false; break; }
                if (le && rows[i] != rows[k]) {
                    bool strict_lt = false;
                    for (int c : cols) if (A[rows[i]][c] + EPS < A[rows[k]][c]) strict_lt = true;
                    if (strict_lt || rows[i] > rows[k]) { dom = true; break; }
                }
            }
            if (dom) { rows.erase(rows.begin() + i); changed = true; break; }
        }
        if (changed) continue;
        // Col j dominated by col k if A[r][j] >= A[r][k] for all active r (Col minimizes A)
        for (int j = 0; j < static_cast<int>(cols.size()); ++j) {
            bool dom = false;
            for (int k = 0; k < static_cast<int>(cols.size()); ++k) if (j != k) {
                bool ge = true;
                for (int r : rows) if (A[r][cols[j]] + EPS < A[r][cols[k]]) { ge = false; break; }
                if (ge) {
                    bool strict_gt = false;
                    for (int r : rows) if (A[r][cols[j]] > A[r][cols[k]] + EPS) strict_gt = true;
                    if (strict_gt || cols[j] > cols[k]) { dom = true; break; }
                }
            }
            if (dom) { cols.erase(cols.begin() + j); changed = true; break; }
        }
    }

    std::vector<std::vector<double>> red(rows.size(), std::vector<double>(cols.size()));
    for (int i = 0; i < static_cast<int>(rows.size()); ++i)
        for (int j = 0; j < static_cast<int>(cols.size()); ++j)
            red[i][j] = A[rows[i]][cols[j]];
    return {rows, cols, red};
}

// Ferguson Part II.4.5 Exchange-Pivot Simplex returning BOTH value V and optimal mixed strategies (p, q).
inline MatrixGameSolution solve_matrix_game_full(const std::vector<std::vector<double>> &A_in) {
    int orig_m = static_cast<int>(A_in.size());
    int orig_n = static_cast<int>(A_in[0].size());
    assert(orig_m > 0 && orig_n > 0);

    // Quick saddle point check on original matrix
    for (int i = 0; i < orig_m; ++i) {
        double rmin = std::ranges::min(A_in[i]);
        for (int j = 0; j < orig_n; ++j) if (std::abs(A_in[i][j] - rmin) < 1e-11) {
            double cmax = A_in[0][j];
            for (int k = 0; k < orig_m; ++k) cmax = std::max(cmax, A_in[k][j]);
            if (std::abs(cmax - rmin) < 1e-11) {
                MatrixGameSolution sol;
                sol.value = rmin;
                sol.p.assign(orig_m, 0.0); sol.p[i] = 1.0;
                sol.q.assign(orig_n, 0.0); sol.q[j] = 1.0;
                return sol;
            }
        }
    }

    auto dom = reduce_dominated_zero_sum(A_in);
    const auto &A = dom.A_reduced;
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());

    double min_val = A[0][0];
    for (const auto &row : A)
        for (double v : row) min_val = std::min(min_val, v);
    double shift = (min_val <= 1.0) ? (1.0 - min_val) : 0.0;

    // Exchange-basis Simplex tableau (m + 1) x (n + 1):
    // Non-basic variables (columns 0..n-1): initially y_0..y_{n-1} (ids 0..n-1)
    // Basic variables (rows 0..m-1): initially slacks s_0..s_{m-1} (ids n..n+m-1)
    std::vector<std::vector<double>> tab(m + 1, std::vector<double>(n + 1, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) tab[i][j] = A[i][j] + shift;
        tab[i][n] = 1.0;
    }
    for (int j = 0; j < n; ++j) tab[m][j] = -1.0;

    auto col_var = std::views::iota(0, n) | std::ranges::to<std::vector>();
    auto row_var = std::views::iota(n, n + m) | std::ranges::to<std::vector>();

    constexpr double EPS = 1e-10;
    for (int iter = 0; iter < 5000; ++iter) {
        int col = -1;
        // Bland's rule / smallest negative cost
        for (int j = 0; j < n; ++j) {
            if (tab[m][j] < -EPS && (col == -1 || tab[m][j] < tab[m][col] - 1e-12)) col = j;
        }
        if (col == -1) break;
        int row = -1;
        double best_ratio = std::numeric_limits<double>::infinity();
        for (int i = 0; i < m; ++i) if (tab[i][col] > EPS) {
            double r = tab[i][n] / tab[i][col];
            if (r < best_ratio - 1e-12 || (std::abs(r - best_ratio) < 1e-12 && row_var[i] < row_var[row])) {
                best_ratio = r;
                row = i;
            }
        }
        if (row == -1) break;

        double piv = tab[row][col];
        for (int i = 0; i <= m; ++i) if (i != row) {
            for (int j = 0; j <= n; ++j) if (j != col) tab[i][j] -= tab[i][col] * tab[row][j] / piv;
        }
        for (int j = 0; j <= n; ++j) if (j != col) tab[row][j] /= piv;
        for (int i = 0; i <= m; ++i) if (i != row) tab[i][col] = -tab[i][col] / piv;
        tab[row][col] = 1.0 / piv;
        std::swap(row_var[row], col_var[col]);
    }

    double sum_opt = tab[m][n];
    double v_shifted = 1.0 / sum_opt;
    std::vector<double> p_red(m, 0.0), q_red(n, 0.0);
    for (int i = 0; i < m; ++i) {
        if (row_var[i] < n) q_red[row_var[i]] = std::max(0.0, tab[i][n] * v_shifted);
    }
    for (int j = 0; j < n; ++j) {
        if (col_var[j] >= n) p_red[col_var[j] - n] = std::max(0.0, tab[m][j] * v_shifted);
    }

    auto normalize_prob = [](std::vector<double> &v) {
        double s = 0.0;
        for (double x : v) s += x;
        if (s > 0.0) for (double &x : v) x /= s;
    };
    normalize_prob(p_red);
    normalize_prob(q_red);

    MatrixGameSolution sol;
    sol.value = v_shifted - shift;
    sol.p.assign(orig_m, 0.0);
    sol.q.assign(orig_n, 0.0);
    for (int i = 0; i < m; ++i) sol.p[dom.rows[i]] = p_red[i];
    for (int j = 0; j < n; ++j) sol.q[dom.cols[j]] = q_red[j];
    return sol;
}

// Ferguson Part II.2.4: Fast O(n log n) Lower-Envelope solver for 2 x n matrix games.
// Player I plays row 0 with prob p, row 1 with prob (1 - p); seeks max_p min_j (p*r0[j] + (1-p)*r1[j]).
inline MatrixGameSolution solve_2xn_envelope(const std::vector<double> &r0,
                                             const std::vector<double> &r1) {
    int n = static_cast<int>(r0.size());
    assert(static_cast<int>(r1.size()) == n && n >= 1);
    // f_j(p) = (r0[j] - r1[j]) * p + r1[j] on p in [0, 1].
    // Ternary search works in O(n log(1/eps)) cleanly and avoids collinear envelope corner cases;
    // then solve active 2x2 or 1-column equality for exact value!
    double lo = 0.0, hi = 1.0;
    auto eval = [&](double p) {
        double ans = std::numeric_limits<double>::infinity();
        for (int j = 0; j < n; ++j) ans = std::min(ans, p * r0[j] + (1.0 - p) * r1[j]);
        return ans;
    };
    for (int it = 0; it < 90; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (eval(m1) < eval(m2)) lo = m1;
        else hi = m2;
    }
    double p_opt = 0.5 * (lo + hi);
    double val = eval(p_opt);
    MatrixGameSolution sol;
    sol.value = val;
    sol.p = {p_opt, 1.0 - p_opt};
    sol.q.assign(n, 0.0);

    // Recover q from active lines at p_opt (either boundary p=0/1 or two opposing slopes)
    std::vector<int> pos_j, neg_j, zero_j;
    for (int j = 0; j < n; ++j) {
        double v = p_opt * r0[j] + (1.0 - p_opt) * r1[j];
        if (std::abs(v - val) < 1e-7) {
            double s = r0[j] - r1[j];
            if (s > 1e-9) pos_j.push_back(j);
            else if (s < -1e-9) neg_j.push_back(j);
            else zero_j.push_back(j);
        }
    }
    if (!zero_j.empty()) {
        sol.q[zero_j[0]] = 1.0;
    } else if (!pos_j.empty() && !neg_j.empty()) {
        int j1 = pos_j[0], j2 = neg_j[0];
        double s1 = r0[j1] - r1[j1], s2 = r0[j2] - r1[j2];
        // q * s1 + (1 - q) * s2 = 0 => q = -s2 / (s1 - s2)
        double q1 = -s2 / (s1 - s2);
        sol.q[j1] = q1;
        sol.q[j2] = 1.0 - q1;
    } else {
        for (int j = 0; j < n; ++j) if (std::abs(p_opt * r0[j] + (1.0 - p_opt) * r1[j] - val) < 1e-7) {
            sol.q[j] = 1.0;
            break;
        }
    }
    return sol;
}

// Ferguson Part II.4.7: Brown-Robinson Fictitious Play iterative solver.
inline MatrixGameSolution fictitious_play(const std::vector<std::vector<double>> &A, int iters = 20000) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    std::vector<int> cnt_p(m, 0), cnt_q(n, 0);
    std::vector<double> col_sum(n, 0.0), row_sum(m, 0.0);

    int cur_i = 0;
    cnt_p[cur_i] = 1;
    for (int j = 0; j < n; ++j) col_sum[j] += A[cur_i][j];

    for (int t = 1; t <= iters; ++t) {
        int best_j = 0;
        for (int j = 1; j < n; ++j) if (col_sum[j] < col_sum[best_j]) best_j = j;
        ++cnt_q[best_j];
        for (int i = 0; i < m; ++i) row_sum[i] += A[i][best_j];

        int best_i = 0;
        for (int i = 1; i < m; ++i) if (row_sum[i] > row_sum[best_i]) best_i = i;
        ++cnt_p[best_i];
        for (int j = 0; j < n; ++j) col_sum[j] += A[best_i][j];
    }

    MatrixGameSolution sol;
    sol.p.resize(m);
    sol.q.resize(n);
    for (int i = 0; i < m; ++i) sol.p[i] = static_cast<double>(cnt_p[i]) / (iters + 1);
    for (int j = 0; j < n; ++j) sol.q[j] = static_cast<double>(cnt_q[j]) / iters;
    sol.value = 0.0;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) sol.value += sol.p[i] * A[i][j] * sol.q[j];
    return sol;
}

// Ferguson Part II.6 & Appendix 2: Shapley Stochastic Zero-Sum Game (contraction Bellman operator).
// State k has immediate reward r[k][i][j] and transition probability P[k][i][j][nxt] (sum <= 1 - s).
struct ShapleyStochasticGame {
    struct State {
        int m, n;
        std::vector<std::vector<double>> reward;
        std::vector<std::vector<std::vector<double>>> trans; // [i][j][next_state]
    };

    int n_states;
    std::vector<State> states;

    explicit ShapleyStochasticGame(int n_states_) : n_states(n_states_), states(n_states_) {}

    void set_state(int k, std::vector<std::vector<double>> reward,
                   std::vector<std::vector<std::vector<double>>> trans) {
        int m = static_cast<int>(reward.size());
        int n = static_cast<int>(reward[0].size());
        states[k] = {m, n, std::move(reward), std::move(trans)};
    }

    std::pair<std::vector<double>, std::vector<MatrixGameSolution>> solve(
        double tol = 1e-10, int max_iter = 2000) const {
        std::vector<double> v(n_states, 0.0), nv(n_states, 0.0);
        std::vector<MatrixGameSolution> sols(n_states);

        for (int it = 0; it < max_iter; ++it) {
            double max_diff = 0.0;
            for (int k = 0; k < n_states; ++k) {
                const auto &st = states[k];
                std::vector<std::vector<double>> mat(st.m, std::vector<double>(st.n, 0.0));
                for (int i = 0; i < st.m; ++i) {
                    for (int j = 0; j < st.n; ++j) {
                        double val = st.reward[i][j];
                        for (int nxt = 0; nxt < n_states; ++nxt) val += st.trans[i][j][nxt] * v[nxt];
                        mat[i][j] = val;
                    }
                }
                sols[k] = solve_matrix_game_full(mat);
                nv[k] = sols[k].value;
                max_diff = std::max(max_diff, std::abs(nv[k] - v[k]));
            }
            v = nv;
            if (max_diff < tol) break;
        }
        return {v, sols};
    }
};

// Ferguson Part II.7.3: Concave-Convex Continuous Zero-Sum Game on [xL, xR] x [yL, yR].
// When A(x, y) is concave in x and convex in y, pure minimax value equals max_x min_y A(x, y).
template <class Payoff>
inline std::pair<double, std::pair<double, double>> solve_concave_convex_game(
    double xL, double xR, double yL, double yR, Payoff A, int outer_it = 70, int inner_it = 70) {
    auto min_over_y = [&](double x) {
        double lo = yL, hi = yR;
        for (int it = 0; it < inner_it; ++it) {
            double m1 = lo + (hi - lo) / 3.0;
            double m2 = hi - (hi - lo) / 3.0;
            if (A(x, m1) < A(x, m2)) hi = m2;
            else lo = m1;
        }
        double ym = 0.5 * (lo + hi);
        return std::make_pair(A(x, ym), ym);
    };

    double lo = xL, hi = xR;
    for (int it = 0; it < outer_it; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (min_over_y(m1).first < min_over_y(m2).first) lo = m1;
        else hi = m2;
    }
    double x_opt = 0.5 * (lo + hi);
    auto [val, y_opt] = min_over_y(x_opt);
    return {val, {x_opt, y_opt}};
}

// Ferguson Part II.5: Extensive-Form Game Tree (Chance + Information Sets) ->
// Strategic Form Matrix reduction (exact expected payoff matrix for behavioral / mixed analysis).
struct ExtensiveZeroSumTree {
    enum class NodeType { TERMINAL, CHANCE, PLAYER1, PLAYER2 };
    struct Edge { int action_idx, to; double prob; };
    struct Node {
        NodeType type = NodeType::TERMINAL;
        int info_set = -1;
        double payoff = 0.0;
        std::vector<Edge> children;
    };

    std::vector<Node> nodes;
    std::vector<int> p1_choices; // number of actions in info set s
    std::vector<int> p2_choices;

    int add_terminal(double payoff) {
        int id = static_cast<int>(nodes.size());
        nodes.push_back({NodeType::TERMINAL, -1, payoff, {}});
        return id;
    }
    int add_chance(std::vector<std::pair<double, int>> branches) {
        int id = static_cast<int>(nodes.size());
        Node nd{NodeType::CHANCE, -1, 0.0, {}};
        for (int i = 0; i < static_cast<int>(branches.size()); ++i) {
            nd.children.push_back({i, branches[i].second, branches[i].first});
        }
        nodes.push_back(std::move(nd));
        return id;
    }
    int add_decision(bool is_p1, int info_set, std::vector<int> child_ids) {
        auto &choices = is_p1 ? p1_choices : p2_choices;
        if (info_set >= static_cast<int>(choices.size())) choices.resize(info_set + 1, 0);
        choices[info_set] = static_cast<int>(child_ids.size());
        int id = static_cast<int>(nodes.size());
        Node nd{is_p1 ? NodeType::PLAYER1 : NodeType::PLAYER2, info_set, 0.0, {}};
        for (int a = 0; a < static_cast<int>(child_ids.size()); ++a) {
            nd.children.push_back({a, child_ids[a], 1.0});
        }
        nodes.push_back(std::move(nd));
        return id;
    }

    MatrixGameSolution solve(int root) const {
        auto enum_strats = [](const std::vector<int> &choices) {
            std::vector<std::vector<int>> all{{}};
            for (int c : choices) {
                std::vector<std::vector<int>> nxt;
                int lim = std::max(1, c);
                for (const auto &s : all) {
                    for (int a = 0; a < lim; ++a) {
                        auto ns = s;
                        ns.push_back(a);
                        nxt.push_back(std::move(ns));
                    }
                }
                all.swap(nxt);
            }
            return all;
        };
        auto S1 = enum_strats(p1_choices);
        auto S2 = enum_strats(p2_choices);
        int m = static_cast<int>(S1.size()), n = static_cast<int>(S2.size());

        auto eval = [&](this auto &&self, int u, const std::vector<int> &s1, const std::vector<int> &s2) -> double {
            const auto &nd = nodes[u];
            if (nd.type == NodeType::TERMINAL) return nd.payoff;
            if (nd.type == NodeType::CHANCE) {
                double ans = 0.0;
                for (const auto &e : nd.children) ans += e.prob * self(e.to, s1, s2);
                return ans;
            }
            int a = (nd.type == NodeType::PLAYER1) ? s1[nd.info_set] : s2[nd.info_set];
            return self(nd.children[a].to, s1, s2);
        };

        std::vector<std::vector<double>> A(m, std::vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = eval(root, S1[i], S2[j]);
        return solve_matrix_game_full(A);
    }
};

} // namespace cp

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

// General-Sum Bimatrix Games (A for Player 1, B for Player 2) - Ferguson Part III.

// 1. Iterated Elimination of Strictly Dominated Strategies (IESDS) for Bimatrix (A, B).
struct BimatrixIESDS {
    std::vector<int> rows, cols;
    std::vector<std::vector<double>> A, B;
};

inline BimatrixIESDS bimatrix_iesds(const std::vector<std::vector<double>> &A_in,
                                    const std::vector<std::vector<double>> &B_in) {
    int m = static_cast<int>(A_in.size());
    int n = static_cast<int>(A_in[0].size());
    auto rows = std::views::iota(0, m) | std::ranges::to<std::vector>();
    auto cols = std::views::iota(0, n) | std::ranges::to<std::vector>();
    constexpr double EPS = 1e-11;

    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            bool strictly_dom = false;
            for (int k = 0; k < static_cast<int>(rows.size()); ++k) if (i != k) {
                bool ok = true;
                for (int c : cols) if (A_in[rows[i]][c] + EPS >= A_in[rows[k]][c]) { ok = false; break; }
                if (ok) { strictly_dom = true; break; }
            }
            if (strictly_dom) { rows.erase(rows.begin() + i); changed = true; break; }
        }
        if (changed) continue;
        for (int j = 0; j < static_cast<int>(cols.size()); ++j) {
            bool strictly_dom = false;
            for (int k = 0; k < static_cast<int>(cols.size()); ++k) if (j != k) {
                bool ok = true;
                for (int r : rows) if (B_in[r][cols[j]] + EPS >= B_in[r][cols[k]]) { ok = false; break; }
                if (ok) { strictly_dom = true; break; }
            }
            if (strictly_dom) { cols.erase(cols.begin() + j); changed = true; break; }
        }
    }

    std::vector<std::vector<double>> Ar(rows.size(), std::vector<double>(cols.size()));
    std::vector<std::vector<double>> Br(rows.size(), std::vector<double>(cols.size()));
    for (int i = 0; i < static_cast<int>(rows.size()); ++i)
        for (int j = 0; j < static_cast<int>(cols.size()); ++j) {
            Ar[i][j] = A_in[rows[i]][cols[j]];
            Br[i][j] = B_in[rows[i]][cols[j]];
        }
    return {rows, cols, Ar, Br};
}

// 2. Safety Levels (Maximin guaranteed payoff for Player I & II) - Ferguson Part III.1.5.
inline std::pair<double, double> bimatrix_safety_levels(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    double v1 = solve_matrix_game_full(A).value;
    int m = static_cast<int>(B.size()), n = static_cast<int>(B[0].size());
    std::vector<std::vector<double>> BT(n, std::vector<double>(m));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) BT[j][i] = B[i][j];
    double v2 = solve_matrix_game_full(BT).value;
    return {v1, v2};
}

// 3. All Pure Strategy Nash Equilibria (PSE) - Ferguson Part III.2.3.
inline std::vector<std::pair<int, int>> bimatrix_all_pse(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    std::vector<double> col_best_A(n, -1e30), row_best_B(m, -1e30);
    for (int j = 0; j < n; ++j)
        for (int i = 0; i < m; ++i) col_best_A[j] = std::max(col_best_A[j], A[i][j]);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) row_best_B[i] = std::max(row_best_B[i], B[i][j]);

    std::vector<std::pair<int, int>> eq;
    constexpr double EPS = 1e-10;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            if (A[i][j] + EPS >= col_best_A[j] && B[i][j] + EPS >= row_best_B[i])
                eq.push_back({i, j});
    return eq;
}

struct NashEquilibrium {
    std::vector<double> p, q;
    double u1 = 0.0, u2 = 0.0;
};

// 4. Support Enumeration for Mixed-Strategy Nash Equilibria in Bimatrix Games (m, n <= 12).
// Finds all non-degenerate square-support mixed equilibria plus pure equilibria.
inline std::vector<NashEquilibrium> bimatrix_mixed_nash(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    assert(m <= 12 && n <= 12);

    std::vector<NashEquilibrium> out;
    int max_k = std::min(m, n);
    constexpr double EPS = 1e-8;

    auto gen_subsets = [](int N, int k) {
        std::vector<std::vector<int>> res;
        std::vector<int> cur(N, 0);
        std::ranges::fill(cur | std::views::drop(N - k), 1);
        do {
            res.push_back(std::views::iota(0, N)
                        | std::views::filter([&](int i) { return cur[i] != 0; })
                        | std::ranges::to<std::vector>());
        } while (std::ranges::next_permutation(cur).found);
        return res;
    };

    for (int k = 1; k <= max_k; ++k) {
        auto subsI = gen_subsets(m, k);
        auto subsJ = gen_subsets(n, k);
        for (const auto &I : subsI) {
            for (const auto &J : subsJ) {
                // Indifference for Player 2 over J: sum_{i in I} p_i B[i][j] = v2, sum p_i = 1
                // Indifference for Player 1 over I: sum_{j in J} A[i][j] q_j = v1, sum q_j = 1
                std::vector<std::vector<double>> MA(k + 1, std::vector<double>(k + 1, 0.0));
                std::vector<std::vector<double>> MB(k + 1, std::vector<double>(k + 1, 0.0));
                std::vector<double> rA(k + 1, 0.0), rB(k + 1, 0.0);
                for (int a = 0; a < k; ++a) {
                    for (int b = 0; b < k; ++b) {
                        MA[a][b] = A[I[a]][J[b]];
                        MB[b][a] = B[I[a]][J[b]];
                    }
                    MA[a][k] = -1.0;
                    MB[a][k] = -1.0;
                    MA[k][a] = 1.0;
                    MB[k][a] = 1.0;
                }
                rA[k] = 1.0;
                rB[k] = 1.0;

                auto [okq, sol_q] = solve_square_linear(MA, rA);
                auto [okp, sol_p] = solve_square_linear(MB, rB);
                if (!okq || !okp) continue;

                double v1 = sol_q[k], v2 = sol_p[k];
                bool valid = true;
                std::vector<double> p(m, 0.0), q(n, 0.0);
                for (int a = 0; a < k; ++a) {
                    if (sol_p[a] < -EPS || sol_q[a] < -EPS) valid = false;
                    p[I[a]] = std::max(0.0, sol_p[a]);
                    q[J[a]] = std::max(0.0, sol_q[a]);
                }
                if (!valid) continue;

                for (int i = 0; i < m && valid; ++i) {
                    double eu1 = 0.0;
                    for (int b = 0; b < k; ++b) eu1 += A[i][J[b]] * q[J[b]];
                    if (eu1 > v1 + EPS) valid = false;
                }
                for (int j = 0; j < n && valid; ++j) {
                    double eu2 = 0.0;
                    for (int a = 0; a < k; ++a) eu2 += p[I[a]] * B[I[a]][j];
                    if (eu2 > v2 + EPS) valid = false;
                }
                if (valid) out.push_back({p, q, v1, v2});
            }
        }
    }
    return out;
}

// 5. General-Sum Extensive-Form Game Tree (Subgame Perfect Equilibrium backward induction)
// Ferguson Part III.1.2.
struct ExtensiveGeneralSumTree {
    enum class Type { TERMINAL, CHANCE, P1, P2 };
    struct Node {
        Type type;
        double u1 = 0.0, u2 = 0.0;
        std::vector<std::pair<double, int>> children; // {prob or unused, child_id}
    };
    std::vector<Node> nodes;

    int add_terminal(double u1, double u2) {
        nodes.push_back({Type::TERMINAL, u1, u2, {}});
        return static_cast<int>(nodes.size()) - 1;
    }
    int add_chance(std::vector<std::pair<double, int>> ch) {
        nodes.push_back({Type::CHANCE, 0.0, 0.0, std::move(ch)});
        return static_cast<int>(nodes.size()) - 1;
    }
    int add_decision(bool is_p1, std::vector<int> child_ids) {
        Node nd{is_p1 ? Type::P1 : Type::P2, 0.0, 0.0, {}};
        for (int c : child_ids) nd.children.push_back({1.0, c});
        nodes.push_back(std::move(nd));
        return static_cast<int>(nodes.size()) - 1;
    }

    std::pair<double, double> solve_spe(int root) const {
        auto dfs = [&](this auto &&self, int u) -> std::pair<double, double> {
            const auto &nd = nodes[u];
            if (nd.type == Type::TERMINAL) return {nd.u1, nd.u2};
            if (nd.type == Type::CHANCE) {
                double s1 = 0.0, s2 = 0.0;
                for (auto [pr, v] : nd.children) {
                    auto [a, b] = self(v);
                    s1 += pr * a;
                    s2 += pr * b;
                }
                return {s1, s2};
            }
            std::pair<double, double> best = self(nd.children[0].second);
            for (size_t i = 1; i < nd.children.size(); ++i) {
                auto cur = self(nd.children[i].second);
                if (nd.type == Type::P1) {
                    if (cur.first > best.first + 1e-12 ||
                        (std::abs(cur.first - best.first) <= 1e-12 && cur.second > best.second)) {
                        best = cur;
                    }
                } else if (cur.second > best.second + 1e-12 ||
                    (std::abs(cur.second - best.second) <= 1e-12 && cur.first > best.first)) {
                    best = cur;
                }
            }
            return best;
        };
        return dfs(root);
    }
};

// 6. Duopoly Models (Cournot, Bertrand, Stackelberg) - Ferguson Part III.3.
// Linear demand P(Q) = max(0, alpha - beta * Q) with marginal costs c1, c2.
struct DuopolyOutcome { double q1, q2, profit1, profit2; };

inline DuopolyOutcome solve_cournot(double alpha, double beta, double c1, double c2) {
    // q1 = (alpha - 2*c1 + c2)/(3*beta), q2 = (alpha - 2*c2 + c1)/(3*beta)
    double q1 = std::max(0.0, (alpha - 2.0 * c1 + c2) / (3.0 * beta));
    double q2 = std::max(0.0, (alpha - 2.0 * c2 + c1) / (3.0 * beta));
    double p = std::max(0.0, alpha - beta * (q1 + q2));
    return {q1, q2, (p - c1) * q1, (p - c2) * q2};
}

inline DuopolyOutcome solve_stackelberg(double alpha, double beta, double c1, double c2) {
    // Leader (Firm 1) maximizes profit anticipating Follower best-response q2(q1) = max(0, (alpha - c2 - beta*q1)/(2*beta))
    double q1 = std::max(0.0, (alpha - 2.0 * c1 + c2) / (2.0 * beta));
    double q2 = std::max(0.0, (alpha - c2 - beta * q1) / (2.0 * beta));
    double p = std::max(0.0, alpha - beta * (q1 + q2));
    return {q1, q2, (p - c1) * q1, (p - c2) * q2};
}

// Differentiated Bertrand competition: demand_i = a - b * p_i + d * p_j (b > d > 0).
inline std::pair<double, double> solve_bertrand_differentiated(
    double a, double b, double d, double c1, double c2) {
    double denom = 4.0 * b * b - d * d;
    double p1 = (2.0 * b * (a + b * c1) + d * (a + b * c2)) / denom;
    double p2 = (2.0 * b * (a + b * c2) + d * (a + b * c1)) / denom;
    return {p1, p2};
}

// Nash Bargaining Solution (NTU over convex hull of points or TU over Pareto sum max) - Ferguson III.4.
inline std::pair<double, double> nash_bargaining_ntu(
    const std::vector<std::pair<double, double>> &feasible_vertices,
    std::pair<double, double> threat) {
    // Grid / convex-combination maximization of (u1 - d1)*(u2 - d2) over boundary segments of Pareto hull.
    auto prod = [&](double x, double y) {
        if (x < threat.first || y < threat.second) return -1e30;
        return (x - threat.first) * (y - threat.second);
    };
    double best_val = -1e30;
    std::pair<double, double> best_pt = threat;
    int K = static_cast<int>(feasible_vertices.size());
    for (int i = 0; i < K; ++i) {
        for (int j = i; j < K; ++j) {
            auto [x1, y1] = feasible_vertices[i];
            auto [x2, y2] = feasible_vertices[j];
            for (int step = 0; step <= 2000; ++step) {
                double t = step / 2000.0;
                double x = t * x1 + (1.0 - t) * x2;
                double y = t * y1 + (1.0 - t) * y2;
                double val = prod(x, y);
                if (val > best_val) { best_val = val; best_pt = {x, y}; }
            }
        }
    }
    return best_pt;
}

// 7. Many-Person Coalitional TU Games: Characteristic Function, Core, Shapley Value, Nucleolus
// Ferguson Part IV.1-4.
struct CoalitionalGame {
    int n;
    std::vector<double> v; // v[mask], mask in [0, 2^n), v[0] = 0

    explicit CoalitionalGame(int n_) : n(n_), v(1 << n_, 0.0) {
        assert(n >= 1 && n <= 20);
    }

    // Shapley Value in O(n * 2^n):
    // phi_i = sum_{S subset N \ {i}} |S|!(n-1-|S|)!/n! * (v(S union {i}) - v(S))
    std::vector<double> shapley_value() const {
        std::vector<double> fact(n + 1, 1.0); for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
        std::vector<double> phi(n, 0.0);
        int full = (1 << n) - 1;
        for (int mask = 0; mask <= full; ++mask) {
            int sz = __builtin_popcount(static_cast<unsigned>(mask));
            double w = fact[sz] * fact[n - 1 - sz] / fact[n];
            for (int i = 0; i < n; ++i) if (!((mask >> i) & 1)) phi[i] += w * (v[mask | (1 << i)] - v[mask]);
        }
        return phi;
    }

    // Shapley-Shubik Power Index for Weighted Voting Games [quota; w_0, ..., w_{n-1}].
    static std::vector<double> shapley_shubik_index(const std::vector<long long> &weights, long long quota) {
        int n = static_cast<int>(weights.size());
        CoalitionalGame g(n);
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long s = 0;
            for (int i = 0; i < n; ++i) if ((mask >> i) & 1) s += weights[i];
            g.v[mask] = (s >= quota) ? 1.0 : 0.0;
        }
        return g.shapley_value();
    }

    bool is_in_core(const std::vector<double> &x, double eps = 1e-7) const {
        double tot = 0.0;
        for (double xi : x) tot += xi;
        int full = (1 << n) - 1;
        if (std::abs(tot - v[full]) > eps) return false;
        for (int mask = 1; mask < full; ++mask) {
            double sx = 0.0;
            for (int i = 0; i < n; ++i) if ((mask >> i) & 1) sx += x[i];
            if (sx + eps < v[mask]) return false;
        }
        return true;
    }

    // Core Point & Nucleolus Finder for Essential TU Games (n <= 10) via Simplex Dual Phase / Subgradient LP:
    // Minimizes maximum excess max_S (v(S) - x(S)) over imputations {x : sum x_i = v(N), x_i >= v({i})}
    // using the two-player zero-sum matrix interpretation of Mask/Excess or dual Simplex!
    std::pair<bool, std::vector<double>> least_core_or_nucleolus_init() const {
        // Minimize eps s.t. sum_{i in S} x_i + eps >= v(S) and sum_{i in N} x_i = v(N).
        // Substitute x_i = v({i}) + (v(N) - sum v({j})) * p_i (p in Simplex Delta_n):
        // Then excess v(S) - x(S) = (v(S) - sum_{i in S} v({i})) - R * sum_{i in S} p_i.
        // Minimizing max_{S != 0, N} (v(S) - x(S)) over p in Delta_n is LITERALLY A 2-PLAYER ZERO-SUM MATRIX GAME!
        int full = (1 << n) - 1;
        double base = 0.0;
        for (int i = 0; i < n; ++i) base += v[1 << i];
        double R = v[full] - base;
        if (R < -1e-9) return {false, {}};
        if (std::abs(R) <= 1e-11) {
            std::vector<double> x(n); for (int i = 0; i < n; ++i) x[i] = v[1 << i];
            return {is_in_core(x), x};
        }

        // Player II (minimizing row? Let rows = coalitions S (maximizing excess), cols = players i in Delta_n!):
        // Wait: Row chooses S to MAXIMIZE excess(S, i) = (v(S) - sum_{k in S} v({k})) - R * [i in S].
        // Col chooses p in Delta_n to MINIMIZE max_S p-weighted excess!
        // Note solve_matrix_game_full returns Row max, Col min => Col vector `q` IS our optimal p!!
        std::vector<std::vector<double>> M;
        for (int mask = 1; mask < full; ++mask) {
            double c = v[mask];
            for (int i = 0; i < n; ++i) if ((mask >> i) & 1) c -= v[1 << i];
            std::vector<double> row(n); for (int i = 0; i < n; ++i) row[i] = c - (((mask >> i) & 1) ? R : 0.0);
            M.push_back(std::move(row));
        }
        auto sol = solve_matrix_game_full(M);
        std::vector<double> x(n); for (int i = 0; i < n; ++i) x[i] = v[1 << i] + R * sol.q[i];
        return {sol.value <= 1e-7, x};
    }

    // Sequential Maschler Lexicographic Nucleolus via projected coordinate refinement over active tight bounds:
    // Minimizes the sorted excess vector (e(S_1), e(S_2), ...) lexicographically over the imputation simplex!
    std::vector<double> nucleolus(int outer_rounds = 60) const {
        auto [ok, x] = least_core_or_nucleolus_init();
        int full = (1 << n) - 1;
        // Start from least-core point (already optimal for max excess!), then iteratively flatten next ties
        // via small feasibility-preserving pairwise transfers (i -> j) minimizing lexicographical excess vector.
        auto sorted_excess = [&](const std::vector<double> &pt) {
            std::vector<double> ex; ex.reserve(full - 1);
            for (int mask = 1; mask < full; ++mask) {
                double sx = 0.0;
                for (int i = 0; i < n; ++i) if ((mask >> i) & 1) sx += pt[i];
                ex.push_back(v[mask] - sx);
            }
            std::sort(ex.rbegin(), ex.rend());
            return ex;
        };
        auto lex_better = [](const std::vector<double> &a, const std::vector<double> &b) {
            for (size_t i = 0; i < a.size(); ++i) if (std::abs(a[i] - b[i]) > 1e-9) return a[i] < b[i];
            return false;
        };
        auto best_ex = sorted_excess(x);
        double step = std::max(1.0, std::abs(v[full])) * 0.25;
        for (int r = 0; r < outer_rounds; ++r) {
            bool improved = false;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) if (i != j && x[j] - step + 1e-12 >= v[1 << j]) {
                    x[i] += step;
                    x[j] -= step;
                    auto nex = sorted_excess(x);
                    if (lex_better(nex, best_ex)) {
                        best_ex = std::move(nex);
                        improved = true;
                    } else {
                        x[i] -= step;
                        x[j] += step;
                    }
                }
            }
            if (!improved) step *= 0.5;
        }
        (void)ok;
        return x;
    }
};

} // namespace cp
