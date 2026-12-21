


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
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. Cutcake O(1) Formula & Seating Couples (Du 2018 + Winning Ways Ch. 2)
// -----------------------------------------------------------------------------

/// O(1) Conway exact integer value for h x w Cutcake:
/// Left (Alice) slices horizontally into h1 + h2 = h; Right (Bob) slices vertically
/// into w1 + w2 = w; 1x1 has value 0. Handles coordinates up to 10^18.
inline long long cutcake_value(long long h, long long w) {
    assert(h >= 1 && w >= 1);
    auto bit_floor_pow = [](long long x) -> int {
        int p = 0;
        while ((1ULL << (p + 1)) <= static_cast<unsigned long long>(x)) ++p;
        return p;
    };
    int k = bit_floor_pow(std::min(h, w));
    if (h <= w) return -((w >> k) - 1);
    return (h >> k) - 1;
}

/// Exact Partizan values for 2-cell Strip Col / Seating Couples (Du 2018 p.16-17 + gameTheory4.pdf p.33-34):
/// Given segments of `n` empty seats bounded on both sides by `'L'`, `'R'`, or free edge `'-'`:
///  - `lr_couples == false` (Du 2018 p.17 2-cell Col `LL`/`RR`, matching `R5R = {R3L+L0R, R2L+L1R | R1R+R2R} = 1/2`):
///    Left places `LL`, Right places `RR`, forbidding identical symbols adjacent (`b != me`).
///  - `lr_couples == true` (Winning Ways / gameTheory4.pdf p.33-34 Seating Couples):
///    Left places `LR`, Right places `RL`; same symbols may sit adjacent while opposite external symbols
///    (`L` next to `R`) are forbidden (`b == '-' || b == me`).
struct SeatingCouplesSolver {
    PartizanArena arena;
    std::vector<int> LnL, LnR, RnL, RnR, free_n, Ln, Rn;

    void precompute(int max_n, bool lr_couples = false) {
        assert(max_n >= 0);
        LnL.assign(max_n + 1, arena.ZERO);
        LnR.assign(max_n + 1, arena.ZERO);
        RnL.assign(max_n + 1, arena.ZERO);
        RnR.assign(max_n + 1, arena.ZERO);
        free_n.assign(max_n + 1, arena.ZERO);
        Ln.assign(max_n + 1, arena.ZERO);
        Rn.assign(max_n + 1, arena.ZERO);

        auto seg = [&](char a, int len, char b) -> int {
            if (a != '-' && b != '-') {
                if (a == 'L' && b == 'L') return LnL[len];
                if (a == 'R' && b == 'R') return RnR[len];
                if (a == 'L' && b == 'R') return LnR[len];
                return RnL[len];
            }
            if (a == '-' && b == '-') return free_n[len];
            if (!lr_couples) {
                char known = (a != '-') ? a : b;
                return (known == 'L') ? Ln[len] : Rn[len];
            }
            // Under reflect + swap(L<->R), '-'..R == L..'-' and '-'..L == R..'-'.
            if (b == '-') return (a == 'L') ? Ln[len] : Rn[len];
            return (b == 'R') ? Ln[len] : Rn[len];
        };

        auto compat = [&](int gap, char bound, char placed_end) -> bool {
            if (gap > 0 || bound == '-') return true;
            return lr_couples ? (bound == placed_end) : (bound != placed_end);
        };

        auto build = [&](int n, char b1, char b2) -> int {
            char l_end1 = 'L', l_end2 = lr_couples ? 'R' : 'L';
            char r_end1 = 'R', r_end2 = lr_couples ? 'L' : 'R';
            std::vector<int> l_opts, r_opts;
            for (int i = 0; i <= n - 2; ++i) {
                int j = n - 2 - i;
                if (compat(i, b1, l_end1) && compat(j, b2, l_end2)) {
                    l_opts.push_back(arena.add(seg(b1, i, l_end1), seg(l_end2, j, b2)));
                }
                if (compat(i, b1, r_end1) && compat(j, b2, r_end2)) {
                    r_opts.push_back(arena.add(seg(b1, i, r_end1), seg(r_end2, j, b2)));
                }
            }
            return arena.make_canonical(std::move(l_opts), std::move(r_opts));
        };

        for (int n = 2; n <= max_n; ++n) {
            LnL[n] = build(n, 'L', 'L');
            LnR[n] = build(n, 'L', 'R');
            RnL[n] = lr_couples ? build(n, 'R', 'L') : LnR[n];
            RnR[n] = build(n, 'R', 'R');
            Ln[n] = build(n, 'L', '-');
            Rn[n] = build(n, 'R', '-');
            free_n[n] = build(n, '-', '-');
        }
    }
};

// -----------------------------------------------------------------------------
// 2. O(N log^2 N) Blue-Red Hackenbush Tree Solver (Conway / Berlekamp / Du 2018)
// -----------------------------------------------------------------------------

/// Exact dyadic-rational structure `x = integer_part + sum_{pos} 2^(b+off) - sum_{neg} 2^(b+off)`
/// supporting O(1) lazy bit-shift and O(|small| log N) amortized binary carry merging
/// without 64-bit denominator overflow, allowing Blue-Red Hackenbush trees up to 10^5 nodes.
struct DyadicSparseVal {
    long long int_part = 0;
    long long offset = 0; // true exponent = stored_exp + offset (always < 0)
    std::set<long long> pos_bits;
    std::set<long long> neg_bits;

