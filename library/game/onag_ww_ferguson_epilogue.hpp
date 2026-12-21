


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



#include <bit>
#include <cassert>
#include <limits>
#include <string>
#include <type_traits>

namespace cp {

// Dyadic Rational: x = integ + frac / 2^FracLen
// Adapted in hitonanode / AtCoder Library style with O(1) bit-based simplest surreal number {l | r}
template <class Int = long long, class Uint = unsigned long long>
struct DyadicRational {
    static_assert(std::is_signed_v<Int>, "Int must be signed");
    static_assert(std::is_unsigned_v<Uint>, "Uint must be unsigned");

    Int integ;
    Uint frac;

    static constexpr int FracLen = std::numeric_limits<Uint>::digits - 1;
    static constexpr Uint denom = Uint(1) << FracLen;

    constexpr DyadicRational(Int x = 0) noexcept : integ(x), frac(0) {}

    static constexpr DyadicRational from_parts(Int i, Uint f) noexcept {
        DyadicRational res(i);
        res.frac = f;
        return res;
    }

    static constexpr DyadicRational inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::max() / 4);
    }
    static constexpr DyadicRational neg_inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::min() / 4);
    }

    double to_double() const noexcept { return static_cast<double>(integ) + static_cast<double>(frac) / denom; }

    std::string to_string() const {
        if (frac == 0) return std::to_string(integ);
        int tz = 0;
        Uint f = frac;
        while ((f & 1) == 0) {
            f >>= 1;
            ++tz;
        }
        int p = FracLen - tz;
        // Exact numerator: integ * 2^p + f
        if (p < 62) {
            long long num = static_cast<long long>(integ) * (1LL << p) + static_cast<long long>(f);
            return std::to_string(num) + "/" + std::to_string(1LL << p);
        }
        return std::to_string(to_double());
    }

    constexpr bool operator==(const DyadicRational &r) const noexcept { return integ == r.integ && frac == r.frac; }
    constexpr bool operator!=(const DyadicRational &r) const noexcept { return !(*this == r); }
    constexpr bool operator<(const DyadicRational &r) const noexcept {
        return integ != r.integ ? integ < r.integ : frac < r.frac;
    }
    constexpr bool operator<=(const DyadicRational &r) const noexcept { return (*this < r) || (*this == r); }
    constexpr bool operator>(const DyadicRational &r) const noexcept { return r < *this; }
    constexpr bool operator>=(const DyadicRational &r) const noexcept { return r <= *this; }

    constexpr DyadicRational operator+(const DyadicRational &r) const noexcept {
        Int i = integ + r.integ;
        Uint f = frac + r.frac;
        if (f >= denom) {
            ++i;
            f -= denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-(const DyadicRational &r) const noexcept {
        Int i = integ - r.integ;
        Uint f = frac - r.frac;
        if (frac < r.frac) {
            --i;
            f += denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-() const noexcept { return DyadicRational(0) - *this; }
    constexpr DyadicRational &operator+=(const DyadicRational &r) noexcept { return *this = *this + r; }
    constexpr DyadicRational &operator-=(const DyadicRational &r) noexcept { return *this = *this - r; }

    DyadicRational right_child() const noexcept {
        if (frac == 0) {
            if (integ >= 0) return DyadicRational(integ + 1);
            return from_parts(integ, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(1) << (d - 1)));
    }

    DyadicRational left_child() const noexcept {
        if (frac == 0) {
            if (integ <= 0) return DyadicRational(integ - 1);
            return from_parts(integ - 1, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(3) << (d - 1)));
    }

    // Conway's Simplicity Rule: simplest surreal number strictly between l and r (l < r)
    static DyadicRational simplest(DyadicRational l, DyadicRational r,
                                   bool include_l = false, bool include_r = false) {
        if (include_l && l != neg_inf()) l = l - from_parts(0, 2);
        if (include_r && r != inf()) r = r + from_parts(0, 2);
        assert(l < r);
        if (r.integ < 0) return -simplest(-r, -l);

        Int lo = l.integ + 1;
        Int hi = (r.frac == 0 ? r.integ - 1 : r.integ);
        if (lo <= 0 && 0 <= hi) return DyadicRational(0);
        if (lo <= hi && 0 <= lo) return DyadicRational(lo);
        if (lo <= hi && hi <= 0) return DyadicRational(hi);

        // Both l and r lie in [l.integ, l.integ + 1]
        Uint fl = l.frac + 1;
        Uint fr = (r.frac == 0 ? denom - 1 : r.frac - 1);
        if (fl == fr) return from_parts(l.integ, fl);
        int k = (std::numeric_limits<Uint>::digits - 1) - std::countl_zero(static_cast<Uint>(fl ^ fr));
        fr &= ~((Uint(1) << k) - 1);
        return from_parts(l.integ, fr);
    }
};

} // namespace cp

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace cp {

namespace detail_pt {
template <class Vec>
inline void sort_unique(Vec &v) {
    std::ranges::sort(v);
    v.erase(std::ranges::unique(v).begin(), v.end());
}
} // namespace detail_pt

// Exact rational arithmetic for thermographs, cooling, heating, and atomic weights.
struct Rational {
    long long num;
    long long den;

    constexpr Rational(long long n = 0, long long d = 1) noexcept : num(n), den(d) {
        normalize();
    }

    constexpr void normalize() noexcept {
        if (den < 0) {
            num = -num;
            den = -den;
        }
        if (num == 0) {
            den = 1;
            return;
        }
        long long g = std::gcd(num < 0 ? -num : num, den);
        num /= g;
        den /= g;
    }

    constexpr Rational operator-() const noexcept { return Rational(-num, den); }
    constexpr Rational operator+(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.den + static_cast<__int128>(o.num) * den;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    constexpr Rational operator-(const Rational &o) const noexcept { return *this + (-o); }
    constexpr Rational operator*(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.num;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    constexpr Rational operator/(const Rational &o) const noexcept {
        assert(o.num != 0);
        __int128 n = static_cast<__int128>(num) * o.den;
        __int128 d = static_cast<__int128>(den) * o.num;
        if (d < 0) { n = -n; d = -d; }
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }

    constexpr bool operator==(const Rational &o) const noexcept { return num == o.num && den == o.den; }
    constexpr bool operator!=(const Rational &o) const noexcept { return !(*this == o); }
    constexpr bool operator<(const Rational &o) const noexcept {
        return static_cast<__int128>(num) * o.den < static_cast<__int128>(o.num) * den;
    }
    constexpr bool operator<=(const Rational &o) const noexcept { return !(o < *this); }
    constexpr bool operator>(const Rational &o) const noexcept { return o < *this; }
    constexpr bool operator>=(const Rational &o) const noexcept { return !(*this < o); }

    double to_double() const noexcept { return static_cast<double>(num) / static_cast<double>(den); }
    std::string to_string() const {
        if (den == 1) return std::to_string(num);
        return std::to_string(num) + "/" + std::to_string(den);
    }
};

// Piecewise-linear trajectory f(t) on t in [0, +inf):
// f(t) = seg[i].val + seg[i].slope * (t - seg[i].t) for t in [seg[i].t, seg[i+1].t).
struct PLBoundary {
    struct Piece {
        Rational t, val, slope;
    };
    std::vector<Piece> seg;

    static PLBoundary constant(Rational c) {
        return {{{Rational(0), c, Rational(0)}}};
    }

    Rational eval(Rational t) const {
        assert(!seg.empty() && t >= seg[0].t);
        int idx = 0;
        for (int i = 1; i < static_cast<int>(seg.size()); ++i) {
            if (seg[i].t <= t) idx = i;
            else break;
        }
        return seg[idx].val + seg[idx].slope * (t - seg[idx].t);
    }

    PLBoundary add_linear(Rational dslope) const {
        PLBoundary res;
        res.seg.reserve(seg.size());
        for (const auto &p : seg) res.seg.push_back({p.t, p.val + dslope * p.t, p.slope + dslope});
        return res;
    }

    static PLBoundary pointwise_minmax(const PLBoundary &A, const PLBoundary &B, bool take_max) {
        std::vector<Rational> ts; for (const auto &p : A.seg) ts.push_back(p.t);
        for (const auto &p : B.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

        auto slope_at = [](const PLBoundary &F, Rational t) {
            int idx = 0;
            for (int i = 1; i < static_cast<int>(F.seg.size()); ++i) {
                if (F.seg[i].t <= t) idx = i;
                else break;
            }
            return F.seg[idx].slope;
        };

        // Collect all intersection t's on each interval [ts[k], ts[k+1]] (and tail)
        std::vector<Rational> events = ts;
        for (int k = 0; k < static_cast<int>(ts.size()); ++k) {
            Rational t0 = ts[k];
            Rational va = A.eval(t0), sa = slope_at(A, t0);
            Rational vb = B.eval(t0), sb = slope_at(B, t0);
            if (sa != sb) {
                // va + sa*(t - t0) = vb + sb*(t - t0) => (vb - va)/(sa - sb) = dt
                Rational dt = (vb - va) / (sa - sb);
                if (dt > Rational(0)) {
                    Rational tx = t0 + dt;
                    if (k + 1 == static_cast<int>(ts.size()) || tx < ts[k + 1]) events.push_back(tx);
                }
            }
        }
        detail_pt::sort_unique(events);

        PLBoundary out;
        for (int k = 0; k < static_cast<int>(events.size()); ++k) {
            Rational t0 = events[k];
            Rational va = A.eval(t0), sa = slope_at(A, t0);
            Rational vb = B.eval(t0), sb = slope_at(B, t0);
            bool pick_a = (va != vb) ? (take_max ? (va > vb) : (va < vb))
                                     : (take_max ? (sa > sb) : (sa < sb));
            Rational val = pick_a ? va : vb;
            Rational slp = pick_a ? sa : sb;
            if (!out.seg.empty()) {
                const auto &prev = out.seg.back();
                if (prev.slope == slp && prev.val + prev.slope * (t0 - prev.t) == val) continue;
            }
            out.seg.push_back({t0, val, slp});
        }
        return out;
    }

    static PLBoundary max_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, true);
    }
    static PLBoundary min_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, false);
    }
};

struct Thermograph {
    PLBoundary left_wall;
    PLBoundary right_wall;
    Rational mean;
    Rational temperature; // -1 denotes a pure number (cold at all temperatures)
};

// Arena-backed full Combinatorial Game Theory solver for short Partizan games.
// Supports arbitrary {L | R}, partial order comparison, canonical form reduction
// (dominated options & reversible moves), addition, Thermography, Cooling, Heating,
// Thermostrat optimal component choice, and All-Small Norton Atomic Weights.
class PartizanArena {
public:
    struct Node {
        std::vector<int> L, R;
        bool operator<(const Node &o) const {
            return (L != o.L) ? (L < o.L) : (R < o.R);
        }
    };

    enum class Outcome { P, N, L, R };

    std::vector<Node> nodes;
    std::map<Node, int> intern;
    std::map<std::pair<int, int>, bool> leq_cache;
    std::map<std::pair<int, int>, int> add_cache;
    std::map<int, int> neg_cache;
    std::map<int, int> canon_cache;
    std::vector<int> nim_ids;

    int ZERO = -1, STAR = -1, UP = -1, DOWN = -1;

    PartizanArena() {
        ZERO = raw_make({}, {});
        canon_cache[ZERO] = ZERO;
        nim_ids.push_back(ZERO);
        STAR = raw_make({ZERO}, {ZERO});
        nim_ids.push_back(STAR);
        UP = make_canonical({ZERO}, {STAR});
        DOWN = make_canonical({STAR}, {ZERO});
    }

    int raw_make(std::vector<int> L, std::vector<int> R) {
        detail_pt::sort_unique(L);
        detail_pt::sort_unique(R);
        Node key{std::move(L), std::move(R)};
        if (auto it = intern.find(key); it != intern.end()) return it->second;
        int id = static_cast<int>(nodes.size());
        intern[key] = id;
        nodes.push_back(std::move(key));
        return id;
    }

    int integer(long long n) {
        if (n == 0) return ZERO;
        int cur = ZERO;
        if (n > 0) {
            for (long long i = 0; i < n; ++i) {
                cur = raw_make({cur}, {});
                canon_cache[cur] = cur;
            }
            return cur;
        }
        for (long long i = 0; i < -n; ++i) {
            cur = raw_make({}, {cur});
            canon_cache[cur] = cur;
        }
        return cur;
    }

    static Rational to_rational(const DyadicRational<long long> &d) {
        if (d.frac == 0) return Rational(d.integ, 1);
        int tz = std::countr_zero(d.frac);
        int p = DyadicRational<long long>::FracLen - tz;
        assert(p < 62);
        unsigned long long f = d.frac >> tz;
        long long num = d.integ * (1LL << p) + static_cast<long long>(f);
        return Rational(num, 1LL << p);
    }

    int from_dyadic(const DyadicRational<long long> &d) {
        return from_rational_dyadic(to_rational(d));
    }

    // Constructs dyadic rational num / 2^k cleanly.
    int dyadic(long long num, int k = 0) {
        while (k > 0 && (num % 2 == 0)) {
            num /= 2;
            --k;
        }
        if (k <= 0) return integer(num);
        int l = dyadic((num - 1) / 2, k - 1);
        int r = dyadic((num + 1) / 2, k - 1);
        return make_canonical({l}, {r});
    }

    int from_rational_dyadic(Rational r) {
        long long d = r.den;
        int k = 0;
        while ((d & 1LL) == 0) {
            d >>= 1;
            ++k;
        }
        assert(d == 1);
        return dyadic(r.num, k);
    }

    int nimber(int m) {
        while (static_cast<int>(nim_ids.size()) <= m) {
            std::vector<int> opts(nim_ids.begin(), nim_ids.end());
            nim_ids.push_back(make_canonical(opts, opts));
        }
        return nim_ids[m];
    }

    // Conway's partial order G <= H: (no G^L >= H) and (no H^R <= G)
    bool leq(int g, int h) {
        if (g == h) return true;
        auto key = std::make_pair(g, h);
        if (auto it = leq_cache.find(key); it != leq_cache.end()) return it->second;
        for (int gl : nodes[g].L) if (leq(h, gl)) return leq_cache[key] = false;
        for (int hr : nodes[h].R) if (leq(hr, g)) return leq_cache[key] = false;
        return leq_cache[key] = true;
    }

    bool geq(int g, int h) { return leq(h, g); }
    bool equiv(int g, int h) { return leq(g, h) && leq(h, g); }
    bool lt(int g, int h) { return leq(g, h) && !leq(h, g); }
    bool gt(int g, int h) { return leq(h, g) && !leq(g, h); }
    bool fuzzy(int g, int h) { return !leq(g, h) && !leq(h, g); }

    Outcome outcome(int g) {
        bool ge0 = geq(g, ZERO);
        bool le0 = leq(g, ZERO);
        if (ge0 && le0) return Outcome::P;
        if (ge0) return Outcome::L;
        if (le0) return Outcome::R;
        return Outcome::N;
    }

    int neg(int g) {
        if (g == ZERO) return ZERO;
        if (auto it = neg_cache.find(g); it != neg_cache.end()) return it->second;
        std::vector<int> L, R; for (int gr : nodes[g].R) L.push_back(neg(gr));
        for (int gl : nodes[g].L) R.push_back(neg(gl));
        return neg_cache[g] = raw_make(std::move(L), std::move(R));
    }

    int add_raw(int g, int h) {
        if (g == ZERO) return h;
        if (h == ZERO) return g;
        if (g > h) std::swap(g, h);
        auto key = std::make_pair(g, h);
        if (auto it = add_cache.find(key); it != add_cache.end()) return it->second;
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(add(gl, h));
        for (int hl : nodes[h].L) L.push_back(add(g, hl));
        for (int gr : nodes[g].R) R.push_back(add(gr, h));
        for (int hr : nodes[h].R) R.push_back(add(g, hr));
        return add_cache[key] = raw_make(std::move(L), std::move(R));
    }

    int add(int g, int h) { return canonicalize(add_raw(g, h)); }
    int sub(int g, int h) { return add(g, neg(h)); }

    std::vector<int> prune_dominated(const std::vector<int> &opts, bool keep_max) {
        std::vector<int> res;
        for (int a : opts) {
            bool dominated = false;
            for (int b : opts) if (a != b) {
                bool cmp = keep_max ? leq(a, b) : leq(b, a);
                if (cmp) {
                    if (!equiv(a, b) || b < a) {
                        dominated = true;
                        break;
                    }
                }
            }
            if (!dominated) res.push_back(a);
        }
        detail_pt::sort_unique(res);
        return res;
    }

    // Reduces {L | R} to Conway canonical form (eliminating dominated & reversible options).
    int make_canonical(std::vector<int> L, std::vector<int> R) {
        for (int &x : L) x = canonicalize(x);
        for (int &x : R) x = canonicalize(x);
        while (true) {
            L = prune_dominated(L, true);
            R = prune_dominated(R, false);
            int cur = raw_make(L, R);
            bool changed = false;

            std::vector<int> next_L;
            for (int gl : L) {
                int rev = -1;
                for (int glr : nodes[gl].R) if (leq(glr, cur)) {
                    rev = glr;
                    break;
                }
                if (rev != -1) {
                    changed = true;
                    for (int x : nodes[rev].L) next_L.push_back(canonicalize(x));
                } else {
                    next_L.push_back(gl);
                }
            }

            std::vector<int> next_R;
            for (int gr : R) {
                int rev = -1;
                for (int grl : nodes[gr].L) if (leq(cur, grl)) {
                    rev = grl;
                    break;
                }
                if (rev != -1) {
                    changed = true;
                    for (int x : nodes[rev].R) next_R.push_back(canonicalize(x));
                } else {
                    next_R.push_back(gr);
                }
            }
            if (!changed) {
                canon_cache[cur] = cur;
                return cur;
            }
            L = std::move(next_L);
            R = std::move(next_R);
        }
    }

    int canonicalize(int g) {
        if (auto it = canon_cache.find(g); it != canon_cache.end()) return it->second;
        int c = make_canonical(nodes[g].L, nodes[g].R);
        return canon_cache[g] = c;
    }

    // Detects if canonical game g is a pure number and extracts its rational value.
    std::pair<bool, Rational> as_number(int g) {
        g = canonicalize(g);
        if (g == ZERO) return {true, Rational(0)};
        const auto &nd = nodes[g];
        if (nd.L.size() > 1 || nd.R.size() > 1) return {false, Rational(0)};
        Rational lval, rval;
        if (!nd.L.empty()) {
            auto [ok, v] = as_number(nd.L[0]);
            if (!ok) return {false, Rational(0)};
            lval = v;
        }
        if (!nd.R.empty()) {
            auto [ok, v] = as_number(nd.R[0]);
            if (!ok) return {false, Rational(0)};
            rval = v;
        }
        if (nd.R.empty()) {
            long long k = (lval.num >= 0) ? (lval.num / lval.den + 1) : 0;
            return {true, Rational(k)};
        }
        if (nd.L.empty()) {
            long long k = (rval.num <= 0) ? ((rval.num - rval.den + 1) / rval.den - 1) : 0;
            return {true, Rational(k)};
        }
        if (lval >= rval) return {false, Rational(0)};
        // Conway Simplicity Rule: if an integer lies strictly in (lval, rval), pick closest to 0;
        // otherwise pick unique q / 2^p with smallest p >= 1 strictly inside (lval, rval).
        if (lval < Rational(0) && Rational(0) < rval) return {true, Rational(0)};
        auto floor_div = [](long long a, long long b) {
            return a >= 0 ? a / b : -((-a + b - 1) / b);
        };
        auto ceil_div = [](long long a, long long b) {
            return a >= 0 ? (a + b - 1) / b : -((-a) / b);
        };
        for (int p = 0; p < 60; ++p) {
            long long pw = 1LL << p;
            Rational sl = lval * Rational(pw), sr = rval * Rational(pw);
            long long lo = floor_div(sl.num, sl.den) + 1;
            long long hi = ceil_div(sr.num, sr.den) - 1;
            if (lo <= hi) {
                long long best_q = (lo <= 0 && 0 <= hi) ? 0 : (lo > 0 ? lo : hi);
                return {true, Rational(best_q, pw)};
            }
        }
        return {true, (lval + rval) / Rational(2)};
    }

    std::pair<bool, long long> as_integer(int g) {
        auto [is_num, r] = as_number(g);
        return {is_num && r.den == 1, r.num};
    }

    // Computes exact Thermograph (Left wall, Right wall, Mean value, Temperature).
    Thermograph thermograph(int g) {
        g = canonicalize(g);
        if (auto [is_num, val] = as_number(g); is_num) {
            PLBoundary wall = PLBoundary::constant(val);
            return {wall, wall, val, Rational(-1)};
        }
        const auto &nd = nodes[g];
        assert(!nd.L.empty() && !nd.R.empty());

        PLBoundary L_raw, R_raw;
        for (int i = 0; i < static_cast<int>(nd.L.size()); ++i) {
            Thermograph sub = thermograph(nd.L[i]);
            PLBoundary cand = sub.right_wall.add_linear(Rational(-1));
            L_raw = (i == 0) ? cand : PLBoundary::max_envelope(L_raw, cand);
        }
        for (int i = 0; i < static_cast<int>(nd.R.size()); ++i) {
            Thermograph sub = thermograph(nd.R[i]);
            PLBoundary cand = sub.left_wall.add_linear(Rational(1));
            R_raw = (i == 0) ? cand : PLBoundary::min_envelope(R_raw, cand);
        }

        // Find smallest t >= 0 where L_raw(t) <= R_raw(t)
        std::vector<Rational> ts; for (const auto &p : L_raw.seg) ts.push_back(p.t);
        for (const auto &p : R_raw.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

        auto slope_at = [](const PLBoundary &F, Rational t) {
            int idx = 0;
            for (int i = 1; i < static_cast<int>(F.seg.size()); ++i) {
                if (F.seg[i].t <= t) idx = i;
                else break;
            }
            return F.seg[idx].slope;
        };

        Rational t_freeze(0), mean_val(0);
        bool found = false;
        if (L_raw.eval(Rational(0)) <= R_raw.eval(Rational(0))) {
            t_freeze = Rational(0);
            mean_val = (L_raw.eval(Rational(0)) + R_raw.eval(Rational(0))) / Rational(2);
            found = true;
        } else {
            for (int k = 0; k < static_cast<int>(ts.size()); ++k) {
                Rational t0 = ts[k];
                Rational l0 = L_raw.eval(t0), sl = slope_at(L_raw, t0);
                Rational r0 = R_raw.eval(t0), sr = slope_at(R_raw, t0);
                if (l0 <= r0) {
                    t_freeze = t0;
                    mean_val = l0;
                    found = true;
                    break;
                }
                if (sl < sr) {
                    Rational dt = (l0 - r0) / (sr - sl);
                    Rational tx = t0 + dt;
                    if (k + 1 == static_cast<int>(ts.size()) || tx <= ts[k + 1]) {
                        t_freeze = tx;
                        mean_val = l0 + sl * dt;
                        found = true;
                        break;
                    }
                }
            }
        }
        assert(found);

        auto cap_at_freeze = [&](const PLBoundary &F) {
            PLBoundary out;
            for (const auto &p : F.seg) if (p.t < t_freeze) out.seg.push_back(p);
            out.seg.push_back({t_freeze, mean_val, Rational(0)});
            return out;
        };

        return {cap_at_freeze(L_raw), cap_at_freeze(R_raw), mean_val, t_freeze};
    }

    // Conway Cooling: G_t = {G^L_t - t | G^R_t + t} for t <= t(G), or mast(G) for t > t(G).
    // Requires dyadic temperature t.
    int cool(int g, Rational t) {
        g = canonicalize(g);
        if (as_number(g).first) return g;
        auto tg = thermograph(g);
        if (t > tg.temperature) return from_rational_dyadic(tg.mean);
        int t_game = from_rational_dyadic(t);
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(sub(cool(gl, t), t_game));
        for (int gr : nodes[g].R) R.push_back(add(cool(gr, t), t_game));
        return make_canonical(std::move(L), std::move(R));
    }

    // Norton Heating (inverse of Cooling): \int^t G = { \int^t G^L + t | \int^t G^R - t } unless number.
    int heat(int g, Rational t) {
        g = canonicalize(g);
        if (as_number(g).first) return g;
        int t_game = from_rational_dyadic(t);
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(add(heat(gl, t), t_game));
        for (int gr : nodes[g].R) R.push_back(sub(heat(gr, t), t_game));
        return make_canonical(std::move(L), std::move(R));
    }

    // Thermostrat move selector on a sum G_0 + G_1 + ... + G_{k-1} for Left (for_left = true) or Right.
    // Returns {component_idx, next_component_game_id} (or {-1, -1} if all components are numbers).
    std::pair<int, int> thermostrat_move(const std::vector<int> &comps, bool for_left) {
        int m = static_cast<int>(comps.size());
        std::vector<Thermograph> ths; ths.reserve(m);
        std::vector<Rational> cand_ts{Rational(0)};
        Rational max_t(-1);
        for (int g : comps) {
            auto tg = thermograph(g);
            ths.push_back(tg);
            if (tg.temperature > max_t) max_t = tg.temperature;
            for (const auto &p : tg.left_wall.seg) cand_ts.push_back(p.t);
            for (const auto &p : tg.right_wall.seg) cand_ts.push_back(p.t);
        }
        if (max_t < Rational(0)) return {-1, -1}; // All pure numbers: no active move

        detail_pt::sort_unique(cand_ts);

        Rational best_bound = for_left ? Rational(-1000000000) : Rational(1000000000);
        Rational ambient_t(0);
        for (Rational t : cand_ts) {
            Rational sum_other(0), max_w(0);
            for (const auto &tg : ths) {
                Rational lv = tg.left_wall.eval(t), rv = tg.right_wall.eval(t);
                sum_other = sum_other + (for_left ? rv : lv);
                if (lv - rv > max_w) max_w = lv - rv;
            }
            Rational score = for_left ? (sum_other + max_w) : (sum_other - max_w);
            if (for_left ? (score > best_bound) : (score < best_bound)) {
                best_bound = score;
                ambient_t = t;
            }
        }

        int best_comp = -1;
        Rational best_w(-1);
        for (int i = 0; i < m; ++i) if (!(ths[i].temperature < Rational(0))) {
            Rational w = ths[i].left_wall.eval(ambient_t) - ths[i].right_wall.eval(ambient_t);
            if (w > best_w) {
                best_w = w;
                best_comp = i;
            }
        }
        if (best_comp == -1) return {-1, -1};

        int cg = canonicalize(comps[best_comp]);
        const auto &opts = for_left ? nodes[cg].L : nodes[cg].R;
        if (opts.empty()) return {-1, -1};
        int chosen = opts[0];
        Rational best_opt = for_left ? thermograph(chosen).right_wall.eval(ambient_t)
                                     : thermograph(chosen).left_wall.eval(ambient_t);
        for (int nxt : opts) {
            Rational v = for_left ? thermograph(nxt).right_wall.eval(ambient_t)
                                  : thermograph(nxt).left_wall.eval(ambient_t);
            if (for_left ? (v > best_opt) : (v < best_opt)) {
                best_opt = v;
                chosen = nxt;
            }
        }
        return {best_comp, chosen};
    }

    // Conway's Atomic Weight Calculus (Winning Ways Vol. 1 Ch. 8) for All-Small games.
    int atomic_weight(int g) {
        g = canonicalize(g);
        if (g == ZERO) return ZERO;

        // Collect all subpositions to select a safe remote star *M not present in g.
        std::set<int> vis;
        auto collect = [&](this auto &&self, int u) -> void {
            if (!vis.insert(u).second) return;
            for (int v : nodes[u].L) self(v);
            for (int v : nodes[u].R) self(v);
        };
        collect(g);

        int remote_m = 1;
        while (vis.count(nimber(remote_m))) ++remote_m;
        int far_star = nimber(remote_m);

        int two = integer(2);
        std::vector<int> a_minus_2, d_plus_2;
        for (int gl : nodes[g].L) a_minus_2.push_back(sub(atomic_weight(gl), two));
        for (int gr : nodes[g].R) d_plus_2.push_back(add(atomic_weight(gr), two));
        int g0 = make_canonical(a_minus_2, d_plus_2);

        auto [is_int, int_v] = as_integer(g0);
        if (!is_int) return g0;

        if (gt(g, far_star)) {
            // Largest integer strictly not >= all D + 2 (i.e. exists d in D+2 with not (n >= d))
            long long hi = int_v + 64, lo = int_v - 64;
            for (long long n = hi; n >= lo; --n) {
                int ng = integer(n);
                bool ge_all = true;
                for (int d : d_plus_2) if (!geq(ng, d)) { ge_all = false; break; }
                if (!ge_all) return ng;
            }
        } else if (lt(g, far_star)) {
            // Least integer strictly not <= all A - 2
            long long lo = int_v - 64, hi = int_v + 64;
            for (long long n = lo; n <= hi; ++n) {
                int ng = integer(n);
                bool le_all = true;
                for (int a : a_minus_2) if (!leq(ng, a)) { le_all = false; break; }
                if (!le_all) return ng;
            }
        }
        return g0;
    }

    // Convenience canonical builder for small board games (Domineering, Toads-and-Frogs, Snort, Col).
    int domineering(int h, int w) {
        std::map<uint64_t, int> memo;
        auto solve = [&](this auto &&self, uint64_t mask) -> int {
            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int r = 0; r < h; ++r) {
                for (int c = 0; c < w; ++c) {
                    int b0 = r * w + c;
                    if ((mask >> b0) & 1ULL) continue;
                    // Left places vertical domino: (r, c) & (r+1, c)
                    if (r + 1 < h) {
                        int b1 = (r + 1) * w + c;
                        if (!((mask >> b1) & 1ULL)) {
                            L.push_back(self(mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                    // Right places horizontal domino: (r, c) & (r, c+1)
                    if (c + 1 < w) {
                        int b1 = r * w + (c + 1);
                        if (!((mask >> b1) & 1ULL)) {
                            R.push_back(self(mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                }
            }
            return memo[mask] = make_canonical(std::move(L), std::move(R));
        };
        return solve(0ULL);
    }

    int toads_and_frogs(const std::string &init) {
        std::map<std::string, int> memo;
        int n = static_cast<int>(init.size());
        auto solve = [&](this auto &&self, const std::string &s) -> int {
            if (auto it = memo.find(s); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int i = 0; i < n; ++i) if (s[i] == 'T') {
                if (i + 1 < n && s[i + 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 1]);
                    L.push_back(self(t));
                } else if (i + 2 < n && s[i + 1] == 'F' && s[i + 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 2]);
                    L.push_back(self(t));
                }
            } else if (s[i] == 'F') {
                if (i - 1 >= 0 && s[i - 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 1]);
                    R.push_back(self(t));
                } else if (i - 2 >= 0 && s[i - 1] == 'T' && s[i - 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 2]);
                    R.push_back(self(t));
                }
            }
            return memo[s] = make_canonical(std::move(L), std::move(R));
        };
        return solve(init);
    }
};

} // namespace cp


#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. ONAG Ch. 14: Compound Impartial Sums — Remoteness & Suspense
// -----------------------------------------------------------------------------

/// Computes Steinhaus Remoteness (Conjunctive early-stop sum) and Suspense
/// (Continued Conjunctive / Every-SG sum) under both Normal & Misere rules on finite DAGs.
struct CompoundGameEngine {
    int n = 0;
    std::vector<std::vector<int>> adj;
    std::vector<int> rem_norm, rem_mis, susp_norm, susp_mis;

    explicit CompoundGameEngine(int n_) : n(n_), adj(n_) { assert(n >= 1); }

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n && u != v);
        adj[u].push_back(v);
    }

    void build() {
        std::vector<int> indeg(n, 0), order;
        for (int u = 0; u < n; ++u) for (int v : adj[u]) ++indeg[v];
        std::queue<int> q;
        for (int u = 0; u < n; ++u) if (indeg[u] == 0) q.push(u);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
        }
        assert(static_cast<int>(order.size()) == n);

        auto eval_dp = [&](bool misere, bool continued) {
            std::vector<int> dp(n, 0);
            int good_child_par = misere ? 1 : 0; // Normal wants child even (so +1=odd wins); Misere wants child odd (so +1=even wins)
            for (int i = n - 1; i >= 0; --i) {
                int u = order[i];
                if (adj[u].empty()) {
                    dp[u] = 0;
                    continue;
                }
                int best_good = continued ? -1 : 1000000000;
                int best_bad = continued ? 1000000000 : -1;
                bool has_good = false;
                for (int v : adj[u]) if ((dp[v] & 1) == good_child_par) {
                    has_good = true;
                    best_good = continued ? std::max(best_good, dp[v]) : std::min(best_good, dp[v]);
                } else {
                    best_bad = continued ? std::min(best_bad, dp[v]) : std::max(best_bad, dp[v]);
                }
                dp[u] = 1 + (has_good ? best_good : best_bad);
            }
            return dp;
        };

        rem_norm = eval_dp(false, false);
        rem_mis = eval_dp(true, false);
        susp_norm = eval_dp(false, true);
        susp_mis = eval_dp(true, true);
    }

    /// Conjunctive Normal (move in ALL active components; ends when ANY hits terminal, last wins):
    bool conjunctive_normal_wins(const std::vector<int> &comps) const {
        if (comps.empty()) return false;
        int mn = rem_norm[comps[0]];
        for (int u : comps) mn = std::min(mn, rem_norm[u]);
        return (mn & 1) == 1;
    }

    /// Conjunctive Misere (move in ALL active components; first player hitting a terminal LOSES):
    bool conjunctive_misere_wins(const std::vector<int> &comps) const {
        if (comps.empty()) return true;
        int mn = rem_mis[comps[0]];
        for (int u : comps) mn = std::min(mn, rem_mis[u]);
        return (mn & 1) == 0;
    }

    /// Continued Conjunctive Normal (Every-SG: move in ALL active components until all finish):
    bool continued_normal_wins(const std::vector<int> &comps) const {
        int mx = 0;
        for (int u : comps) mx = std::max(mx, susp_norm[u]);
        return (mx & 1) == 1;
    }

    /// Continued Conjunctive Misere (move in ALL active components until all finish; last mover loses):
    bool continued_misere_wins(const std::vector<int> &comps) const {
        int mx = 0;
        for (int u : comps) mx = std::max(mx, susp_mis[u]);
        return (mx & 1) == 0;
    }

    /// Selective Normal (move in >= 1 active component; First wins iff ANY component is N):
    bool selective_normal_wins(const std::vector<int> &comps) const {
        for (int u : comps) if ((rem_norm[u] & 1) == 1) return true;
        return false;
    }
};

// -----------------------------------------------------------------------------
// 2. ONAG Ch. 15: Tiny (+_x) & Miny (-_x) Construction & Hierarchy Comparator
// -----------------------------------------------------------------------------

/// Constructs Tiny +_x = {0 | {0 | -x}} or Miny -_x = {{x | 0} | 0} inside PartizanArena.
inline int make_tiny(PartizanArena &arena, int x_id) {
    int neg_x = arena.neg(x_id);
    int r_child = arena.make_canonical({arena.ZERO}, {neg_x});
    return arena.make_canonical({arena.ZERO}, {r_child});
}

inline int make_miny(PartizanArena &arena, int x_id) {
    return arena.neg(make_tiny(arena, x_id));
}

/// Exact outcome for an arbitrary sum of signed Tiny/Miny terms `+(coeff * +_x)`:
/// By ONAG Ch. 15, for positive rationals 0 < x < y, +_x dominates every finite integer
/// multiple k * +_y! Therefore outcome depends ONLY on the sign of the smallest subscript `x`.
/// Input pairs: `{Rational x (must be > 0), long long signed_coeff (+ for Tiny, - for Miny)}`.
/// Returns +1 (Left wins), -1 (Right wins), or 0 (Second wins).
inline int tiny_miny_sum_outcome(std::vector<std::pair<Rational, long long>> terms) {
    std::ranges::sort(terms, {}, &std::pair<Rational, long long>::first);
    for (size_t i = 0; i < terms.size();) {
        assert(Rational(0) < terms[i].first);
        long long sum_c = 0;
        size_t j = i;
        while (j < terms.size() && terms[j].first == terms[i].first) {
            sum_c += terms[j].second;
            ++j;
        }
        if (sum_c != 0) return (sum_c > 0) ? +1 : -1;
        i = j;
    }
    return 0;
}

// -----------------------------------------------------------------------------
// 3. Winning Ways Vol. 3 Ch. 14: Mock Turtles & Acrostic Twins
// -----------------------------------------------------------------------------

/// Mock Turtles (flip up to 3 coins, rightmost H -> T) at 0-based position n:
/// SG(n) equals the (n+1)-th Odious integer (binary popcount is odd), i.e., 2n or 2n+1.
inline unsigned long long mock_turtles_sg(unsigned long long n) {
    unsigned long long twice = 2ULL * n;
    return (__builtin_popcountll(twice) & 1) ? twice : (twice + 1ULL);
}

inline bool mock_turtles_first_wins(const std::vector<unsigned long long> &heads_0idx) {
    unsigned long long xr = 0;
    for (auto pos : heads_0idx) xr ^= mock_turtles_sg(pos);
    return xr != 0;
}

/// Acrostic Twins (WW Vol. 3 Ch. 14): flip 2 coins in the SAME row (0 <= c' < c)
/// or SAME col (0 <= r' < r). Equivalent to 2D Turning Corners without rectangular
/// mixing -> SG(r, c) = r XOR c!
inline unsigned long long acrostic_twins_sg(unsigned long long r, unsigned long long c) {
    return r ^ c;
}

// -----------------------------------------------------------------------------
// 4. Winning Ways Vol. 3 Ch. 19–22: Fox & Geese, Magic 15, Lewthwaite's Game
// -----------------------------------------------------------------------------

/// Retrograde solver for Fox and Geese on even checkerboard N x N (default N=6: 3 Geese vs 1 Fox;
/// also works for N=4: 2 Geese vs 1 Fox). Geese occupy top row and move diagonally forward only;
/// Fox moves diagonally in all 4 directions and wins if all Geese have no forward move left
/// (or reaches top edge / loop survival). Evaluates optimal initial Fox start & turn.
struct FoxAndGeeseSolver {
    int N = 6;
    int num_geese = 3;
    std::vector<std::pair<int, int>> sq; // dark squares (r + c) odd
    std::vector<std::vector<int>> id_at;
    std::vector<std::vector<int>> goose_adj, fox_adj;

    explicit FoxAndGeeseSolver(int board_n = 6) : N(board_n), num_geese(board_n / 2) {
        assert(board_n == 4 || board_n == 6);
        id_at.assign(N, std::vector<int>(N, -1));
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) if ((r + c) % 2 == 1) {
                id_at[r][c] = static_cast<int>(sq.size());
                sq.push_back({r, c});
            }
        }
        int M = static_cast<int>(sq.size());
        goose_adj.resize(M);
        fox_adj.resize(M);
        for (int u = 0; u < M; ++u) {
            auto [r, c] = sq[u];
            for (int dr : {-1, 1}) {
                for (int dc : {-1, 1}) {
                    int nr = r + dr, nc = c + dc;
                    if (0 <= nr && nr < N && 0 <= nc && nc < N && id_at[nr][nc] != -1) {
                        int v = id_at[nr][nc];
                        fox_adj[u].push_back(v);
                        if (dr == 1) goose_adj[u].push_back(v);
                    }
                }
            }
        }
    }

    /// Returns true if Geese (moving first or second based on `geese_move_first`) force Fox entrapment
    /// from initial setup (Geese on row 0, Fox on `(r_fox, c_fox)` on dark square).
    bool geese_win(int fox_r, int fox_c, bool geese_move_first = false) const {
        assert(id_at[fox_r][fox_c] != -1);
        int M = static_cast<int>(sq.size());
        std::vector<std::array<int, 3>> tuples;
        std::map<std::array<int, 3>, int> t_id;
        if (num_geese == 2) {
            for (int a = 0; a < M; ++a)
                for (int b = a + 1; b < M; ++b) {
                    std::array<int, 3> tp{a, b, 0};
                    t_id[tp] = static_cast<int>(tuples.size());
                    tuples.push_back(tp);
                }
        } else {
            for (int a = 0; a < M; ++a)
                for (int b = a + 1; b < M; ++b)
                    for (int c = b + 1; c < M; ++c) {
                        std::array<int, 3> tp{a, b, c};
                        t_id[tp] = static_cast<int>(tuples.size());
                        tuples.push_back(tp);
                    }
        }
        int T = static_cast<int>(tuples.size());
        int tot = T * M;
        // Win for Geese = +1, Win/Draw for Fox = -1 (since Geese always strictly increase sum of rows!)
        // Wait: Notice sum of Goose rows is strictly bounded! Any loop only occurs if Geese had NO forward moves,
        // meaning Geese ALREADY lost immediately! Wait no: Fox could move indefinitely IF Geese NEVER run out?
        // No! Fox and Geese STRICTLY ALTERNATE! Every Goose move increases sum(r_geese), so a full game can last
        // AT MOST 2 * (num_geese * (N - 1)) plies! It is a FINITE DAG!!
        std::vector<int> memo(tot * 2, -1); // -1 unvis, 1 geese win, 0 fox win
        auto occ = [&](const std::array<int, 3> &tp, int x) {
            return std::ranges::contains(tp | std::views::take(num_geese), x);
        };
        auto dfs = [&](this auto &&self, int tid, int f, int turn_g) -> int {
            int key = (tid * M + f) * 2 + turn_g;
            if (memo[key] != -1) return memo[key];
            const auto &tp = tuples[tid];
            if (turn_g) {
                for (int i = 0; i < num_geese; ++i) {
                    for (int nxt : goose_adj[tp[i]]) if (nxt != f && !occ(tp, nxt)) {
                        std::array<int, 3> nt = tp;
                        nt[i] = nxt;
                        std::ranges::sort(nt | std::views::take(num_geese));
                        if (self(t_id[nt], f, 0) == 1) return memo[key] = 1;
                    }
                }
                return memo[key] = 0;
            } else {
                for (int nf : fox_adj[f]) if (!occ(tp, nf)) {
                    if (self(tid, nf, 1) == 0) return memo[key] = 0;
                }
                return memo[key] = 1; // Fox trapped (no legal move -> Geese win!)
            }
        };
        std::array<int, 3> init_tp{};
        for (int i = 0; i < num_geese; ++i) init_tp[i] = i; // dark squares on row 0 are indices 0..num_geese-1
        return dfs(t_id[init_tp], id_at[fox_r][fox_c], geese_move_first ? 1 : 0) == 1;
    }
};