    void add_power(bool positive, long long true_exp) {
        assert(true_exp < 0);
        auto insert_carry = [&](std::set<long long> &same,
                                std::set<long long> &opp,
                                int int_delta,
                                long long cur_true) {
            while (cur_true < 0) {
                long long raw = cur_true - offset;
                if (auto it_opp = opp.find(raw); it_opp != opp.end()) {
                    opp.erase(it_opp);
                    return;
                }
                if (auto it_s = same.find(raw); it_s != same.end()) {
                    same.erase(it_s);
                    ++cur_true;
                } else {
                    same.insert(raw);
                    return;
                }
            }
            int_part += int_delta;
        };
        if (positive) insert_carry(pos_bits, neg_bits, +1, true_exp);
        else insert_carry(neg_bits, pos_bits, -1, true_exp);
    }

    int frac_sign() const {
        if (pos_bits.empty() && neg_bits.empty()) return 0;
        if (neg_bits.empty()) return +1;
        if (pos_bits.empty()) return -1;
        long long mp = *pos_bits.rbegin();
        long long mn = *neg_bits.rbegin();
        return (mp > mn) ? +1 : -1;
    }

    /// Returns -1 if x < 0, 0 if x == 0, +1 if x > 0.
    int sign() const {
        int fs = frac_sign();
        if (int_part > 0) return +1;
        if (int_part < -1) return -1;
        if (int_part == -1) return -1; // -1 + F < 0 always since F < 1
        return fs;                     // int_part == 0
    }

    /// Returns ceiling(-x) when x < 0.
    long long ceil_neg() const {
        assert(sign() < 0);
        int fs = frac_sign();
        return (fs >= 0) ? (-int_part) : (-int_part + 1);
    }

    void negate_inplace() {
        int_part = -int_part;
        pos_bits.swap(neg_bits);
    }

    /// Small-to-large merge `this += other` (consumes `other`).
    void add_consume(DyadicSparseVal &&other) {
        if (pos_bits.size() + neg_bits.size() < other.pos_bits.size() + other.neg_bits.size()) {
            std::swap(*this, other);
        }
        int_part += other.int_part;
        for (long long raw : other.pos_bits) add_power(true, raw + other.offset);
        for (long long raw : other.neg_bits) add_power(false, raw + other.offset);
    }

    /// Prepends a Blue edge (`L`) below current subtree: x -> f_L(x).
    void apply_blue_edge() {
        if (sign() >= 0) {
            int_part += 1;
            return;
        }
        long long k = ceil_neg();
        assert(k >= 1);
        int fs = frac_sign();
        offset -= k;
        if (fs >= 0) {
            // x = -k + F (0 <= F < 1) => f_L(x) = 2^-k + F * 2^-k
            int_part = 0;
            add_power(true, -k);
        } else {
            // x = -(k-1) + F (-1 < F < 0) => f_L(x) = 2^-(k-1) + F * 2^-k
            if (k == 1) {
                int_part = 1;
            } else {
                int_part = 0;
                add_power(true, -(k - 1));
            }
        }
    }

    /// Prepends a Red edge (`R`) below current subtree: x -> -f_L(-x).
    void apply_red_edge() {
        negate_inplace();
        apply_blue_edge();
        negate_inplace();
    }

    double to_approx_double() const {
        double v = static_cast<double>(int_part);
        int cnt = 0;
        for (auto it = pos_bits.rbegin(); it != pos_bits.rend() && cnt < 60; ++it, ++cnt) {
            long long te = *it + offset;
            if (te >= -60) v += std::ldexp(1.0, static_cast<int>(te));
        }
        cnt = 0;
        for (auto it = neg_bits.rbegin(); it != neg_bits.rend() && cnt < 60; ++it, ++cnt) {
            long long te = *it + offset;
            if (te >= -60) v -= std::ldexp(1.0, static_cast<int>(te));
        }
        return v;
    }
};

/// Solves an N-vertex grounded Blue-Red Hackenbush tree (`root = ground`) in
/// O(N log^2 N) total time using Colon Principle + Small-to-Large Lazy Shifts.
struct BlueRedTreeHackenbush {
    int n = 0;
    std::vector<std::vector<std::pair<int, char>>> adj;

    explicit BlueRedTreeHackenbush(int n_) : n(n_), adj(n_) { assert(n > 0); }

    void add_edge(int u, int v, char color) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        assert(color == 'L' || color == 'B' || color == 'R');
        char norm = (color == 'L' || color == 'B') ? 'L' : 'R';
        adj[u].push_back({v, norm});
        adj[v].push_back({u, norm});
    }

    /// Returns exact sparse surreal value (Left wins if >0, Right wins if <0, 2nd wins if ==0)
    /// using iterative BFS + reverse-order accumulation (O(1) stack depth for N = 10^5 paths).
    DyadicSparseVal evaluate(int ground = 0) const {
        std::vector<int> parent(n, -1);
        std::vector<char> pcol(n, 0);
        std::vector<int> order; order.reserve(n);
        std::queue<int> q;
        parent[ground] = ground;
        q.push(ground);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (auto [v, col] : adj[u]) if (parent[v] == -1) {
                parent[v] = u;
                pcol[v] = col;
                q.push(v);
            }
        }
        std::vector<DyadicSparseVal> dp(n);
        for (int i = static_cast<int>(order.size()) - 1; i >= 1; --i) {
            int u = order[i];
            if (pcol[u] == 'L') dp[u].apply_blue_edge();
            else dp[u].apply_red_edge();
            dp[parent[u]].add_consume(std::move(dp[u]));
        }
        return std::move(dp[ground]);
    }
};

// -----------------------------------------------------------------------------
// 3. Ordinal Bracketed 01-String Hackenbush (Du 2018 p.28-29, omega / const / 1/omega)
// -----------------------------------------------------------------------------

/// Evaluates finite sums of parenthesized repeating binary Hackenbush strings
/// (e.g. `u(v)w`, where characters `l_ch` favor Left and `r_ch` favor Right):
/// Computes exact `(omega_coeff, const_rational, inv_omega_sign)` sum!
struct OrdinalBracketHackenbush {
    struct Value {
        long long omega_num = 0;
        long long omega_den = 1;
        __int128 c_num = 0;
        __int128 c_den = 1;
        __int128 eps_num = 0;
        __int128 eps_den = 1;

        static __int128 gcd128(__int128 a, __int128 b) {
            if (a < 0) a = -a;
            if (b < 0) b = -b;
            while (b != 0) {
                __int128 t = a % b;
                a = b;
                b = t;
            }
            return a;
        }

        static void add_frac(__int128 &an, __int128 &ad, __int128 bn, __int128 bd) {
            if (bn == 0) return;
            __int128 g1 = gcd128(ad, bd);
            __int128 ad_r = ad / g1, bd_r = bd / g1;
            __int128 num = an * bd_r + bn * ad_r;
            __int128 den = ad_r * bd_r * g1;
            if (den < 0) { num = -num; den = -den; }
            if (num == 0) { an = 0; ad = 1; return; }
            __int128 g = gcd128(num, den);
            an = num / g;
            ad = den / g;
        }

        Value &operator+=(const Value &o) {
            omega_num += o.omega_num;
            add_frac(c_num, c_den, o.c_num, o.c_den);
            add_frac(eps_num, eps_den, o.eps_num, o.eps_den);
            return *this;
        }

        /// Returns +1 (Left wins), -1 (Right wins), or 0 (Second player wins).
        int outcome() const {
            if (omega_num != 0) return (omega_num > 0) ? 1 : -1;
            if (c_num != 0) return (c_num > 0) ? 1 : -1;
            if (eps_num != 0) return (eps_num > 0) ? 1 : -1;
            return 0;
        }
    };

    /// Unsigned big integer (base 10^9) so multi-string rational sums never overflow even at L=50.
    struct BigFrac {
        static constexpr uint32_t BASE = 1000000000U;
        using UInt = std::vector<uint32_t>;

        static void trim(UInt &a) {
            while (!a.empty() && a.back() == 0) a.pop_back();
        }
        static UInt from_u128(__int128 v) {
            if (v < 0) v = -v;
            UInt r;
            while (v > 0) {
                r.push_back(static_cast<uint32_t>(v % BASE));
                v /= BASE;
            }
            return r;
        }
        static int cmp_abs(const UInt &a, const UInt &b) {
            if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
            for (size_t i = a.size(); i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
            return 0;
        }
        static UInt add_abs(const UInt &a, const UInt &b) {
            UInt r(std::max(a.size(), b.size()), 0);
            uint64_t c = 0;
            for (size_t i = 0; i < r.size(); ++i) {
                uint64_t s = c + (i < a.size() ? a[i] : 0ULL) + (i < b.size() ? b[i] : 0ULL);
                r[i] = static_cast<uint32_t>(s % BASE);
                c = s / BASE;
            }
            if (c) r.push_back(static_cast<uint32_t>(c));
            return r;
        }
        static UInt sub_abs(const UInt &a, const UInt &b) { // requires a >= b
            UInt r(a.size(), 0);
            int64_t brw = 0;
            for (size_t i = 0; i < a.size(); ++i) {
                int64_t d = static_cast<int64_t>(a[i]) - (i < b.size() ? static_cast<int64_t>(b[i]) : 0LL) - brw;
                if (d < 0) { d += BASE; brw = 1; } else brw = 0;
                r[i] = static_cast<uint32_t>(d);
            }
            trim(r);
            return r;
        }
        static UInt mul_abs(const UInt &a, const UInt &b) {
            if (a.empty() || b.empty()) return {};
            UInt r(a.size() + b.size(), 0);
            for (size_t i = 0; i < a.size(); ++i) {
                uint64_t c = 0;
                for (size_t j = 0; j < b.size(); ++j) {
                    uint64_t cur = r[i + j] + static_cast<uint64_t>(a[i]) * b[j] + c;
                    r[i + j] = static_cast<uint32_t>(cur % BASE);
                    c = cur / BASE;
                }
                if (c) r[i + b.size()] += static_cast<uint32_t>(c);
            }
            trim(r);
            return r;
        }
        int sign = 0;
        UInt num, den{1};

        void add(__int128 bn, __int128 bd) {
            if (bn == 0) return;
            int bs = (bn < 0) ? -1 : 1;
            if (bd < 0) { bs = -bs; bd = -bd; }
            UInt bnu = from_u128(bn), bdu = from_u128(bd);
            if (sign == 0) {
                sign = bs; num = std::move(bnu); den = std::move(bdu);
                return;
            }
            UInt t1 = mul_abs(num, bdu);
            UInt t2 = mul_abs(bnu, den);
            den = mul_abs(den, bdu);
            if (sign == bs) {
                num = add_abs(t1, t2);
            } else {
                int c = cmp_abs(t1, t2);
                if (c == 0) { sign = 0; num.clear(); den = {1}; }
                else if (c > 0) { num = sub_abs(t1, t2); }
                else { sign = bs; num = sub_abs(t2, t1); }
            }
        }
    };