/// Magic Fifteen (equivalent to 3x3 Tic-Tac-Toe via Lo Shu Magic Square {8,1,6; 3,5,7; 4,9,2}).
/// Given 9-bit masks for digits (d-1) held by P1 and P2, returns {outcome(+1/0/-1), best_digit(1..9)}.
inline std::pair<int, int> magic_fifteen_eval(int p1_mask, int p2_mask, bool p1_turn) {
    static constexpr int LINES[8] = {
        (1<<7)|(1<<0)|(1<<5), // 8+1+6=15
        (1<<2)|(1<<4)|(1<<6), // 3+5+7=15
        (1<<3)|(1<<8)|(1<<1), // 4+9+2=15
        (1<<7)|(1<<2)|(1<<3), // 8+3+4=15
        (1<<0)|(1<<4)|(1<<8), // 1+5+9=15
        (1<<5)|(1<<6)|(1<<1), // 6+7+2=15
        (1<<7)|(1<<4)|(1<<1), // 8+5+2=15
        (1<<5)|(1<<4)|(1<<3)  // 6+5+4=15
    };
    auto has_win = [](int m) {
        for (int l : LINES) if ((m & l) == l) return true;
        return false;
    };
    if (has_win(p1_mask)) return {+1, -1};
    if (has_win(p2_mask)) return {-1, -1};
    int used = p1_mask | p2_mask;
    if (used == (1 << 9) - 1) return {0, -1};
    int best_val = p1_turn ? -2 : 2, best_d = -1;
    for (int d = 0; d < 9; ++d) if (!(used & (1 << d))) {
        auto [sc, _] = magic_fifteen_eval(p1_turn ? (p1_mask | (1 << d)) : p1_mask,
                                          p1_turn ? p2_mask : (p2_mask | (1 << d)),
                                          !p1_turn);
        if ((p1_turn && sc > best_val) || (!p1_turn && sc < best_val)) {
            best_val = sc;
            best_d = d + 1;
        }
    }
    return {best_val, best_d};
}

/// Lewthwaite's Game on an n x n sliding grid with single empty center/boundary `(hole_r, hole_c)`:
/// First moves an adjacent orthogonal piece into hole; equivalent to bipartite vertex-path game on grid!
/// By Conway/WW pairing theorem: if `n * n` is odd and hole is on the MAJORITY color (e.g., center of 5x5),
/// remaining grid has a perfect domino matching -> Second player ALWAYS wins!
/// Returns true iff First wins from arbitrary initial `(hole_r, hole_c)` via Hopcroft/Kuhn matching.
inline bool lewthwaite_first_wins(int n, int hole_r, int hole_c) {
    assert(n >= 1 && 0 <= hole_r && hole_r < n && 0 <= hole_c && hole_c < n);
    // For general grid: hole parity splits vertices into color A (even r+c) and B (odd r+c).
    // Grid with 1 hole has perfect matching iff N is odd and hole is on majority color (even r+c)!
    // Wait: on ANY grid path game, starting at `h`, First wins iff `h` is forced in EVERY max matching
    // of the FULL grid! On even*even or odd*odd grid: check if N is even (full grid has perfect matching -> Second wins?
    // WAIT: on 2x2 grid (4 vertices), remove 1 hole leaves 3 vertices! Starting at neighbor of hole -> First moves 1 -> leaves 2?
    // Wait: on 2x2: (0,0)=hole, (0,1)->(0,0), now (0,1) is hole -> Second moves (1,1)->(0,1) -> First moves (1,0)->(1,1) -> First WINS!).
    // General exact rule: run Kuhn on grid minus hole vs full grid!
    // Check directly whether removing `hole` reduces max matching of FULL grid!
    // Actually on ANY grid G: First wins iff `hole` is NOT an optional unmatched vertex in FULL grid,
    // i.e., `max_matching(G) > max_matching(G \ {hole})`!
    int N2 = n * n;
    auto run_matching = [&](int skip_id) {
        std::vector<std::vector<int>> adj(N2);
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                int u = r * n + c;
                if (u == skip_id || ((r + c) & 1)) continue;
                for (auto [dr, dc] : std::array<std::pair<int, int>, 4>{{{1,0},{-1,0},{0,1},{0,-1}}}) {
                    int nr = r + dr, nc = c + dc;
                    int v = nr * n + nc;
                    if (0 <= nr && nr < n && 0 <= nc && nc < n && v != skip_id) adj[u].push_back(v);
                }
            }
        }
        std::vector<int> mt(N2, -1), vis(N2, -1);
        int timer = 0, match = 0;
        auto dfs = [&](this auto &&self, int u) -> bool {
            if (vis[u] == timer) return false;
            vis[u] = timer;
            for (int v : adj[u]) if (mt[v] == -1 || self(mt[v])) {
                mt[v] = u;
                return true;
            }
            return false;
        };
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                int u = r * n + c;
                if (u != skip_id && ((r + c) & 1) == 0) {
                    ++timer;
                    if (dfs(u)) ++match;
                }
            }
        }
        return match;
    };
    return run_matching(-1) > run_matching(hole_r * n + hole_c);
}