    /// Evaluates single bracketed string `s` (e.g. `"11(10)01"`, default l_ch='L'/'1', r_ch='R'/'0'
    /// configurable). By Du 2018: an all-same infinite prefix produces +/-omega + tail(w);
    /// otherwise `v` yields a geometric binary series and `w` contributes an O(1/omega) tail.
    static Value evaluate_string(const std::string &s, char l_ch = 'L', char r_ch = 'R') {
        Value res;
        auto sgn = [&](char ch) -> int {
            if (ch == l_ch) return +1;
            assert(ch == r_ch);
            return -1;
        };

        auto lp = s.find('(');
        if (lp == std::string::npos) {
            // Finite string: exact Berlekamp dyadic value
            if (s.empty()) return res;
            int s0 = sgn(s[0]);
            size_t k = 0;
            while (k < s.size() && sgn(s[k]) == s0) ++k;
            if (k == s.size()) {
                res.c_num = static_cast<__int128>(s0) * static_cast<__int128>(k);
                return res;
            }
            res.c_num = static_cast<__int128>(s0) * static_cast<__int128>(k - 1) * 2 + s0;
            res.c_den = 2;
            __int128 den = 4;
            for (size_t i = k + 1; i < s.size(); ++i) {
                Value::add_frac(res.c_num, res.c_den, sgn(s[i]), den);
                den *= 2;
            }
            return res;
        }

        auto rp = s.find(')', lp + 1);
        assert(rp != std::string::npos && rp > lp + 1);
        std::string u = s.substr(0, lp);
        std::string v = s.substr(lp + 1, rp - lp - 1);
        std::string w = s.substr(rp + 1);

        // Check whether infinite `u v^omega` is purely one color -> +/- omega!
        std::string uv = u + v;
        int first_s = sgn(uv[0]);
        bool all_same = true;
        for (char ch : uv) if (sgn(ch) != first_s) { all_same = false; break; }
        if (all_same) {
            res.omega_num = first_s;
            // Suffix w behaves as Berlekamp(w) added to +/-omega (finite const shift!)
            Value tail = evaluate_string(w, l_ch, r_ch);
            res.c_num = tail.c_num;
            res.c_den = tail.c_den;
            return res;
        }

        // Otherwise switch occurs inside `u + v` at index `sw_idx`:
        int s0 = sgn(uv[0]);
        size_t sw_idx = 0;
        while (sw_idx < uv.size() && sgn(uv[sw_idx]) == s0) ++sw_idx;
        assert(sw_idx < uv.size());

        // Compute finite prefix up to index max(|u| - 1, sw_idx):
        // All characters at j > sw_idx belong to the binary fractional expansion:
        // weight of character at index `j` (`j >= sw_idx + 1`) is 2^{-(j - sw_idx + 1)}.
        //Wait: start by writing prefix + exact start index `rep_start = u.size()` of `v^omega`!
        size_t base_len = std::max(u.size(), sw_idx + 1);
        std::string finite_head = u;
        while (finite_head.size() < base_len) finite_head += v;
        // Take exact integer/fractional part from `finite_head`:
        Value head_val = evaluate_string(finite_head, l_ch, r_ch);
        res.c_num = head_val.c_num;
        res.c_den = head_val.c_den;

        // Remaining rotated repeating cycle `v_rot` starts at index `finite_head.size()`:
        // rotation offset inside `v` is `(finite_head.size() - u.size()) % v.size()`.
        size_t L = v.size();
        size_t rot = (finite_head.size() - u.size()) % L;
        std::string v_rot = v.substr(rot) + v.substr(0, rot);

        // First char of `v_rot` sits at 0-based index `finite_head.size()` (> sw_idx),
        // so its fractional weight exponent is `-(finite_head.size() - sw_idx + 1)`.
        int shift0 = static_cast<int>(finite_head.size() - sw_idx + 1);
        __int128 sum_v = 0;
        for (size_t i = 0; i < L; ++i) sum_v = sum_v * 2 + sgn(v_rot[i]);
        // Geometric series: sum_t (sum_v * 2^{-(shift0 + L - 1 + t*L)})
        // = sum_v / ((2^L - 1) * 2^{shift0 - 1})
        assert(shift0 >= 2 && L <= 50 && shift0 + static_cast<int>(L) <= 110);
        __int128 geom_den = ((__int128(1) << L) - 1) << (shift0 - 1);
        Value::add_frac(res.c_num, res.c_den, sum_v, geom_den);

        // Trailing w past `v^omega` contributes infinitesimal 1/omega signed fractional tail
        if (!w.empty()) {
            assert(w.size() <= 100);
            __int128 w_num = 0;
            __int128 w_den = __int128(1) << static_cast<int>(w.size());
            for (char ch : w) w_num = w_num * 2 + sgn(ch);
            __int128 g = Value::gcd128(w_num, w_den);
            res.eps_num = w_num / g;
            res.eps_den = w_den / g;
        }
        return res;
    }

    static int solve_sum(const std::vector<std::string> &strings, char l_ch = 'L', char r_ch = 'R') {
        long long omega_sum = 0;
        BigFrac c_sum, eps_sum;
        for (const auto &s : strings) {
            Value v = evaluate_string(s, l_ch, r_ch);
            omega_sum += v.omega_num;
            c_sum.add(v.c_num, v.c_den);
            eps_sum.add(v.eps_num, v.eps_den);
        }
        if (omega_sum != 0) return (omega_sum > 0) ? 1 : -1;
        if (c_sum.sign != 0) return c_sum.sign;
        return eps_sum.sign;
    }
};

// -----------------------------------------------------------------------------
// 4. Ferguson Games of Timing, Colonel Blotto, Correlated Eq, Bargaining, Voting
// -----------------------------------------------------------------------------

struct DuelSolution {
    double optimal_time = 0.5;
    double value = 0.0;
};

/// Ferguson Part II.5 Noisy Duel on [0, 1] with monotone increasing accuracy
/// functions `p1(t), p2(t)` satisfying `p(0)=0, p(1)=1`:
/// Optimal threshold satisfies `p1(t*) + p2(t*) = 1`, with value `2*p1(t*) - 1`.
template <class Func1, class Func2>
inline DuelSolution ferguson_noisy_duel(Func1 p1, Func2 p2) {
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 80; ++it) {
        double mid = 0.5 * (lo + hi);
        if (p1(mid) + p2(mid) < 1.0) lo = mid;
        else hi = mid;
    }
    double t = 0.5 * (lo + hi);
    return {t, 2.0 * p1(t) - 1.0};
}