// -----------------------------------------------------------------------------
// 5. Ferguson Part II & III: Latin Square, TU Cooperative Threats & All-In Endgame
// -----------------------------------------------------------------------------

/// Ferguson Part II §2.5 Latin Square Game: checks if every row & col is a permutation
/// of sorted row 0; if true returns exact uniform Nash equilibrium in O(n^2), else falls back to LP.
inline MatrixGameSolution latin_square_zero_sum_solve(const std::vector<std::vector<double>> &A) {
    int n = static_cast<int>(A.size());
    if (n == 0 || static_cast<int>(A[0].size()) != n) return solve_matrix_game_full(A);
    std::vector<double> base = A[0];
    std::ranges::sort(base);
    bool is_latin = true;
    for (int i = 0; i < n && is_latin; ++i) {
        std::vector<double> row = A[i], col(n);
        for (int j = 0; j < n; ++j) col[j] = A[j][i];
        std::ranges::sort(row);
        std::ranges::sort(col);
        for (int j = 0; j < n; ++j) if (std::abs(row[j] - base[j]) > 1e-9 || std::abs(col[j] - base[j]) > 1e-9) {
            is_latin = false;
            break;
        }
    }
    if (!is_latin) return solve_matrix_game_full(A);
    double sum = std::ranges::fold_left(base, 0.0, std::plus<>{});
    return {sum / n, std::vector<double>(n, 1.0 / n), std::vector<double>(n, 1.0 / n)};
}