/// Discretizes a Silent Duel on [0, 1] into `n_grid` firing instants `{i/(n-1)}`:
/// payoffs (+1, -1, 0), if miss opponent learns nothing and holds/fires later.
inline MatrixGameSolution ferguson_silent_duel_discretized(
    int n_grid, std::function<double(double)> p1, std::function<double(double)> p2) {
    assert(n_grid >= 2);
    std::vector<std::vector<double>> A(n_grid, std::vector<double>(n_grid, 0.0));
    for (int i = 0; i < n_grid; ++i) {
        double ti = static_cast<double>(i) / (n_grid - 1);
        double a = p1(ti);
        for (int j = 0; j < n_grid; ++j) {
            double tj = static_cast<double>(j) / (n_grid - 1);
            double b = p2(tj);
            if (i < j) {
                // P1 shoots first silently: hits w.p. a (+1), misses w.p. (1-a) and then P2 hits at tj -> -(1-a)*b + (1-a)*(1-b)*0?
                // Silent vs 1 bullet: if P1 hits (+1); else P2 fires at tj -> hits w.p. b (-1); if both miss (0)
                A[i][j] = a - (1.0 - a) * b;
            } else if (i > j) {
                A[i][j] = -b + (1.0 - b) * a;
            } else {
                // Simultaneous shots: a*(1-b) - (1-a)*b = a - b
                A[i][j] = a - b;
            }
        }
    }
    return solve_matrix_game_full(A);
}

/// Exact Discrete Colonel Blotto zero-sum solver via `solve_matrix_game_full`:
/// Enumerates all integer allocations summing to `s1` and `s2` across `B` weighted fields.
struct BlottoSolution {
    double value = 0.0;
    std::vector<std::vector<int>> p1_allocs, p2_allocs;
    std::vector<double> p, q;
};

inline BlottoSolution colonel_blotto_solve(int s1, int s2, const std::vector<double> &field_weights) {
    int B = static_cast<int>(field_weights.size());
    assert(B >= 1 && s1 >= 0 && s2 >= 0);
    auto gen_allocs = [&](int S) {
        std::vector<std::vector<int>> out;
        std::vector<int> cur(B, 0);
        auto dfs = [&](this auto &&self, int idx, int rem) -> void {
            if (idx == B - 1) {
                cur[idx] = rem;
                out.push_back(cur);
                return;
            }
            for (int x = 0; x <= rem; ++x) {
                cur[idx] = x;
                self(idx + 1, rem - x);
            }
        };
        dfs(0, S);
        return out;
    };
    auto a1 = gen_allocs(s1), a2 = gen_allocs(s2);
    int m = static_cast<int>(a1.size()), n = static_cast<int>(a2.size());
    std::vector<std::vector<double>> M(m, std::vector<double>(n, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            double sc = 0.0;
            for (int k = 0; k < B; ++k) {
                if (a1[i][k] > a2[j][k]) sc += field_weights[k];
                else if (a1[i][k] < a2[j][k]) sc -= field_weights[k];
            }
            M[i][j] = sc;
        }
    }
    auto sol = solve_matrix_game_full(M);
    return {sol.value, std::move(a1), std::move(a2), std::move(sol.p), std::move(sol.q)};
}

/// Correlated Equilibrium Solver (Aumann 1974 / Two-Phase Simplex LP):
/// Finds a joint probability distribution `z[i][j] >= 0` (sum = 1) satisfying
/// all incentive-compatibility constraints for P1 & P2 while maximizing `sum (w1*A + w2*B) z`.
struct CorrelatedEquilibrium {
    std::vector<std::vector<double>> z;
    double payoff_p1 = 0.0;
    double payoff_p2 = 0.0;
};

inline CorrelatedEquilibrium solve_correlated_equilibrium(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B,
    double w1 = 1.0,
    double w2 = 1.0) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    assert(m > 0 && n > 0 && static_cast<int>(B.size()) == m);
    int V = m * n; // z_{i*n + j} >= 0

    LinearProgram lp(V);
    lp.add_constraint(std::vector<double>(V, 1.0), LinearProgram::Sense::EQ, 1.0);
    for (int i = 0; i < m; ++i) {
        for (int ip = 0; ip < m; ++ip) if (i != ip) {
            std::vector<double> r(V, 0.0);
            for (int j = 0; j < n; ++j) r[i * n + j] = A[i][j] - A[ip][j];
            lp.add_constraint(std::move(r), LinearProgram::Sense::GE, 0.0);
        }
    }
    for (int j = 0; j < n; ++j) {
        for (int jp = 0; jp < n; ++jp) if (j != jp) {
            std::vector<double> r(V, 0.0);
            for (int i = 0; i < m; ++i) r[i * n + j] = B[i][j] - B[i][jp];
            lp.add_constraint(std::move(r), LinearProgram::Sense::GE, 0.0);
        }
    }

    std::vector<double> obj(V, 0.0);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) obj[i * n + j] = w1 * A[i][j] + w2 * B[i][j];

    auto res = lp.solve(obj, /*maximize=*/true);
    CorrelatedEquilibrium ce;
    ce.z.assign(m, std::vector<double>(n, 0.0));
    std::vector<double> sol_v = std::move(res.x);
    double tot = std::ranges::fold_left(sol_v, 0.0, std::plus<>{});
    if (tot > 1e-12) for (double &v : sol_v) v /= tot;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            ce.z[i][j] = sol_v[i * n + j];
            ce.payoff_p1 += ce.z[i][j] * A[i][j];
            ce.payoff_p2 += ce.z[i][j] * B[i][j];
        }
    }
    return ce;
}

/// Asymmetric Nash Bargaining Solution over convex hull of points `pts` with disagreement
/// threat point `(d1, d2)`: maximizes `(u1 - d1)^alpha * (u2 - d2)^(1 - alpha)`.
inline std::pair<double, double> nash_bargaining_solution(
    const std::vector<std::pair<double, double>> &pts,
    std::pair<double, double> threat,
    double alpha = 0.5) {
    assert(!pts.empty() && alpha >= 0.0 && alpha <= 1.0);
    // Upper-right Pareto frontier convex hull
    std::vector<std::pair<double, double>> f = pts;
    std::ranges::sort(f, [](auto &a, auto &b) {
        return a.first != b.first ? a.first < b.first : a.second > b.second;
    });
    // Keep convex upper frontier sorted by x ascending, y descending
    std::vector<std::pair<double, double>> pareto;
    auto cross = [](auto o, auto a, auto b) {
        return (a.first - o.first) * (b.second - o.second) -
               (a.second - o.second) * (b.first - o.first);
    };
    for (auto &p : f) {
        while (!pareto.empty() && pareto.back().second <= p.second) pareto.pop_back();
        while (pareto.size() >= 2 && cross(pareto[pareto.size() - 2], pareto.back(), p) >= 0.0) {
            pareto.pop_back();
        }
        pareto.push_back(p);
    }

    auto score = [&](std::pair<double, double> p) {
        double dx = p.first - threat.first, dy = p.second - threat.second;
        if (dx < -1e-12 || dy < -1e-12) return -1e100;
        dx = std::max(0.0, dx);
        dy = std::max(0.0, dy);
        return alpha * std::log(dx + 1e-30) + (1.0 - alpha) * std::log(dy + 1e-30);
    };

    std::pair<double, double> best = threat;
    double best_sc = -1e100;
    for (auto &p : pareto) {
        double sc = score(p);
        if (sc > best_sc) { best_sc = sc; best = p; }
    }
    for (size_t i = 0; i + 1 < pareto.size(); ++i) {
        auto A = pareto[i], B = pareto[i + 1];
        double lo = 0.0, hi = 1.0;
        for (int it = 0; it < 70; ++it) {
            double t1 = (2.0 * lo + hi) / 3.0;
            double t2 = (lo + 2.0 * hi) / 3.0;
            std::pair<double, double> p1{A.first + t1 * (B.first - A.first),
                                         A.second + t1 * (B.second - A.second)};
            std::pair<double, double> p2{A.first + t2 * (B.first - A.first),
                                         A.second + t2 * (B.second - A.second)};
            if (score(p1) < score(p2)) lo = t1;
            else hi = t2;
        }
        double tm = 0.5 * (lo + hi);
        std::pair<double, double> pm{A.first + tm * (B.first - A.first),
                                     A.second + tm * (B.second - A.second)};
        double sc = score(pm);
        if (sc > best_sc) { best_sc = sc; best = pm; }
    }
    return best;
}

/// Rubinstein Alternating-Offers Bargaining (infinite horizon with discounts `d1, d2 in (0, 1)`):
/// Unique subgame-perfect equilibrium share of a size-1 pie for proposer (Player 1) is `(1 - d2) / (1 - d1*d2)`.
inline std::pair<double, double> rubinstein_bargaining(double delta1, double delta2) {
    assert(delta1 >= 0.0 && delta1 < 1.0 && delta2 >= 0.0 && delta2 < 1.0);
    double s1 = (1.0 - delta2) / (1.0 - delta1 * delta2);
    return {s1, 1.0 - s1};
}

/// Checks whether pure/mixed strategy `p` is an Evolutionary Stable Strategy (ESS)
/// in symmetric population game `u(i, j) = A[i][j]`:
/// (1) Nash: p^T A p >= q^T A p for all q;
/// (2) Stability: for all best responses q != p, p^T A q > q^T A q.
inline bool is_evolutionary_stable(const std::vector<std::vector<double>> &A,
                                   const std::vector<double> &p,
                                   double tol = 1e-8) {
    int n = static_cast<int>(A.size());
    assert(n > 0 && static_cast<int>(p.size()) == n);
    std::vector<double> Ap(n, 0.0);
    double pAp = 0.0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) Ap[i] += A[i][j] * p[j];
        pAp += p[i] * Ap[i];
    }
    std::vector<int> br_indices;
    for (int i = 0; i < n; ++i) {
        if (Ap[i] > pAp + tol) return false;
        if (Ap[i] >= pAp - tol) br_indices.push_back(i);
    }
    // Check negative-definiteness of A on tangent subspace of pure best responses
    // For pure strategy / small support: ensure no pure q_i != p violates p^T A e_i > e_i^T A e_i
    // and check pairwise convex deviations among BRs
    for (int i : br_indices) {
        if (std::abs(p[i] - 1.0) <= tol && static_cast<int>(br_indices.size()) == 1) return true;
        std::vector<double> q(n, 0.0); q[i] = 1.0;
        bool same = true;
        for (int k = 0; k < n; ++k) if (std::abs(q[k] - p[k]) > 1e-6) same = false;
        if (same) continue;
        double pAq = 0.0;
        for (int k = 0; k < n; ++k) pAq += p[k] * A[k][i];
        if (pAq <= A[i][i] + tol) return false;
    }
    // Negative-definiteness of symmetric part S = 0.5 * (A + A^T) on tangent subspace
    // {v : sum_{i in br} v_i = 0} via Cholesky factorization of -M when |br| >= 2.
    if (br_indices.size() >= 2) {
        int r = br_indices[0];
        int k = static_cast<int>(br_indices.size()) - 1;
        std::vector<std::vector<double>> L(k, std::vector<double>(k, 0.0));
        auto sym = [&](int i, int j) { return 0.5 * (A[i][j] + A[j][i]); };
        for (int a = 0; a < k; ++a) {
            int ia = br_indices[a + 1];
            for (int b = 0; b <= a; ++b) {
                int ib = br_indices[b + 1];
                // neg_m = -(S[ia][ib] - S[ia][r] - S[r][ib] + S[r][r])
                double val = -(sym(ia, ib) - sym(ia, r) - sym(r, ib) + sym(r, r));
                for (int c = 0; c < b; ++c) val -= L[a][c] * L[b][c];
                if (a == b) {
                    if (val <= tol) return false;
                    L[a][a] = std::sqrt(val);
                } else {
                    L[a][b] = val / L[b][b];
                }
            }
        }
    }
    return true;
}