/// Ferguson Part III §4.2 Transferable Utility (TU) Cooperative Bimatrix Solution:
/// Finds joint max sum sigma = max(A_ij + B_ij), solves zero-sum threat game (A - B)
/// with value delta and strategies (p*, q*), disagreement point D*, cooperative TU payoff phi*.
struct TUCoopSolution {
    double sigma = 0.0;
    double delta = 0.0;
    std::pair<int, int> coop_cell{0, 0};
    std::pair<double, double> threat_point{0.0, 0.0};
    std::pair<double, double> phi{0.0, 0.0};
    double side_payment_2_to_1 = 0.0;
};

inline TUCoopSolution tu_cooperative_nash_solution(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    double sigma = -1e100;
    std::pair<int, int> best_cell{0, 0};
    std::vector<std::vector<double>> diff(m, std::vector<double>(n, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (A[i][j] + B[i][j] > sigma) {
                sigma = A[i][j] + B[i][j];
                best_cell = {i, j};
            }
            diff[i][j] = A[i][j] - B[i][j];
        }
    }
    auto th = solve_matrix_game_full(diff);
    double d1 = 0.0, d2 = 0.0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            double w = th.p[i] * th.q[j];
            d1 += w * A[i][j];
            d2 += w * B[i][j];
        }
    }
    double phi1 = 0.5 * (sigma + th.value);
    double phi2 = 0.5 * (sigma - th.value);
    double side = phi1 - A[best_cell.first][best_cell.second];
    return {sigma, th.value, best_cell, {d1, d2}, {phi1, phi2}, side};
}