/// Polynomial-time O(n^2 * sum_w) exact Shapley-Shubik & Banzhaf Power Indices
/// for a Weighted Voting Game `[quota; w_0, w_1, ..., w_{n-1}]`.
struct VotingPowerIndices {
    std::vector<double> shapley_shubik;
    std::vector<double> banzhaf; // normalized Banzhaf summing to 1.0
};

inline VotingPowerIndices weighted_voting_power_indices(int quota, const std::vector<int> &weights) {
    int n = static_cast<int>(weights.size());
    assert(n > 0 && quota >= 1);
    int tot_w = std::ranges::fold_left(weights, 0, std::plus<>{});
    int max_w = std::min(quota - 1, tot_w);

    std::vector<double> fact(n + 1, 1.0); for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;

    std::vector<double> ss(n, 0.0), bz_raw(n, 0.0);
    for (int skip = 0; skip < n; ++skip) {
        int wi = weights[skip];
        // dp[c][w] = count of subsets of N \ {skip} with size c and weight sum w (w < quota)
        std::vector<std::vector<double>> dp(n, std::vector<double>(max_w + 1, 0.0));
        dp[0][0] = 1.0;
        for (int idx = 0; idx < n; ++idx) if (idx != skip) {
            int wv = weights[idx];
            if (wv > max_w) continue;
            for (int c = n - 1; c >= 1; --c) {
                for (int w = max_w; w >= wv; --w) dp[c][w] += dp[c - 1][w - wv];
            }
        }
        for (int c = 0; c <= n - 1; ++c) {
            double coef = fact[c] * fact[n - 1 - c] / fact[n];
            int lo_w = std::max(0, quota - wi);
            for (int w = lo_w; w <= max_w; ++w) {
                ss[skip] += dp[c][w] * coef;
                bz_raw[skip] += dp[c][w];
            }
        }
    }
    double bz_sum = std::ranges::fold_left(bz_raw, 0.0, std::plus<>{});
    std::vector<double> bz(n, 0.0);
    if (bz_sum > 0.0) for (int i = 0; i < n; ++i) bz[i] = bz_raw[i] / bz_sum;
    return {std::move(ss), std::move(bz)};
}

/// Top Trading Cycles (Shapley & Scarf 1974): finds the unique Core allocation
/// for house-exchange markets where agent `i` initially owns house `i` and ranks
/// `0..n-1` by strict preference order `prefs[i]`. Returns `assign[i] = house`.
inline std::vector<int> top_trading_cycles(const std::vector<std::vector<int>> &prefs) {
    int n = static_cast<int>(prefs.size());
    std::vector<int> ptr(n, 0), owner_alive(n, 1), house_alive(n, 1), assign(n, -1);
    int rem = n;
    while (rem > 0) {
        std::vector<int> next_agent(n, -1);
        for (int i = 0; i < n; ++i) if (owner_alive[i]) {
            while (!house_alive[prefs[i][ptr[i]]]) ++ptr[i];
            next_agent[i] = prefs[i][ptr[i]];
        }
        std::vector<int> state(n, 0); // 0=unvis, 1=stack, 2=done
        for (int start = 0; start < n; ++start) if (owner_alive[start] && state[start] == 0) {
            int u = start;
            std::vector<int> path;
            while (state[u] == 0) {
                state[u] = 1;
                path.push_back(u);
                u = next_agent[u];
            }
            if (state[u] == 1) {
                auto it = std::ranges::find(path, u);
                for (auto cur = it; cur != path.end(); ++cur) {
                    int agent = *cur;
                    assign[agent] = next_agent[agent];
                    owner_alive[agent] = 0;
                    house_alive[assign[agent]] = 0;
                    --rem;
                }
            }
            for (int x : path) state[x] = 2;
        }
    }
    return assign;
}