/// Ferguson Part III §4.3 Shapley Lambda-Transfer NTU Bargaining Solution:
/// Finds scale lambda > 0 so the TU solution on (lambda * A, B) lands inside the
/// feasible NTU convex hull of payoffs {(A_ij, B_ij)}, computing (phi1, phi2) and lambda*.
inline std::tuple<double, double, double> ntu_lambda_transfer_solution(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    std::vector<std::pair<double, double>> pts; pts.reserve(m * n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            pts.push_back({A[i][j], B[i][j]});

    // Build closed convex hull CCW via Andrew's monotone chain
    std::ranges::sort(pts);
    pts.erase(std::ranges::unique(pts, [](auto &x, auto &y) {
        return std::abs(x.first - y.first) < 1e-11 && std::abs(x.second - y.second) < 1e-11;
    }).begin(), pts.end());
    auto cross = [](auto o, auto a, auto b) {
        return (a.first - o.first) * (b.second - o.second) -
               (a.second - o.second) * (b.first - o.first);
    };
    std::vector<std::pair<double, double>> hull;
    for (auto &p : pts) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull.back(), p) <= 1e-11) hull.pop_back();
        hull.push_back(p);
    }
    size_t low_sz = hull.size();
    for (size_t i = pts.size(); i-- > 0;) if (i != pts.size() - 1) {
        while (hull.size() > low_sz && cross(hull[hull.size() - 2], hull.back(), pts[i]) <= 1e-11) hull.pop_back();
        hull.push_back(pts[i]);
    }
    if (hull.size() > 1) hull.pop_back();

    // Signed distance / half-plane feasibility check: inside iff all CCW edges have cross >= -tol
    auto in_hull = [&](double x, double y) -> bool {
        if (hull.size() == 1) return std::abs(x - hull[0].first) < 1e-6 && std::abs(y - hull[0].second) < 1e-6;
        if (hull.size() == 2) {
            auto a = hull[0], b = hull[1];
            double dx = b.first - a.first, dy = b.second - a.second;
            double len2 = dx * dx + dy * dy;
            if (len2 < 1e-14) return false;
            double t = ((x - a.first) * dx + (y - a.second) * dy) / len2;
            return std::abs(cross(a, b, std::pair<double, double>{x, y})) <= 1e-7 * std::sqrt(len2) &&
                   t >= -1e-7 && t <= 1.0 + 1e-7;
        }
        for (size_t i = 0; i < hull.size(); ++i) {
            auto a = hull[i], b = hull[(i + 1) % hull.size()];
            double elen = std::hypot(b.first - a.first, b.second - a.second);
            if (cross(a, b, std::pair<double, double>{x, y}) < -1e-7 * std::max(1.0, elen)) return false;
        }
        return true;
    };

    auto eval_lambda = [&](double lam) -> std::pair<double, double> {
        std::vector<std::vector<double>> lA(m, std::vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                lA[i][j] = lam * A[i][j];
        auto tu = tu_cooperative_nash_solution(lA, B);
        return {tu.phi.first / lam, tu.phi.second};
    };

    // Pareto-exact solver for lambda > 0:
    // Since lambda * phi1(lam) + phi2(lam) = sigma(lam), any feasible (phi1, phi2) in `hull`
    // MUST lie on the upper-right Pareto frontier: either an interior point of a sloped Pareto edge
    // (where lambda equals -dy/dx of that edge) or a Pareto vertex V_k in [lam_lo, lam_hi].
    std::vector<std::pair<double, double>> pareto;
    {
        auto upper = pts;
        // Sort by x ascending, y ascending so at tied x only highest y survives upper hull.
        std::ranges::sort(upper, [](auto &a, auto &b) {
            if (std::abs(a.first - b.first) > 1e-11) return a.first < b.first;
            return a.second < b.second;
        });
        std::vector<std::pair<double, double>> uh;
        for (auto &p : upper) {
            while (uh.size() >= 2 && cross(uh[uh.size() - 2], uh.back(), p) >= -1e-11) uh.pop_back();
            uh.push_back(p);
        }
        // Keep strictly Pareto upper-right suffix (strictly decreasing y and strictly increasing x)
        double max_y = -1e100;
        for (const auto &pt : uh | std::views::reverse) if (pt.second > max_y + 1e-11) {
            pareto.push_back(pt);
            max_y = pt.second;
        }
        std::ranges::reverse(pareto);
    }

    // 1. Test every exact Pareto edge normal slope lambda = (y_k - y_{k+1}) / (x_{k+1} - x_k)
    std::vector<double> edge_lams;
    for (size_t k = 0; k + 1 < pareto.size(); ++k) {
        double dx = pareto[k + 1].first - pareto[k].first;
        double dy = pareto[k].second - pareto[k + 1].second;
        if (dx > 1e-11 && dy > 1e-11) {
            double lam = dy / dx;
            edge_lams.push_back(lam);
            auto [u1, u2] = eval_lambda(lam);
            if (in_hull(u1, u2)) return {u1, u2, lam};
        }
    }

    // 2. Test every Pareto vertex bracket [lam_lo, lam_hi] by sign change / bisection of u1(lam) - V_k.x
    for (size_t k = 0; k < pareto.size(); ++k) {
        double l_lo = (k == 0) ? 1e-6 : edge_lams[k - 1];
        double l_hi = (k + 1 == pareto.size()) ? 1e6 : edge_lams[k];
        if (l_lo > l_hi) std::swap(l_lo, l_hi);
        auto [u_lo, v_lo] = eval_lambda(l_lo);
        if (in_hull(u_lo, v_lo)) return {u_lo, v_lo, l_lo};
        auto [u_hi, v_hi] = eval_lambda(l_hi);
        if (in_hull(u_hi, v_hi)) return {u_hi, v_hi, l_hi};
        double f_lo = u_lo - pareto[k].first;
        double f_hi = u_hi - pareto[k].first;
        if (f_lo * f_hi <= 0.0) {
            double a = l_lo, b = l_hi, fa = f_lo;
            for (int it = 0; it < 80; ++it) {
                double mid = (a > 0 && b / a > 4.0) ? std::sqrt(a * b) : 0.5 * (a + b);
                auto [um, vm] = eval_lambda(mid);
                if (in_hull(um, vm)) return {um, vm, mid};
                double fm = um - pareto[k].first;
                if (fa * fm <= 0.0) {
                    b = mid;
                } else {
                    a = mid;
                    fa = fm;
                }
            }
            double lam = 0.5 * (a + b);
            auto [um, vm] = eval_lambda(lam);
            return {um, vm, lam};
        }
    }

    // 3. Fallback log sweep in case of flat horizontal/vertical boundary ties
    for (int s = -60; s <= 60; ++s) {
        double lam = std::pow(1.2, s);
        auto [u1, u2] = eval_lambda(lam);
        if (in_hull(u1, u2)) return {u1, u2, lam};
    }
    auto [u1, u2] = eval_lambda(1.0);
    return {u1, u2, 1.0};
}

/// Ferguson Part III §4.4 End-Game with an All-In Player:
/// Main pot A, bet B, win probability p for Player I (Player III all-in, passive).
/// Evaluates both the Honest/Fold equilibrium and repeated Shapley lambda-Transfer NTU values.
struct AllInEndgameSolution {
    std::pair<double, double> honest_equilibrium_payoffs{0.0, 0.0};
    double max_harmless_bluff_prob = 0.0;
    double ntu_p1_payoff = 0.0;
    double ntu_p2_payoff = 0.0;
};

inline AllInEndgameSolution ferguson_all_in_endgame(double pot_A, double bet_B, double win_prob_p) {
    assert(pot_A > 0.0 && bet_B > 0.0 && win_prob_p > 0.0 && win_prob_p < 1.0);
    double p = win_prob_p;
    double p1_h = p * pot_A, p2_h = (1.0 - p) * pot_A;
    double x_lim = (p * bet_B) / ((1.0 - p) * (pot_A + bet_B));
    std::vector<std::vector<double>> A_mat = {
        {p * (pot_A + bet_B), p * pot_A},
        {p * (pot_A + bet_B) - (1.0 - p) * bet_B, p * pot_A}
    };
    std::vector<std::vector<double>> B_mat = {
        {-p * bet_B + (1.0 - p) * pot_A, (1.0 - p) * pot_A},
        {-p * bet_B + (1.0 - p) * (pot_A + bet_B), 0.0}
    };
    auto [u1, u2, _lam] = ntu_lambda_transfer_solution(A_mat, B_mat);
    return {{p1_h, p2_h}, x_lim, u1, u2};
}

} // namespace cp