/// Gale-Shapley Deferred Acceptance Stable Matching (proposer-optimal).
inline std::vector<int> gale_shapley_stable_matching(
    const std::vector<std::vector<int>> &proposer_prefs,
    const std::vector<std::vector<int>> &receiver_prefs) {
    int n = static_cast<int>(proposer_prefs.size());
    std::vector<std::vector<int>> rank(n, std::vector<int>(n, n));
    for (int r = 0; r < n; ++r) {
        for (int idx = 0; idx < n; ++idx) rank[r][receiver_prefs[r][idx]] = idx;
    }
    std::vector<int> prop_ptr(n, 0), match_r(n, -1), match_p(n, -1);
    std::queue<int> free_p;
    for (int p = 0; p < n; ++p) free_p.push(p);
    while (!free_p.empty()) {
        int p = free_p.front();
        free_p.pop();
        int r = proposer_prefs[p][prop_ptr[p]++];
        if (match_r[r] == -1) {
            match_r[r] = p;
            match_p[p] = r;
        } else if (rank[r][p] < rank[r][match_r[r]]) {
            int old_p = match_r[r];
            match_p[old_p] = -1;
            free_p.push(old_p);
            match_r[r] = p;
            match_p[p] = r;
        } else {
            free_p.push(p);
        }
    }
    return match_p;
}

// -----------------------------------------------------------------------------
// 5. Richman Bidding Games, Penney's Game & Conway's Soldiers
// -----------------------------------------------------------------------------

/// Richman Combinatorial Bidding Game on an arbitrary directed graph:
/// Left wants to reach `TARGET_L` (Richman value 0); Right wants to reach `TARGET_R`
/// (value 1). Players hold budgets totaling 1 and bid each turn for the right to move
/// (or on a partizan graph `L_adj, R_adj`): R(u) = (min_{v in L(u)} R(v) + max_{w in R(u)} R(w)) / 2.
struct RichmanBiddingGame {
    enum class Term { NONE, LEFT_WIN, RIGHT_WIN };
    int n = 0;
    std::vector<Term> term;
    std::vector<std::vector<int>> L_adj, R_adj;

    explicit RichmanBiddingGame(int n_) : n(n_), term(n_, Term::NONE), L_adj(n_), R_adj(n_) {}

    void set_terminal(int u, bool left_wins) {
        term[u] = left_wins ? Term::LEFT_WIN : Term::RIGHT_WIN;
    }

    void add_edge_both(int u, int v) {
        L_adj[u].push_back(v);
        R_adj[u].push_back(v);
    }

    void add_partizan_edge(int u, int v, bool is_left) {
        if (is_left) L_adj[u].push_back(v);
        else R_adj[u].push_back(v);
    }

    std::vector<double> solve(int max_iter = 2000, double tol = 1e-11) const {
        std::vector<double> r(n, 0.5);
        for (int u = 0; u < n; ++u) {
            if (term[u] == Term::LEFT_WIN) r[u] = 0.0;
            else if (term[u] == Term::RIGHT_WIN) r[u] = 1.0;
        }
        for (int it = 0; it < max_iter; ++it) {
            double max_diff = 0.0;
            std::vector<double> nr = r;
            for (int u = 0; u < n; ++u) if (term[u] == Term::NONE) {
                double mn = L_adj[u].empty() ? 1.0 : 1e9;
                for (int v : L_adj[u]) mn = std::min(mn, r[v]);
                double mx = R_adj[u].empty() ? 0.0 : -1e9;
                for (int v : R_adj[u]) mx = std::max(mx, r[v]);
                double val = 0.5 * (mn + mx);
                max_diff = std::max(max_diff, std::abs(val - r[u]));
                nr[u] = val;
            }
            r.swap(nr);
            if (max_diff < tol) break;
        }
        return r;
    }
};

/// Conway-Li Leading-Number Algorithm for Penney's Ante coin-tossing game:
/// Computes exact probability that sequence `B` appears strictly before sequence `A`
/// (fair coin tosses, equal or unequal lengths, assuming neither is a substring of the other).
inline double penney_win_prob(const std::string &A, const std::string &B) {
    assert(!A.empty() && !B.empty() && A != B);
    if (B.find(A) != std::string::npos) return 0.0;
    if (A.find(B) != std::string::npos) return 1.0;
    auto corr = [](const std::string &X, const std::string &Y) -> double {
        double sum = 0.0;
        int lx = static_cast<int>(X.size()), ly = static_cast<int>(Y.size());
        int lim = std::min(lx, ly);
        for (int m = 1; m <= lim; ++m) if (X.compare(lx - m, m, Y, 0, m) == 0) sum += std::ldexp(1.0, m);
        return sum;
    };
    double cAA = corr(A, A), cBB = corr(B, B);
    double cAB = corr(A, B), cBA = corr(B, A);
    return (cAA - cAB) / (cAA + cBB - cAB - cBA);
}

/// Optimal O(L) non-transitive Penney's Ante counter-string against opponent `A` (`|A| >= 3`):
/// returns `(A[1] flipped) + A[0 .. L-2]`, guaranteeing P(counter > A) >= 2/3 (3/4 or 7/8 for L=3).
inline std::string penney_optimal_counter(const std::string &A) {
    assert(A.size() >= 3);
    char flip = (A[1] == 'H') ? 'T' : 'H';
    return std::string(1, flip) + A.substr(0, A.size() - 1);
}

/// Conway's Soldiers potential certificate: for pegs jumping orthogonally over adjacent
/// pegs onto cells at Manhattan distance `d = |x| + max(0, y - target_row)` from target
/// `(0, target_row)`, returns exact golden-ratio potential sum_{pegs} phi^{-d} (`phi = (1+sqrt(5))/2`),
/// where total <= 1 proves `target_row >= 5` can NEVER be reached in finite steps!
inline double conway_soldiers_potential(const std::vector<std::pair<int, int>> &pegs, int target_row = 5) {
    const double phi_inv = (std::sqrt(5.0) - 1.0) * 0.5;
    double tot = 0.0;
    for (auto [x, y] : pegs) {
        int dy = std::max(0, target_row - y);
        int dx = std::abs(x);
        tot += std::pow(phi_inv, dx + dy);
    }
    return tot;
}

} // namespace cp
