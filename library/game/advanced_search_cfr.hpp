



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



#include <algorithm>
#include <cassert>
#include <cmath>
#include <functional>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

namespace detail_slr {

using cp::solve_square_linear;

// Evaluates exact minimax gap max_i (Aq)_i - min_j (p^T A)_j around value V.
inline bool verify_zero_sum_solution(const std::vector<std::vector<double>> &A,
                                     double V,
                                     const std::vector<double> &p,
                                     const std::vector<double> &q,
                                     double tol = 1e-7) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    for (int j = 0; j < n; ++j) {
        double col_v = 0.0;
        for (int i = 0; i < m; ++i) col_v += p[i] * A[i][j];
        if (col_v + tol < V) return false;
    }
    for (int i = 0; i < m; ++i) {
        double row_v = 0.0;
        for (int j = 0; j < n; ++j) row_v += A[i][j] * q[j];
        if (row_v - tol > V) return false;
    }
    return true;
}

} // namespace detail_slr

// -----------------------------------------------------------------------------
// 1. Sequence Form Solver for Zero-Sum Extensive-Form Games with Perfect Recall
//    (Koller-Megiddo-von Stengel Sequence Form / Ferguson Part II.5.8)
// -----------------------------------------------------------------------------

/// Return type for SequenceFormGame::solve: game value and behavioral strategies
/// indexed by [info_set][action] for Player 1 and Player 2.
struct SequenceFormSolution {
    double value = 0.0;
    std::vector<std::vector<double>> behavioral_p1;
    std::vector<std::vector<double>> behavioral_p2;
};

/// Polynomial-size LP solver for two-player zero-sum extensive-form games with
/// Perfect Recall. Builds realization-plan constraints E x = e, F y = f and
/// sequence payoff matrix A_seq, then solves the primal-dual LP via Two-Phase
/// Simplex (hybrid Dantzig + Bland anti-cycling) to recover both players'
/// behavioral strategies in a single solve.
struct SequenceFormGame {
    enum class NodeType { TERMINAL, CHANCE, PLAYER1, PLAYER2 };

    struct Edge {
        int action_idx = 0;
        int to = -1;
        double prob = 1.0;
    };

    struct Node {
        NodeType type = NodeType::TERMINAL;
        int info_set = -1;
        double payoff = 0.0;
        std::vector<Edge> children;
    };

    struct SequenceFormData {
        int m1 = 1, m2 = 1; // number of sequences (including empty seq 0)
        int r1 = 1, r2 = 1; // number of realization-plan constraints
        std::vector<std::vector<double>> E, F, A_seq;
        std::vector<double> e, f;
        std::vector<int> p1_infoset_order, p2_infoset_order;
        std::vector<int> p1_parent_seq, p2_parent_seq;
        std::vector<int> p1_seq_base, p2_seq_base;
    };

    std::vector<Node> nodes;
    std::vector<int> p1_choices;
    std::vector<int> p2_choices;

    /// Adds a terminal leaf node with payoff to Player 1 (Player 2 gets -payoff).
    int add_terminal(double payoff) {
        int id = static_cast<int>(nodes.size());
        nodes.push_back({NodeType::TERMINAL, -1, payoff, {}});
        return id;
    }

    /// Adds a chance node given {probability, child_node_id} branches.
    int add_chance(std::vector<std::pair<double, int>> branches) {
        assert(!branches.empty());
        int id = static_cast<int>(nodes.size());
        Node nd{NodeType::CHANCE, -1, 0.0, {}};
        nd.children.reserve(branches.size());
        for (int i = 0; i < static_cast<int>(branches.size()); ++i) {
            nd.children.push_back({i, branches[i].second, branches[i].first});
        }
        nodes.push_back(std::move(nd));
        return id;
    }

    /// Adds a decision node for Player 1 (is_p1=true) or Player 2 (is_p1=false)
    /// belonging to `info_set` with ordered child nodes corresponding to actions.
    int add_decision(bool is_p1, int info_set, std::vector<int> child_ids) {
        assert(info_set >= 0 && !child_ids.empty());
        auto &choices = is_p1 ? p1_choices : p2_choices;
        if (info_set >= static_cast<int>(choices.size())) choices.resize(info_set + 1, 0);
        if (choices[info_set] != 0) assert(choices[info_set] == static_cast<int>(child_ids.size()));
        choices[info_set] = static_cast<int>(child_ids.size());

        int id = static_cast<int>(nodes.size());
        Node nd{is_p1 ? NodeType::PLAYER1 : NodeType::PLAYER2, info_set, 0.0, {}};
        nd.children.reserve(child_ids.size());
        for (int a = 0; a < static_cast<int>(child_ids.size()); ++a) {
            nd.children.push_back({a, child_ids[a], 1.0});
        }
        nodes.push_back(std::move(nd));
        return id;
    }

    /// Builds E, e, F, f, and A_seq from `root`, verifying Perfect Recall.
    SequenceFormData build_sequence_form(int root) const {
        assert(root >= 0 && root < static_cast<int>(nodes.size()));
        SequenceFormData sf;
        sf.p1_parent_seq.assign(p1_choices.size(), -1);
        sf.p2_parent_seq.assign(p2_choices.size(), -1);
        sf.p1_seq_base.assign(p1_choices.size(), -1);
        sf.p2_seq_base.assign(p2_choices.size(), -1);

        struct LeafAccum {
            int s1, s2;
            double w;
        };
        std::vector<LeafAccum> leaves;

        auto dfs = [&](this auto &&self, int u, int s1, int s2, double cprob) -> void {
            const auto &nd = nodes[u];
            if (nd.type == NodeType::TERMINAL) {
                leaves.push_back({s1, s2, cprob * nd.payoff});
                return;
            }
            if (nd.type == NodeType::CHANCE) {
                for (const auto &edge : nd.children) self(edge.to, s1, s2, cprob * edge.prob);
                return;
            }
            if (nd.type == NodeType::PLAYER1) {
                int h = nd.info_set;
                if (sf.p1_seq_base[h] == -1) {
                    sf.p1_parent_seq[h] = s1;
                    sf.p1_seq_base[h] = sf.m1;
                    sf.m1 += static_cast<int>(nd.children.size());
                    sf.p1_infoset_order.push_back(h);
                } else {
                    assert(sf.p1_parent_seq[h] == s1 && "Player 1 violates Perfect Recall");
                    assert(static_cast<int>(nd.children.size()) == p1_choices[h]);
                }
                for (int a = 0; a < static_cast<int>(nd.children.size()); ++a) {
                    self(nd.children[a].to, sf.p1_seq_base[h] + a, s2, cprob);
                }
            } else {
                int h = nd.info_set;
                if (sf.p2_seq_base[h] == -1) {
                    sf.p2_parent_seq[h] = s2;
                    sf.p2_seq_base[h] = sf.m2;
                    sf.m2 += static_cast<int>(nd.children.size());
                    sf.p2_infoset_order.push_back(h);
                } else {
                    assert(sf.p2_parent_seq[h] == s2 && "Player 2 violates Perfect Recall");
                    assert(static_cast<int>(nd.children.size()) == p2_choices[h]);
                }
                for (int b = 0; b < static_cast<int>(nd.children.size()); ++b) {
                    self(nd.children[b].to, s1, sf.p2_seq_base[h] + b, cprob);
                }
            }
        };

        dfs(root, 0, 0, 1.0);

        sf.r1 = 1 + static_cast<int>(sf.p1_infoset_order.size());
        sf.r2 = 1 + static_cast<int>(sf.p2_infoset_order.size());
        sf.E.assign(sf.r1, std::vector<double>(sf.m1, 0.0));
        sf.F.assign(sf.r2, std::vector<double>(sf.m2, 0.0));
        sf.e.assign(sf.r1, 0.0);
        sf.f.assign(sf.r2, 0.0);

        sf.E[0][0] = 1.0;
        sf.e[0] = 1.0;
        for (int idx = 0; idx < static_cast<int>(sf.p1_infoset_order.size()); ++idx) {
            int h = sf.p1_infoset_order[idx];
            sf.E[idx + 1][sf.p1_parent_seq[h]] = -1.0;
            for (int a = 0; a < p1_choices[h]; ++a) sf.E[idx + 1][sf.p1_seq_base[h] + a] = 1.0;
        }

        sf.F[0][0] = 1.0;
        sf.f[0] = 1.0;
        for (int idx = 0; idx < static_cast<int>(sf.p2_infoset_order.size()); ++idx) {
            int h = sf.p2_infoset_order[idx];
            sf.F[idx + 1][sf.p2_parent_seq[h]] = -1.0;
            for (int b = 0; b < p2_choices[h]; ++b) sf.F[idx + 1][sf.p2_seq_base[h] + b] = 1.0;
        }

        sf.A_seq.assign(sf.m1, std::vector<double>(sf.m2, 0.0));
        for (const auto &lf : leaves) sf.A_seq[lf.s1][lf.s2] += lf.w;
        return sf;
    }

    /// Solves the zero-sum extensive-form game rooted at `root` using Two-Phase
    /// Simplex on the Sequence Form LP:
    ///   min (-q_0)  s.t.  E x = e,  -A_seq^T x + F^T (q^+ - q^-) + s = 0,  x,q+,q-,s >= 0.
    /// Optimal realization plan x* is read from primal basic vars; optimal y* is
    /// read directly from the dual shadow prices (reduced costs of slack s).
    SequenceFormSolution solve(int root = 0) const {
        SequenceFormData sf = build_sequence_form(root);
        const int M1 = sf.m1, M2 = sf.m2, R1 = sf.r1, R2 = sf.r2;
        const int R = R1 + M2;

        // Column offsets: [x (M1)] [q+ (R2)] [q- (R2)] [s (M2)] [art (R1)] [rhs (1)]
        const int col_x = 0;
        const int col_qp = M1;
        const int col_qm = M1 + R2;
        const int col_s = M1 + 2 * R2;
        const int col_art = M1 + 2 * R2 + M2;
        const int rhs_col = col_art + R1;

        std::vector<std::vector<double>> tab(R + 1, std::vector<double>(rhs_col + 1, 0.0));

        // Top R1 rows: E x + art = e
        for (int i = 0; i < R1; ++i) {
            for (int j = 0; j < M1; ++j) tab[i][col_x + j] = sf.E[i][j];
            tab[i][col_art + i] = 1.0;
            tab[i][rhs_col] = sf.e[i];
        }

        // Bottom M2 rows: -A_seq^T x + F^T q+ - F^T q- + s = 0
        for (int i = 0; i < M2; ++i) {
            int row = R1 + i;
            for (int j = 0; j < M1; ++j) tab[row][col_x + j] = -sf.A_seq[j][i];
            for (int k = 0; k < R2; ++k) {
                tab[row][col_qp + k] = sf.F[k][i];
                tab[row][col_qm + k] = -sf.F[k][i];
            }
            tab[row][col_s + i] = 1.0;
            tab[row][rhs_col] = 0.0;
        }

        std::vector<int> basis(R); for (int i = 0; i < R1; ++i) basis[i] = col_art + i;
        for (int i = 0; i < M2; ++i) basis[R1 + i] = col_s + i;

        // Phase I: minimize sum of artificial variables on rows 0..R1-1
        for (int i = 0; i < R1; ++i) tab[R][col_art + i] = 1.0;
        for (int i = 0; i < R1; ++i) {
            for (int j = 0; j <= rhs_col; ++j) tab[R][j] -= tab[i][j];
        }
        assert(TwoPhaseSimplex::run_simplex(tab, basis, rhs_col) && "SequenceFormGame LP unbounded");
        assert(std::abs(tab[R][rhs_col]) < 1e-5 && "SequenceFormGame Phase I infeasible");

        TwoPhaseSimplex::drive_out_artificial(tab, basis, col_art);

        // Phase II: minimize -q_0 = -q_0^+ + q_0^- (so tab[R][rhs_col] = max q_0 = V)
        std::vector<double> cost(col_art, 0.0);
        cost[col_qp] = -1.0;
        cost[col_qm] = 1.0;
        TwoPhaseSimplex::set_objective(tab, basis, cost, col_art);
        assert(TwoPhaseSimplex::run_simplex(tab, basis, col_art) && "SequenceFormGame Phase II unbounded");

        std::vector<double> x(M1, 0.0), y(M2, 0.0);
        for (int i = 0; i < R; ++i) if (basis[i] < M1) x[basis[i]] = std::max(0.0, tab[i][rhs_col]);
        for (int k = 0; k < M2; ++k) y[k] = std::max(0.0, tab[R][col_s + k]);

        auto recover_behavioral = [&](const std::vector<int> &choices,
                                      const std::vector<int> &seq_base,
                                      const std::vector<int> &parent_seq,
                                      const std::vector<double> &real) {
            std::vector<std::vector<double>> beh(choices.size());
            for (int h = 0; h < static_cast<int>(choices.size()); ++h) {
                int k = choices[h];
                if (k <= 0) continue;
                beh[h].assign(k, 1.0 / k);
                if (seq_base[h] != -1) {
                    double p_mass = real[parent_seq[h]];
                    if (p_mass > 1e-11) {
                        double s = 0.0;
                        for (int a = 0; a < k; ++a) {
                            beh[h][a] = real[seq_base[h] + a] / p_mass;
                            s += beh[h][a];
                        }
                        if (s > 1e-12) for (double &v : beh[h]) v /= s;
                    }
                }
            }
            return beh;
        };

        SequenceFormSolution sol;
        sol.value = tab[R][rhs_col];
        sol.behavioral_p1 = recover_behavioral(p1_choices, sf.p1_seq_base, sf.p1_parent_seq, x);
        sol.behavioral_p2 = recover_behavioral(p2_choices, sf.p2_seq_base, sf.p2_parent_seq, y);
        return sol;
    }
};

// -----------------------------------------------------------------------------
// 2. Lemke-Howson Complementary Pivot Algorithm for General m x n Bimatrix Games
// -----------------------------------------------------------------------------

/// Computes at least one mixed-strategy Nash equilibrium for a general m x n
/// bimatrix game (A, B) via the Lemke-Howson complementary pivot algorithm on
/// best-response polytopes P and Q with lexicographic perturbation tie-breaking
/// and automatic restarts across dropped labels 0..m+n-1.
inline NashEquilibrium lemke_howson_nash(const std::vector<std::vector<double>> &A,
                                         const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size());
    assert(m > 0);
    int n = static_cast<int>(A[0].size());
    assert(n > 0 && static_cast<int>(B.size()) == m && static_cast<int>(B[0].size()) == n);

    if (m == 1 && n == 1) return {{1.0}, {1.0}, A[0][0], B[0][0]};

    // Shift and scale A, B into [1.0, 2.0] (positive affine transform preserves NE)
    double min_A = A[0][0], max_A = A[0][0];
    double min_B = B[0][0], max_B = B[0][0];
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            min_A = std::min(min_A, A[i][j]);
            max_A = std::max(max_A, A[i][j]);
            min_B = std::min(min_B, B[i][j]);
            max_B = std::max(max_B, B[i][j]);
        }
    }
    double scale_A = std::max(1.0, max_A - min_A);
    double scale_B = std::max(1.0, max_B - min_B);
    std::vector<std::vector<double>> Ap(m, std::vector<double>(n));
    std::vector<std::vector<double>> Bp(m, std::vector<double>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            Ap[i][j] = 1.0 + (A[i][j] - min_A) / scale_A;
            Bp[i][j] = 1.0 + (B[i][j] - min_B) / scale_B;
        }
    }

    const int L = m + n;
    const int rhs_col = L;

    auto eval_regret = [&](const std::vector<double> &p, const std::vector<double> &q,
                           double &u1, double &u2) -> double {
        u1 = 0.0;
        u2 = 0.0;
        std::vector<double> Aq(m, 0.0), pB(n, 0.0);
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                Aq[i] += A[i][j] * q[j];
                pB[j] += p[i] * B[i][j];
                u1 += p[i] * A[i][j] * q[j];
                u2 += p[i] * B[i][j] * q[j];
            }
        }
        double best1 = std::ranges::max(Aq);
        double best2 = std::ranges::max(pB);
        return std::max(best1 - u1, best2 - u2);
    };

    auto lex_pivot = [&](std::vector<std::vector<double>> &T,
                         std::vector<int> &basis,
                         int n_rows,
                         int slack_start,
                         int enter_col) -> int {
        int best_r = -1;
        for (double thresh : {1e-10, 1e-12}) {
            for (int r = 0; r < n_rows; ++r) if (T[r][enter_col] > thresh) {
                if (best_r == -1) {
                    best_r = r;
                    continue;
                }
                double inv_r = 1.0 / T[r][enter_col];
                double inv_b = 1.0 / T[best_r][enter_col];
                bool r_smaller = false;
                bool decided = false;

                auto check_col = [&](int c) {
                    double vr = T[r][c] * inv_r;
                    double vb = T[best_r][c] * inv_b;
                    double tol = 1e-11 * std::max(1.0, std::max(std::abs(vr), std::abs(vb)));
                    if (std::abs(vr - vb) > tol) {
                        r_smaller = (vr < vb);
                        decided = true;
                    }
                };

                check_col(rhs_col);
                for (int k = 0; k < n_rows && !decided; ++k) check_col(slack_start + k);
                if (!decided) r_smaller = (basis[r] < basis[best_r]);
                if (r_smaller) best_r = r;
            }
            if (best_r != -1) break;
        }
        if (best_r == -1) return -1;

        double inv = 1.0 / T[best_r][enter_col];
        for (int c = 0; c <= rhs_col; ++c) T[best_r][c] *= inv;
        T[best_r][enter_col] = 1.0;
        for (int r = 0; r < n_rows; ++r) if (r != best_r && std::abs(T[r][enter_col]) > 1e-15) {
            double f = T[r][enter_col];
            for (int c = 0; c <= rhs_col; ++c) T[r][c] -= f * T[best_r][c];
            T[r][enter_col] = 0.0;
        }
        int leaving = basis[best_r];
        basis[best_r] = enter_col;
        return leaving;
    };

    NashEquilibrium best_sol;
    double best_regret = std::numeric_limits<double>::infinity();

    for (int k0 = 0; k0 < L; ++k0) {
        // Tableau TP for P = {x >= 0, Bp^T x + s = 1}: n rows, labels x (0..m-1), s (m..m+n-1)
        std::vector<std::vector<double>> TP(n, std::vector<double>(rhs_col + 1, 0.0));
        std::vector<int> basis_P(n);
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < m; ++i) TP[j][i] = Bp[i][j];
            TP[j][m + j] = 1.0;
            TP[j][rhs_col] = 1.0;
            basis_P[j] = m + j;
        }

        // Tableau TQ for Q = {y >= 0, r + Ap y = 1}: m rows, labels r (0..m-1), y (m..m+n-1)
        std::vector<std::vector<double>> TQ(m, std::vector<double>(rhs_col + 1, 0.0));
        std::vector<int> basis_Q(m);
        for (int i = 0; i < m; ++i) {
            TQ[i][i] = 1.0;
            for (int j = 0; j < n; ++j) TQ[i][m + j] = Ap[i][j];
            TQ[i][rhs_col] = 1.0;
            basis_Q[i] = i;
        }

        bool in_P = (k0 < m);
        int enter = k0;
        bool ok = false;
        const int max_pivots = 50000;
        for (int step = 0; step < max_pivots; ++step) {
            int leave = in_P ? lex_pivot(TP, basis_P, n, m, enter)
                             : lex_pivot(TQ, basis_Q, m, 0, enter);
            if (leave < 0) break;
            if (leave == k0) {
                ok = true;
                break;
            }
            enter = leave;
            in_P = !in_P;
        }
        if (!ok) continue;

        std::vector<double> p(m, 0.0), q(n, 0.0);
        double sx = 0.0, sy = 0.0;
        for (int r = 0; r < n; ++r) if (basis_P[r] < m) {
            double val = std::max(0.0, TP[r][rhs_col]);
            p[basis_P[r]] = val;
            sx += val;
        }
        for (int r = 0; r < m; ++r) if (basis_Q[r] >= m) {
            double val = std::max(0.0, TQ[r][rhs_col]);
            q[basis_Q[r] - m] = val;
            sy += val;
        }
        if (sx <= 1e-10 || sy <= 1e-10) continue;
        for (double &v : p) v /= sx;
        for (double &v : q) v /= sy;

        double u1 = 0.0, u2 = 0.0;
        double reg = eval_regret(p, q, u1, u2);
        if (reg < best_regret) {
            best_regret = reg;
            best_sol = {std::move(p), std::move(q), u1, u2};
        }
        if (best_regret < 1e-8) return best_sol;
    }

    if (std::isfinite(best_regret)) return best_sol;
    // Last-resort degenerate fallback if all entries are ill-conditioned
    auto ms = solve_matrix_game_full(A);
    double u1 = 0.0, u2 = 0.0;
    eval_regret(ms.p, ms.q, u1, u2);
    return {ms.p, ms.q, u1, u2};
}

// -----------------------------------------------------------------------------
// 3. Closed-Form & Group-Symmetry Matrix Game Helpers (Ferguson II.2.5 & II.3)
// -----------------------------------------------------------------------------

/// Exact closed-form solver for non-singular completely-mixed square matrix games:
///   V = 1 / (1^T A^-1 1),  p^T = V * 1^T A^-1,  q = V * A^-1 1.
/// Falls back to `solve_matrix_game_full(A)` if A is non-square, singular,
/// 1^T A^-1 1 == 0, or any boundary constraint (p >= 0, q >= 0) is violated.
inline MatrixGameSolution solve_nonsingular_matrix_game(
    const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    assert(m > 0);
    int n = static_cast<int>(A[0].size());
    assert(n > 0);
    if (m != n) return solve_matrix_game_full(A);

    std::vector<double> ones(n, 1.0);
    auto [ok_q, x] = detail_slr::solve_square_linear(A, ones);
    if (!ok_q) return solve_matrix_game_full(A);

    std::vector<std::vector<double>> AT(n, std::vector<double>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) AT[j][i] = A[i][j];
    auto [ok_p, y] = detail_slr::solve_square_linear(AT, ones);
    if (!ok_p) return solve_matrix_game_full(A);

    double sum_x = 0.0;
    for (double xi : x) sum_x += xi;
    if (std::abs(sum_x) <= 1e-11) return solve_matrix_game_full(A);

    double V = 1.0 / sum_x;
    std::vector<double> p(n), q(n);
    for (int i = 0; i < n; ++i) {
        p[i] = V * y[i];
        q[i] = V * x[i];
        if (p[i] < -1e-10 || q[i] < -1e-10) return solve_matrix_game_full(A);
        p[i] = std::max(0.0, p[i]);
        q[i] = std::max(0.0, q[i]);
    }
    double sp = std::ranges::fold_left(p, 0.0, std::plus<>{});
    double sq = std::ranges::fold_left(q, 0.0, std::plus<>{});
    if (sp <= 1e-12 || sq <= 1e-12) return solve_matrix_game_full(A);
    for (double &v : p) v /= sp;
    for (double &v : q) v /= sq;

    if (!detail_slr::verify_zero_sum_solution(A, V, p, q, 1e-7)) return solve_matrix_game_full(A);
    return {V, std::move(p), std::move(q)};
}

/// O(n) exact closed-form solver for diagonal matrix games A = diag(d_0..d_{n-1})
/// (Ferguson Part II.2.5):
/// - If any d_k == 0: saddle value 0 with p = e_k, q = e_k.
/// - If d_i > 0 and d_j < 0: saddle value 0 at (i, j) with p = e_i, q = e_j.
/// - If all d_i > 0 or all d_i < 0: V = 1 / sum(1 / d_i), p_i = q_i = V / d_i.
inline MatrixGameSolution solve_diagonal_matrix_game(const std::vector<double> &diag) {
    int n = static_cast<int>(diag.size());
    assert(n > 0);
    int pos_idx = -1, neg_idx = -1;
    for (int i = 0; i < n; ++i) {
        if (std::abs(diag[i]) <= 1e-14) {
            MatrixGameSolution sol;
            sol.value = 0.0;
            sol.p.assign(n, 0.0);
            sol.q.assign(n, 0.0);
            sol.p[i] = 1.0;
            sol.q[i] = 1.0;
            return sol;
        }
        if (diag[i] > 0.0 && pos_idx == -1) pos_idx = i;
        if (diag[i] < 0.0 && neg_idx == -1) neg_idx = i;
    }
    if (pos_idx != -1 && neg_idx != -1) {
        MatrixGameSolution sol;
        sol.value = 0.0;
        sol.p.assign(n, 0.0);
        sol.q.assign(n, 0.0);
        sol.p[pos_idx] = 1.0;
        sol.q[neg_idx] = 1.0;
        return sol;
    }

    double inv_sum = 0.0;
    for (double d : diag) inv_sum += 1.0 / d;
    double V = 1.0 / inv_sum;
    std::vector<double> strat(n);
    double s = 0.0;
    for (int i = 0; i < n; ++i) {
        strat[i] = std::max(0.0, V / diag[i]);
        s += strat[i];
    }
    if (s > 0.0) for (double &v : strat) v /= s;
    return {V, strat, strat};
}

/// O(n^2) forward/back-substitution solver for upper or lower triangular matrix
/// games when completely mixed; falls back to `solve_matrix_game_full(A)` if
/// non-triangular, singular on diagonal, or boundary-constrained.
inline MatrixGameSolution solve_triangular_game(const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    assert(m > 0);
    int n = static_cast<int>(A[0].size());
    assert(n > 0);
    if (m != n) return solve_matrix_game_full(A);

    bool upper = true, lower = true;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i > j && std::abs(A[i][j]) > 1e-12) upper = false;
            if (i < j && std::abs(A[i][j]) > 1e-12) lower = false;
        }
        if (std::abs(A[i][i]) <= 1e-11) return solve_matrix_game_full(A);
    }
    if (!upper && !lower) return solve_nonsingular_matrix_game(A);

    std::vector<double> x(n, 0.0), y(n, 0.0);
    if (upper) {
        // Solve A x = 1 (back) and A^T y = 1 (forward)
        for (int i = n - 1; i >= 0; --i) {
            double rhs = 1.0;
            for (int j = i + 1; j < n; ++j) rhs -= A[i][j] * x[j];
            x[i] = rhs / A[i][i];
        }
        for (int j = 0; j < n; ++j) {
            double rhs = 1.0;
            for (int i = 0; i < j; ++i) rhs -= A[i][j] * y[i];
            y[j] = rhs / A[j][j];
        }
    } else {
        // Solve A x = 1 (forward) and A^T y = 1 (back)
        for (int i = 0; i < n; ++i) {
            double rhs = 1.0;
            for (int j = 0; j < i; ++j) rhs -= A[i][j] * x[j];
            x[i] = rhs / A[i][i];
        }
        for (int j = n - 1; j >= 0; --j) {
            double rhs = 1.0;
            for (int i = j + 1; i < n; ++i) rhs -= A[i][j] * y[i];
            y[j] = rhs / A[j][j];
        }
    }

    double sum_x = std::ranges::fold_left(x, 0.0, std::plus<>{});
    if (std::abs(sum_x) <= 1e-11) return solve_matrix_game_full(A);
    double V = 1.0 / sum_x;

    std::vector<double> p(n), q(n);
    for (int i = 0; i < n; ++i) {
        p[i] = V * y[i];
        q[i] = V * x[i];
        if (p[i] < -1e-10 || q[i] < -1e-10) return solve_matrix_game_full(A);
        p[i] = std::max(0.0, p[i]);
        q[i] = std::max(0.0, q[i]);
    }
    double sp = std::ranges::fold_left(p, 0.0, std::plus<>{});
    double sq = std::ranges::fold_left(q, 0.0, std::plus<>{});
    for (double &v : p) v /= sp;
    for (double &v : q) v /= sq;

    if (!detail_slr::verify_zero_sum_solution(A, V, p, q, 1e-7)) return solve_matrix_game_full(A);
    return {V, std::move(p), std::move(q)};
}

/// Ferguson Part II.3 Group Symmetry Reduction: collapses row orbits `p1_orbits`
/// and column orbits `p2_orbits` by uniform averaging over each orbit pair.
inline std::vector<std::vector<double>> reduce_by_symmetry_orbits(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<int>> &p1_orbits,
    const std::vector<std::vector<int>> &p2_orbits) {
    int m = static_cast<int>(A.size());
    assert(m > 0);
    int n = static_cast<int>(A[0].size());
    assert(n > 0 && !p1_orbits.empty() && !p2_orbits.empty());

    int k1 = static_cast<int>(p1_orbits.size());
    int k2 = static_cast<int>(p2_orbits.size());
    std::vector<std::vector<double>> A_red(k1, std::vector<double>(k2, 0.0));
    for (int u = 0; u < k1; ++u) {
        assert(!p1_orbits[u].empty());
        for (int v = 0; v < k2; ++v) {
            assert(!p2_orbits[v].empty());
            double sum = 0.0;
            for (int r : p1_orbits[u]) {
                assert(r >= 0 && r < m);
                for (int c : p2_orbits[v]) {
                    assert(c >= 0 && c < n);
                    sum += A[r][c];
                }
            }
            A_red[u][v] = sum / static_cast<double>(p1_orbits[u].size() * p2_orbits[v].size());
        }
    }
    return A_red;
}

/// Solves a group-symmetric matrix game via `reduce_by_symmetry_orbits` and
/// lifts the reduced equilibrium back to invariant strategies over A.
inline MatrixGameSolution solve_by_symmetry_orbits(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<int>> &p1_orbits,
    const std::vector<std::vector<int>> &p2_orbits) {
    auto A_red = reduce_by_symmetry_orbits(A, p1_orbits, p2_orbits);
    auto rsol = solve_matrix_game_full(A_red);
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    MatrixGameSolution sol;
    sol.value = rsol.value;
    sol.p.assign(m, 0.0);
    sol.q.assign(n, 0.0);
    for (int u = 0; u < static_cast<int>(p1_orbits.size()); ++u) {
        double w = rsol.p[u] / static_cast<double>(p1_orbits[u].size());
        for (int r : p1_orbits[u]) sol.p[r] += w;
    }
    for (int v = 0; v < static_cast<int>(p2_orbits.size()); ++v) {
        double w = rsol.q[v] / static_cast<double>(p2_orbits[v].size());
        for (int c : p2_orbits[v]) sol.q[c] += w;
    }
    return sol;
}

// -----------------------------------------------------------------------------
// 4. Everett Recursive Matrix Games (Ferguson Part II.6.3)
// -----------------------------------------------------------------------------

/// Return type for EverettRecursiveGame::solve: state values and stationary
/// eps-optimal mixed strategies per state for Player 1 and Player 2.
struct EverettSolution {
    std::vector<double> values;
    std::vector<std::vector<double>> eps_optimal_p;
    std::vector<std::vector<double>> eps_optimal_q;
};

/// Solves zero-stop / zero-immediate-reward Everett Recursive Matrix Games:
///   v_k = Val(M_k(v)),   M_k(v)_{ij} = r_{k,i,j} + sum_{s'} P_{k,i,j,s'} v_{s'}
/// where sum_{s'} P_{k,i,j,s'} <= 1 (no strict contraction required) and non-stopping
/// infinite plays yield 0. Uses Everett's positive-part / negative-part fixed-point
/// decomposition with monotone coordinate bisection & guarded policy-evaluation jumps
/// for exact values, plus Hoffman-Karp discounted homotopy for stationary eps-optimal
/// strategies verified against exact zero-stop absorbing MDP best responses.
struct EverettRecursiveGame {
    struct State {
        int m = 0, n = 0;
        std::vector<std::vector<double>> reward;
        std::vector<std::vector<std::vector<double>>> trans; // [i][j][next_state]
    };

    int n_states = 0;
    std::vector<State> states;

    explicit EverettRecursiveGame(int n_states_) : n_states(n_states_), states(n_states_) {
        assert(n_states > 0);
    }

    void set_state(int k,
                   std::vector<std::vector<double>> reward,
                   std::vector<std::vector<std::vector<double>>> trans) {
        assert(k >= 0 && k < n_states);
        int m = static_cast<int>(reward.size());
        assert(m > 0);
        int n = static_cast<int>(reward[0].size());
        assert(n > 0 && static_cast<int>(trans.size()) == m);
        for (int i = 0; i < m; ++i) {
            assert(static_cast<int>(reward[i].size()) == n);
            assert(static_cast<int>(trans[i].size()) == n);
            for (int j = 0; j < n; ++j) assert(static_cast<int>(trans[i][j].size()) == n_states);
        }
        states[k] = {m, n, std::move(reward), std::move(trans)};
    }

    EverettSolution solve(double eps = 1e-4, double tol = 1e-11, int max_iter = 400) const {
        assert(eps > 0.0 && tol > 0.0);
        double r_min = 0.0, r_max = 0.0;
        for (int k = 0; k < n_states; ++k) {
            const auto &st = states[k];
            assert(st.m > 0 && st.n > 0);
            for (int i = 0; i < st.m; ++i) {
                for (int j = 0; j < st.n; ++j) {
                    r_min = std::min(r_min, st.reward[i][j]);
                    r_max = std::max(r_max, st.reward[i][j]);
                }
            }
        }
        const double hi_bound = std::max(1.0, r_max * 2.0 + 10.0);
        const double lo_bound = std::min(-1.0, r_min * 2.0 - 10.0);

        auto eval_state = [&](int k, const std::vector<double> &v, double beta = 1.0) {
            const auto &st = states[k];
            std::vector<std::vector<double>> M(st.m, std::vector<double>(st.n));
            for (int i = 0; i < st.m; ++i) {
                for (int j = 0; j < st.n; ++j) {
                    double val = st.reward[i][j];
                    for (int s = 0; s < n_states; ++s) val += beta * st.trans[i][j][s] * v[s];
                    M[i][j] = val;
                }
            }
            return solve_matrix_game_full(M);
        };

        auto eval_T = [&](const std::vector<double> &v) {
            std::vector<double> out(n_states); for (int k = 0; k < n_states; ++k) out[k] = eval_state(k, v).value;
            return out;
        };

        auto add_vec = [&](const std::vector<double> &a, const std::vector<double> &b) {
            std::vector<double> c(n_states); for (int k = 0; k < n_states; ++k) c[k] = a[k] + b[k];
            return c;
        };

        // Solves linear policy jump (I - P) v_lin = r at current minimax policies
        auto policy_jump = [&](const std::vector<double> &v_cur)
            -> std::pair<bool, std::vector<double>> {
            std::vector<std::vector<double>> IminusP(n_states, std::vector<double>(n_states, 0.0));
            std::vector<double> r_pol(n_states, 0.0);
            for (int k = 0; k < n_states; ++k) {
                auto sol = eval_state(k, v_cur);
                const auto &st = states[k];
                IminusP[k][k] = 1.0;
                for (int i = 0; i < st.m; ++i) {
                    for (int j = 0; j < st.n; ++j) {
                        double w = sol.p[i] * sol.q[j];
                        if (w <= 0.0) continue;
                        r_pol[k] += w * st.reward[i][j];
                        for (int s = 0; s < n_states; ++s) IminusP[k][s] -= w * st.trans[i][j][s];
                    }
                }
            }
            return detail_slr::solve_square_linear(std::move(IminusP), std::move(r_pol), 1e-12);
        };

        // Positive-part least fixed point: w = max(0, T(w + u)) for fixed u <= 0
        auto solve_pos_part = [&](const std::vector<double> &u) {
            std::vector<double> w(n_states, 0.0);
            for (int it = 0; it < max_iter; ++it) {
                // 1) Coordinate-wise monotone bisection keeping w <= w*
                for (int k = 0; k < n_states; ++k) {
                    auto v = add_vec(w, u);
                    double cur = std::max(0.0, eval_state(k, v).value);
                    if (cur <= w[k] + 1e-13) continue;
                    double lo = w[k], hi = hi_bound;
                    v[k] = hi + u[k];
                    if (std::max(0.0, eval_state(k, v).value) <= hi) {
                        for (int bs = 0; bs < 48; ++bs) {
                            double mid = 0.5 * (lo + hi);
                            v[k] = mid + u[k];
                            double val = std::max(0.0, eval_state(k, v).value);
                            if (val > mid + 1e-13) lo = mid;
                            else hi = mid;
                        }
                        w[k] = lo;
                    } else {
                        w[k] = cur;
                    }
                }

                // 2) Guarded policy-evaluation jump (breaks coupled multi-state tangencies)
                auto [ok, v_lin] = policy_jump(add_vec(w, u));
                if (ok) {
                    std::vector<double> d(n_states, 0.0);
                    double max_d = 0.0;
                    for (int k = 0; k < n_states; ++k) {
                        double wk_cand = std::max(0.0, v_lin[k] - u[k]);
                        if (wk_cand > w[k] + 1e-12) {
                            d[k] = wk_cand - w[k];
                            max_d = std::max(max_d, d[k]);
                        }
                    }
                    if (max_d > 1e-12) {
                        auto strictly_below = [&](double gamma) {
                            std::vector<double> wc(n_states);
                            for (int k = 0; k < n_states; ++k) wc[k] = w[k] + gamma * d[k];
                            auto tv = eval_T(add_vec(wc, u));
                            for (int k = 0; k < n_states; ++k) {
                                double phi = std::max(0.0, tv[k]);
                                if (d[k] > 1e-12) {
                                    if (phi <= wc[k] + 1e-13) return false;
                                } else if (phi + 1e-13 < wc[k]) return false;
                            }
                            return true;
                        };
                        if (strictly_below(1.0)) {
                            for (int k = 0; k < n_states; ++k) w[k] += d[k];
                        } else {
                            double glo = 0.0, ghi = 1.0;
                            for (int bs = 0; bs < 20; ++bs) {
                                double gmid = 0.5 * (glo + ghi);
                                if (strictly_below(gmid)) glo = gmid;
                                else ghi = gmid;
                            }
                            for (int k = 0; k < n_states; ++k) w[k] += glo * d[k];
                        }
                    }
                }

                // 3) Check residual
                auto tv = eval_T(add_vec(w, u));
                double diff = 0.0;
                for (int k = 0; k < n_states; ++k) {
                    diff = std::max(diff, std::abs(std::max(0.0, tv[k]) - w[k]));
                }
                if (diff < tol) break;
            }
            return w;
        };

        // Negative-part greatest fixed point: u = min(0, T(w + u)) for fixed w >= 0
        auto solve_neg_part = [&](const std::vector<double> &w) {
            std::vector<double> u(n_states, 0.0);
            for (int it = 0; it < max_iter; ++it) {
                for (int k = 0; k < n_states; ++k) {
                    auto v = add_vec(w, u);
                    double cur = std::min(0.0, eval_state(k, v).value);
                    if (cur >= u[k] - 1e-13) continue;
                    double lo = lo_bound, hi = u[k];
                    v[k] = w[k] + lo;
                    if (std::min(0.0, eval_state(k, v).value) >= lo) {
                        for (int bs = 0; bs < 48; ++bs) {
                            double mid = 0.5 * (lo + hi);
                            v[k] = w[k] + mid;
                            double val = std::min(0.0, eval_state(k, v).value);
                            if (val < mid - 1e-13) hi = mid;
                            else lo = mid;
                        }
                        u[k] = hi;
                    } else {
                        u[k] = cur;
                    }
                }

                auto [ok, v_lin] = policy_jump(add_vec(w, u));
                if (ok) {
                    std::vector<double> d(n_states, 0.0);
                    double max_d = 0.0;
                    for (int k = 0; k < n_states; ++k) {
                        double uk_cand = std::min(0.0, v_lin[k] - w[k]);
                        if (uk_cand < u[k] - 1e-12) {
                            d[k] = uk_cand - u[k];
                            max_d = std::max(max_d, -d[k]);
                        }
                    }
                    if (max_d > 1e-12) {
                        auto strictly_above = [&](double gamma) {
                            std::vector<double> uc(n_states);
                            for (int k = 0; k < n_states; ++k) uc[k] = u[k] + gamma * d[k];
                            auto tv = eval_T(add_vec(w, uc));
                            for (int k = 0; k < n_states; ++k) {
                                double phi = std::min(0.0, tv[k]);
                                if (d[k] < -1e-12) {
                                    if (phi >= uc[k] - 1e-13) return false;
                                } else if (phi - 1e-13 > uc[k]) return false;
                            }
                            return true;
                        };
                        if (strictly_above(1.0)) {
                            for (int k = 0; k < n_states; ++k) u[k] += d[k];
                        } else {
                            double glo = 0.0, ghi = 1.0;
                            for (int bs = 0; bs < 20; ++bs) {
                                double gmid = 0.5 * (glo + ghi);
                                if (strictly_above(gmid)) glo = gmid;
                                else ghi = gmid;
                            }
                            for (int k = 0; k < n_states; ++k) u[k] += glo * d[k];
                        }
                    }
                }

                auto tv = eval_T(add_vec(w, u));
                double diff = 0.0;
                for (int k = 0; k < n_states; ++k) {
                    diff = std::max(diff, std::abs(std::min(0.0, tv[k]) - u[k]));
                }
                if (diff < tol) break;
            }
            return u;
        };

        // Outer alternating positive-part / negative-part fixed-point iteration
        std::vector<double> w(n_states, 0.0), u(n_states, 0.0), v(n_states, 0.0);
        for (int outer = 0; outer < 40; ++outer) {
            w = solve_pos_part(u);
            u = solve_neg_part(w);
            auto nv = add_vec(w, u);
            double diff = 0.0;
            for (int k = 0; k < n_states; ++k) diff = std::max(diff, std::abs(nv[k] - v[k]));
            v = std::move(nv);
            if (diff < tol) break;
        }

        // Hoffman-Karp discounted homotopy solver to obtain stationary eps-optimal strategies
        auto hoffman_karp_beta = [&](double beta, std::vector<double> v_init)
            -> std::pair<std::vector<std::vector<double>>, std::vector<std::vector<double>>> {
            std::vector<double> vb = std::move(v_init);
            std::vector<std::vector<double>> p(n_states), q(n_states);
            for (int k = 0; k < n_states; ++k) {
                auto sol = eval_state(k, vb, beta);
                p[k] = std::move(sol.p);
                q[k] = std::move(sol.q);
            }

            std::vector<int> q_pure(n_states, 0);
            for (int hk = 0; hk < 80; ++hk) {
                // Player 2 1-player discounted MDP policy iteration for fixed p
                for (int k = 0; k < n_states; ++k) {
                    const auto &st = states[k];
                    double best_val = std::numeric_limits<double>::infinity();
                    int best_j = 0;
                    for (int j = 0; j < st.n; ++j) {
                        double val = 0.0;
                        for (int i = 0; i < st.m; ++i) {
                            double row_v = st.reward[i][j];
                            for (int s = 0; s < n_states; ++s) row_v += beta * st.trans[i][j][s] * vb[s];
                            val += p[k][i] * row_v;
                        }
                        if (val < best_val) {
                            best_val = val;
                            best_j = j;
                        }
                    }
                    q_pure[k] = best_j;
                }

                for (int pi = 0; pi < 30; ++pi) {
                    std::vector<std::vector<double>> A_sys(n_states, std::vector<double>(n_states, 0.0));
                    std::vector<double> b_sys(n_states, 0.0);
                    for (int k = 0; k < n_states; ++k) {
                        const auto &st = states[k];
                        int j = q_pure[k];
                        A_sys[k][k] = 1.0;
                        for (int i = 0; i < st.m; ++i) {
                            b_sys[k] += p[k][i] * st.reward[i][j];
                            for (int s = 0; s < n_states; ++s) {
                                A_sys[k][s] -= beta * p[k][i] * st.trans[i][j][s];
                            }
                        }
                    }
                    auto [ok_sys, u_sys] = detail_slr::solve_square_linear(std::move(A_sys), std::move(b_sys), 1e-13);
                    if (!ok_sys) break;
                    vb = std::move(u_sys);

                    bool changed = false;
                    for (int k = 0; k < n_states; ++k) {
                        const auto &st = states[k];
                        double cur_val = 0.0;
                        for (int i = 0; i < st.m; ++i) {
                            double rv = st.reward[i][q_pure[k]];
                            for (int s = 0; s < n_states; ++s) rv += beta * st.trans[i][q_pure[k]][s] * vb[s];
                            cur_val += p[k][i] * rv;
                        }
                        int best_j = q_pure[k];
                        double best_val = cur_val;
                        for (int j = 0; j < st.n; ++j) {
                            double val = 0.0;
                            for (int i = 0; i < st.m; ++i) {
                                double rv = st.reward[i][j];
                                for (int s = 0; s < n_states; ++s) rv += beta * st.trans[i][j][s] * vb[s];
                                val += p[k][i] * rv;
                            }
                            if (val + 1e-12 < best_val) {
                                best_val = val;
                                best_j = j;
                            }
                        }
                        if (best_j != q_pure[k]) {
                            q_pure[k] = best_j;
                            changed = true;
                        }
                    }
                    if (!changed) break;
                }

                double max_gap = 0.0;
                std::vector<double> nvb(n_states);
                for (int k = 0; k < n_states; ++k) {
                    auto sol = eval_state(k, vb, beta);
                    p[k] = std::move(sol.p);
                    q[k] = std::move(sol.q);
                    nvb[k] = sol.value;
                    max_gap = std::max(max_gap, std::abs(nvb[k] - vb[k]));
                }
                vb = std::move(nvb);
                if (max_gap < 1e-11) break;
            }
            return {std::move(p), std::move(q)};
        };

        // Evaluate exact un-discounted zero-stop MDP value against fixed P1 or P2 strategy
        auto eval_mdp_zero_stop = [&](const std::vector<std::vector<double>> &strat, bool is_p1) {
            // For P1 fixed: P2 minimizes; for P2 fixed: P1 maximizes.
            // Use exact stopping-reachability linear solve inside Policy Iteration,
            // falling back to value iteration + zero-stop damping if cycles occur.
            std::vector<double> val(n_states, 0.0);
            std::vector<int> act(n_states, 0);

            auto solve_fixed_act = [&](const std::vector<int> &a_vec) {
                std::vector<std::vector<double>> P_mat(n_states, std::vector<double>(n_states, 0.0));
                std::vector<double> r_vec(n_states, 0.0);
                std::vector<bool> direct_stop(n_states, false);
                for (int k = 0; k < n_states; ++k) {
                    const auto &st = states[k];
                    double p_sum = 0.0;
                    if (is_p1) {
                        int j = a_vec[k];
                        for (int i = 0; i < st.m; ++i) {
                            r_vec[k] += strat[k][i] * st.reward[i][j];
                            for (int s = 0; s < n_states; ++s) {
                                P_mat[k][s] += strat[k][i] * st.trans[i][j][s];
                            }
                        }
                    } else {
                        int i = a_vec[k];
                        for (int j = 0; j < st.n; ++j) {
                            r_vec[k] += strat[k][j] * st.reward[i][j];
                            for (int s = 0; s < n_states; ++s) {
                                P_mat[k][s] += strat[k][j] * st.trans[i][j][s];
                            }
                        }
                    }
                    for (int s = 0; s < n_states; ++s) p_sum += P_mat[k][s];
                    if (1.0 - p_sum > 1e-13 || std::abs(r_vec[k]) > 1e-13) direct_stop[k] = true;
                }
                std::vector<bool> can_stop = direct_stop;
                for (int step = 0; step < n_states; ++step) {
                    for (int k = 0; k < n_states; ++k) if (!can_stop[k]) {
                        for (int s = 0; s < n_states; ++s) {
                            if (P_mat[k][s] > 1e-13 && can_stop[s]) can_stop[k] = true;
                        }
                    }
                }
                std::vector<int> idx; for (int k = 0; k < n_states; ++k) if (can_stop[k]) idx.push_back(k);
                std::vector<double> res(n_states, 0.0);
                if (idx.empty()) return res;
                int sz = static_cast<int>(idx.size());
                std::vector<std::vector<double>> sys(sz, std::vector<double>(sz, 0.0));
                std::vector<double> rhs(sz, 0.0);
                for (int a = 0; a < sz; ++a) {
                    sys[a][a] = 1.0;
                    rhs[a] = r_vec[idx[a]];
                    for (int b = 0; b < sz; ++b) sys[a][b] -= P_mat[idx[a]][idx[b]];
                }
                auto [ok, sub] = detail_slr::solve_square_linear(std::move(sys), std::move(rhs), 1e-13);
                if (ok) {
                    for (int a = 0; a < sz; ++a) res[idx[a]] = sub[a];
                }
                return res;
            };

            auto best_pure_init = [&](const std::vector<double> &cur_v) {
                for (int k = 0; k < n_states; ++k) {
                    const auto &st = states[k];
                    int lim = is_p1 ? st.n : st.m;
                    double best_val = is_p1 ? std::numeric_limits<double>::infinity()
                                            : -std::numeric_limits<double>::infinity();
                    int best_a = 0;
                    for (int a = 0; a < lim; ++a) {
                        double ev = 0.0;
                        if (is_p1) {
                            for (int i = 0; i < st.m; ++i) {
                                double rv = st.reward[i][a];
                                for (int s = 0; s < n_states; ++s) rv += st.trans[i][a][s] * cur_v[s];
                                ev += strat[k][i] * rv;
                            }
                            if (ev < best_val) { best_val = ev; best_a = a; }
                        } else {
                            for (int j = 0; j < st.n; ++j) {
                                double rv = st.reward[a][j];
                                for (int s = 0; s < n_states; ++s) rv += st.trans[a][j][s] * cur_v[s];
                                ev += strat[k][j] * rv;
                            }
                            if (ev > best_val) { best_val = ev; best_a = a; }
                        }
                    }
                    act[k] = best_a;
                }
            };

            best_pure_init(v);
            val = solve_fixed_act(act);
            for (int iter = 0; iter < 40; ++iter) {
                bool changed = false;
                for (int k = 0; k < n_states; ++k) {
                    const auto &st = states[k];
                    int lim = is_p1 ? st.n : st.m;
                    double cur_ev = val[k];
                    int best_a = act[k];
                    double best_ev = cur_ev;
                    for (int a = 0; a < lim; ++a) {
                        double ev = 0.0;
                        if (is_p1) {
                            for (int i = 0; i < st.m; ++i) {
                                double rv = st.reward[i][a];
                                for (int s = 0; s < n_states; ++s) rv += st.trans[i][a][s] * val[s];
                                ev += strat[k][i] * rv;
                            }
                            if (ev + 1e-11 < best_ev) { best_ev = ev; best_a = a; }
                        } else {
                            for (int j = 0; j < st.n; ++j) {
                                double rv = st.reward[a][j];
                                for (int s = 0; s < n_states; ++s) rv += st.trans[a][j][s] * val[s];
                                ev += strat[k][j] * rv;
                            }
                            if (ev - 1e-11 > best_ev) { best_ev = ev; best_a = a; }
                        }
                    }
                    if (best_a != act[k]) {
                        // Accept only if actual zero-stop chain improves
                        auto cand_act = act;
                        cand_act[k] = best_a;
                        auto cand_val = solve_fixed_act(cand_act);
                        bool better = is_p1 ? (cand_val[k] + 1e-11 < val[k])
                                            : (cand_val[k] - 1e-11 > val[k]);
                        if (better) {
                            act = std::move(cand_act);
                            val = std::move(cand_val);
                            changed = true;
                        }
                    }
                }
                if (!changed) break;
            }
            return val;
        };

        double one_minus_beta = std::min(1e-6, 0.05 * eps * eps);
        one_minus_beta = std::max(1e-10, one_minus_beta);

        std::vector<std::vector<double>> best_p, best_q;
        for (int attempt = 0; attempt < 4; ++attempt) {
            auto [p_cand, q_cand] = hoffman_karp_beta(1.0 - one_minus_beta, v);
            best_p = std::move(p_cand);
            best_q = std::move(q_cand);

            auto p_worst = eval_mdp_zero_stop(best_p, true);
            auto q_worst = eval_mdp_zero_stop(best_q, false);
            double max_reg = 0.0;
            for (int k = 0; k < n_states; ++k) {
                max_reg = std::max(max_reg, v[k] - p_worst[k]);
                max_reg = std::max(max_reg, q_worst[k] - v[k]);
            }
            if (max_reg <= eps + 1e-9 || one_minus_beta <= 1e-10) break;
            one_minus_beta = std::max(1e-10, one_minus_beta * 0.05);
        }

        return {std::move(v), std::move(best_p), std::move(best_q)};
    }
};

// -----------------------------------------------------------------------------
// 5. Continuous Uniform[0,1] Poker (Ferguson Part II.7.5) & Discretized Solver
// -----------------------------------------------------------------------------

/// Analytic continuous solution for Uniform[0,1] Poker models (ante 1 each,
/// pot 2, bet size `beta > 0`).
struct UniformPokerSolution {
    double value = 0.0;
    double p2_call_threshold = 0.0;  // b: P2 calls iff Y >= b
    double p1_bluff_threshold = 0.0; // a: P1 bluffs on [0, a]
    double p1_value_threshold = 0.0; // c: P1 value-bets on [c, 1]
};

/// Ferguson Part II.7.5 analytic solution for Uniform[0,1] *la relance*
/// (Fold or Bet beta by Player I; Fold or Call by Player II):
///   b = beta / (beta + 2),  bluff threshold a = b - b^2,  value = -b^2.
inline UniformPokerSolution solve_uniform_poker_check_bet(double beta) {
    assert(beta > 0.0);
    double b = beta / (beta + 2.0);
    double a = b - b * b;
    double value = -b * b;
    return {value, b, a, b};
}

/// Ferguson Part II.7.5 analytic solution for Uniform[0,1] Check-or-Bet Poker
/// (Check for showdown +/-1 or Bet beta by Player I; Fold or Call by Player II):
///   a = beta / ((beta + 1)(beta + 4)),  b = beta*(beta + 3) / ((beta + 1)(beta + 4)),
///   c = (1 + b) / 2,  value = a.
inline UniformPokerSolution solve_uniform_poker_check_or_bet(double beta) {
    assert(beta > 0.0);
    double denom = (beta + 1.0) * (beta + 4.0);
    double a = beta / denom;
    double b = beta * (beta + 3.0) / denom;
    double c = 0.5 * (1.0 + b);
    return {a, b, a, c};
}

/// Discretizes continuous Uniform[0,1] poker (la relance, check-or-bet, or
/// two-action check-raise-fold continuous model) into `n_buckets` equal hand
/// intervals with exact interval-averaged showdown payoffs, solves via
/// `SequenceFormGame`, and evaluates continuous/discretized equilibrium checks.
struct ContinuousPokerDiscretized {
    enum class Model { LA_RELANCE, CHECK_OR_BET, CHECK_RAISE_FOLD };

    struct SolveResult {
        double value = 0.0;
        SequenceFormSolution seq_sol;
        double max_exploitability = 0.0;
    };

    int n_buckets = 20;
    double beta = 2.0;
    Model model = Model::LA_RELANCE;
    double raise_size = 2.0;

    ContinuousPokerDiscretized(int n_buckets_,
                               double beta_,
                               Model model_ = Model::LA_RELANCE,
                               double raise_size_ = -1.0)
        : n_buckets(n_buckets_),
          beta(beta_),
          model(model_),
          raise_size(raise_size_ > 0.0 ? raise_size_ : beta_) {
        assert(n_buckets >= 2 && beta > 0.0 && raise_size > 0.0);
    }

    static double interval_showdown(int i, int j, double stake) {
        if (i > j) return stake;
        if (i < j) return -stake;
        return 0.0;
    }

    SequenceFormGame build_tree(int &root_out) const {
        SequenceFormGame g;
        std::vector<std::pair<double, int>> p1_deal; p1_deal.reserve(n_buckets);
        double inv_n = 1.0 / static_cast<double>(n_buckets);

        if (model == Model::LA_RELANCE) {
            int t_p1_fold = g.add_terminal(-1.0);
            int t_p2_fold = g.add_terminal(1.0);
            for (int i = 0; i < n_buckets; ++i) {
                std::vector<std::pair<double, int>> p2_deal; p2_deal.reserve(n_buckets);
                for (int j = 0; j < n_buckets; ++j) {
                    int t_call = g.add_terminal(interval_showdown(i, j, 1.0 + beta));
                    int p2_node = g.add_decision(false, j, {t_p2_fold, t_call});
                    p2_deal.push_back({inv_n, p2_node});
                }
                int c2 = g.add_chance(std::move(p2_deal));
                int p1_node = g.add_decision(true, i, {t_p1_fold, c2});
                p1_deal.push_back({inv_n, p1_node});
            }
        } else if (model == Model::CHECK_OR_BET) {
            int t_p2_fold = g.add_terminal(1.0);
            for (int i = 0; i < n_buckets; ++i) {
                std::vector<std::pair<double, int>> chk_deal, bet_deal; chk_deal.reserve(n_buckets);
                bet_deal.reserve(n_buckets);
                for (int j = 0; j < n_buckets; ++j) {
                    int t_chk = g.add_terminal(interval_showdown(i, j, 1.0));
                    chk_deal.push_back({inv_n, t_chk});

                    int t_call = g.add_terminal(interval_showdown(i, j, 1.0 + beta));
                    int p2_node = g.add_decision(false, j, {t_p2_fold, t_call});
                    bet_deal.push_back({inv_n, p2_node});
                }
                int c_chk = g.add_chance(std::move(chk_deal));
                int c_bet = g.add_chance(std::move(bet_deal));
                int p1_node = g.add_decision(true, i, {c_chk, c_bet});
                p1_deal.push_back({inv_n, p1_node});
            }
        } else {
            // CHECK_RAISE_FOLD:
            // P1: Check (0) or Bet beta (1)
            //   After Bet: P2 Fold (0) or Call (1) [info set j]
            //   After Check: P2 Check (0) or Bet beta (1) [info set n_buckets + j]
            //     After P2 Bet: P1 Fold (0), Call (1), or Raise +raise_size (2) [info set n_buckets + i]
            //       After P1 Raise: P2 Fold (0) or Call (1) [info set 2*n_buckets + j]
            int t_p2_fold_bet = g.add_terminal(1.0);
            int t_p1_fold_chkbet = g.add_terminal(-1.0);
            int t_p2_fold_raise = g.add_terminal(1.0 + beta);
            for (int i = 0; i < n_buckets; ++i) {
                std::vector<std::pair<double, int>> chk_deal, bet_deal; chk_deal.reserve(n_buckets);
                bet_deal.reserve(n_buckets);
                for (int j = 0; j < n_buckets; ++j) {
                    int t_bet_call = g.add_terminal(interval_showdown(i, j, 1.0 + beta));
                    int p2_vs_bet = g.add_decision(false, j, {t_p2_fold_bet, t_bet_call});
                    bet_deal.push_back({inv_n, p2_vs_bet});

                    int t_chk_chk = g.add_terminal(interval_showdown(i, j, 1.0));
                    int t_chk_call = g.add_terminal(interval_showdown(i, j, 1.0 + beta));
                    int t_raise_call = g.add_terminal(interval_showdown(i, j, 1.0 + beta + raise_size));
                    int p2_vs_raise = g.add_decision(false, 2 * n_buckets + j, {t_p2_fold_raise, t_raise_call});
                    int p1_vs_chkbet = g.add_decision(true, n_buckets + i,
                                                      {t_p1_fold_chkbet, t_chk_call, p2_vs_raise});
                    int p2_after_chk = g.add_decision(false, n_buckets + j, {t_chk_chk, p1_vs_chkbet});
                    chk_deal.push_back({inv_n, p2_after_chk});
                }
                int c_chk = g.add_chance(std::move(chk_deal));
                int c_bet = g.add_chance(std::move(bet_deal));
                int p1_root = g.add_decision(true, i, {c_chk, c_bet});
                p1_deal.push_back({inv_n, p1_root});
            }
        }
        root_out = g.add_chance(std::move(p1_deal));
        return g;
    }

    SolveResult solve() const {
        int root = -1;
        SequenceFormGame g = build_tree(root);
        auto sol = g.solve(root);

        // Compute best-response exploitability across all buckets using dynamic programming on the tree
        double max_p1_br = best_response_value(g, root, sol.behavioral_p2, true);
        double min_p2_br = best_response_value(g, root, sol.behavioral_p1, false);
        double exploit = std::max(max_p1_br - sol.value, sol.value - min_p2_br);
        return {sol.value, std::move(sol), std::max(0.0, exploit)};
    }

    /// Computes exact best-response value against fixed opponent behavioral strategy.
    static double best_response_value(const SequenceFormGame &g,
                                      int root,
                                      const std::vector<std::vector<double>> &opp_behav,
                                      bool p1_best_responding) {
        const auto &nodes = g.nodes;
        const auto &self_choices = p1_best_responding ? g.p1_choices : g.p2_choices;
        std::vector<std::vector<double>> action_ev(self_choices.size());
        for (size_t h = 0; h < self_choices.size(); ++h) action_ev[h].assign(self_choices[h], 0.0);

        // Accumulate expected payoff of every (info_set, action) subtree weighted by opp * chance
        auto accum = [&](this auto &&self, int u, double reach) -> double {
            const auto &nd = nodes[u];
            if (nd.type == SequenceFormGame::NodeType::TERMINAL) return reach * nd.payoff;
            if (nd.type == SequenceFormGame::NodeType::CHANCE) {
                double tot = 0.0;
                for (const auto &e : nd.children) tot += self(e.to, reach * e.prob);
                return tot;
            }
            bool is_self = (nd.type == SequenceFormGame::NodeType::PLAYER1) == p1_best_responding;
            if (!is_self) {
                double tot = 0.0;
                for (int a = 0; a < static_cast<int>(nd.children.size()); ++a) {
                    tot += self(nd.children[a].to, reach * opp_behav[nd.info_set][a]);
                }
                return tot;
            }
            // Wait: in multi-stage games we propagate bottom-up in info-set DAG;
            // here we only use single-player tree DP per info-set order if sequential.
            return 0.0;
        };
        (void)accum;

        // General Perfect-Recall best response via reverse topological order over self info sets
        auto sf = g.build_sequence_form(root);
        // Expected opp*chance payoff matrix v_self = A_seq * y_opp (or x_opp^T * A_seq)
        const auto &opp_order = p1_best_responding ? sf.p2_infoset_order : sf.p1_infoset_order;
        const auto &opp_parent = p1_best_responding ? sf.p2_parent_seq : sf.p1_parent_seq;
        const auto &opp_base = p1_best_responding ? sf.p2_seq_base : sf.p1_seq_base;
        const auto &opp_ch = p1_best_responding ? g.p2_choices : g.p1_choices;

        int m_opp = p1_best_responding ? sf.m2 : sf.m1;
        std::vector<double> opp_seq(m_opp, 0.0); opp_seq[0] = 1.0;
        for (int h : opp_order) {
            double pm = opp_seq[opp_parent[h]];
            for (int a = 0; a < opp_ch[h]; ++a) opp_seq[opp_base[h] + a] = pm * opp_behav[h][a];
        }

        int m_self = p1_best_responding ? sf.m1 : sf.m2;
        std::vector<double> seq_val(m_self, 0.0);
        for (int s = 0; s < m_self; ++s) {
            double sum = 0.0;
            if (p1_best_responding) {
                for (int o = 0; o < m_opp; ++o) sum += sf.A_seq[s][o] * opp_seq[o];
            } else {
                for (int o = 0; o < m_opp; ++o) sum += opp_seq[o] * sf.A_seq[o][s];
            }
            seq_val[s] = sum;
        }

        const auto &self_order = p1_best_responding ? sf.p1_infoset_order : sf.p2_infoset_order;
        const auto &self_parent = p1_best_responding ? sf.p1_parent_seq : sf.p2_parent_seq;
        const auto &self_base = p1_best_responding ? sf.p1_seq_base : sf.p2_seq_base;
        std::vector<double> dp = seq_val;
        for (int idx = static_cast<int>(self_order.size()) - 1; idx >= 0; --idx) {
            int h = self_order[idx];
            double best = p1_best_responding ? -std::numeric_limits<double>::infinity()
                                             : std::numeric_limits<double>::infinity();
            for (int a = 0; a < self_choices[h]; ++a) {
                double cand = dp[self_base[h] + a];
                best = p1_best_responding ? std::max(best, cand) : std::min(best, cand);
            }
            dp[self_parent[h]] += best;
        }
        return dp[0];
    }

    /// Numerical Riemann-integral equilibrium verification for Ferguson II.7.5
    /// Uniform[0,1] *la relance*: returns max pointwise exploitability over [0,1].
    static double verify_la_relance_integral(double beta,
                                             const UniformPokerSolution &sol,
                                             int grid = 1000) {
        double a = sol.p1_bluff_threshold;
        double b = sol.p2_call_threshold;
        double c = sol.p1_value_threshold;
        double dy = 1.0 / grid;

        auto p1_bets = [&](double x) { return x <= a || x >= c; };
        auto p2_calls = [&](double y) { return y >= b; };

        // Integrate true expected value of (p1, p2)
        double val_est = 0.0;
        double max_p1_gain = 0.0;
        for (int ix = 0; ix < grid; ++ix) {
            double x = (ix + 0.5) * dy;
            double bet_ev = 0.0;
            for (int iy = 0; iy < grid; ++iy) {
                double y = (iy + 0.5) * dy;
                if (!p2_calls(y)) bet_ev += 1.0 * dy;
                else bet_ev += (x > y ? 1.0 + beta : -(1.0 + beta)) * dy;
            }
            double fold_ev = -1.0;
            double chosen = p1_bets(x) ? bet_ev : fold_ev;
            val_est += chosen * dy;
            max_p1_gain = std::max(max_p1_gain, std::max(bet_ev, fold_ev) - chosen);
        }

        double max_p2_gain = 0.0;
        for (int iy = 0; iy < grid; ++iy) {
            double y = (iy + 0.5) * dy;
            double fold_ev = 0.0, call_ev = 0.0;
            for (int ix = 0; ix < grid; ++ix) {
                double x = (ix + 0.5) * dy;
                if (!p1_bets(x)) {
                    fold_ev += (-1.0) * dy;
                    call_ev += (-1.0) * dy;
                } else {
                    fold_ev += 1.0 * dy;
                    call_ev += (x > y ? 1.0 + beta : -(1.0 + beta)) * dy;
                }
            }
            double chosen = p2_calls(y) ? call_ev : fold_ev;
            max_p2_gain = std::max(max_p2_gain, chosen - std::min(fold_ev, call_ev));
        }

        return std::max({std::abs(val_est - sol.value), max_p1_gain, max_p2_gain});
    }

    /// Numerical Riemann-integral equilibrium verification for Uniform[0,1] Check-or-Bet.
    static double verify_check_or_bet_integral(double beta,
                                               const UniformPokerSolution &sol,
                                               int grid = 1000) {
        double a = sol.p1_bluff_threshold;
        double b = sol.p2_call_threshold;
        double c = sol.p1_value_threshold;
        double dy = 1.0 / grid;

        auto p1_bets = [&](double x) { return x <= a || x >= c; };
        auto p2_calls = [&](double y) { return y >= b; };

        double val_est = 0.0;
        double max_p1_gain = 0.0;
        for (int ix = 0; ix < grid; ++ix) {
            double x = (ix + 0.5) * dy;
            double chk_ev = 2.0 * x - 1.0;
            double bet_ev = 0.0;
            for (int iy = 0; iy < grid; ++iy) {
                double y = (iy + 0.5) * dy;
                if (!p2_calls(y)) bet_ev += 1.0 * dy;
                else bet_ev += (x > y ? 1.0 + beta : -(1.0 + beta)) * dy;
            }
            double chosen = p1_bets(x) ? bet_ev : chk_ev;
            val_est += chosen * dy;
            max_p1_gain = std::max(max_p1_gain, std::max(bet_ev, chk_ev) - chosen);
        }

        double max_p2_gain = 0.0;
        for (int iy = 0; iy < grid; ++iy) {
            double y = (iy + 0.5) * dy;
            double fold_ev = 0.0, call_ev = 0.0;
            for (int ix = 0; ix < grid; ++ix) {
                double x = (ix + 0.5) * dy;
                if (!p1_bets(x)) {
                    double sd = (x > y) ? 1.0 : -1.0;
                    fold_ev += sd * dy;
                    call_ev += sd * dy;
                } else {
                    fold_ev += 1.0 * dy;
                    call_ev += (x > y ? 1.0 + beta : -(1.0 + beta)) * dy;
                }
            }
            double chosen = p2_calls(y) ? call_ev : fold_ev;
            max_p2_gain = std::max(max_p2_gain, chosen - std::min(fold_ev, call_ev));
        }

        return std::max({std::abs(val_est - sol.value), max_p1_gain, max_p2_gain});
    }
};

} // namespace cp

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <ranges>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. Depth-First Proof-Number Search (df-pn, Nagai 2002) in Negamax Form
// -----------------------------------------------------------------------------

/// Exact two-player game-tree theorem prover (far faster than alpha-beta on
/// deeply unbalanced forced-win / forced-loss trees like Chomp, Hex, or Nim).
///
/// `Game` policy requirements:
/// - `using State = ...; using Move = ...;`
/// - `bool is_terminal(const State &) const`
/// - `bool current_player_won(const State &) const` (called when `is_terminal` is true)
/// - `std::vector<Move> legal_moves(const State &) const`
/// - `State apply(const State &, const Move &) const`
/// - `uint64_t hash(const State &) const`
template <class Game>
struct ProofNumberSearch {
    using State = typename Game::State;
    using Move = typename Game::Move;

    static constexpr uint64_t INF_PN = 1000000000ULL;

    struct TTEntry {
        uint64_t pn = 1;
        uint64_t dn = 1;
    };

    struct Result {
        bool solved = false;
        bool first_player_wins = false;
        Move winning_move{};
        bool has_winning_move = false;
        uint64_t nodes_expanded = 0;
    };

    const Game &game;
    uint64_t max_nodes = 2000000ULL;
    uint64_t nodes_expanded = 0;
    std::unordered_map<uint64_t, TTEntry> tt;

    explicit ProofNumberSearch(const Game &g, uint64_t max_nodes_ = 2000000ULL)
        : game(g), max_nodes(max_nodes_) {}

    static uint64_t clamped_add(uint64_t a, uint64_t b) noexcept {
        uint64_t s = a + b;
        return (s >= INF_PN || s < a) ? INF_PN : s;
    }

    TTEntry lookup(const State &s) {
        if (game.is_terminal(s)) {
            return game.current_player_won(s) ? TTEntry{0ULL, INF_PN} : TTEntry{INF_PN, 0ULL};
        }
        uint64_t h = game.hash(s);
        if (auto it = tt.find(h); it != tt.end()) return it->second;
        return TTEntry{1ULL, 1ULL};
    }

    void store(const State &s, TTEntry e) { tt[game.hash(s)] = e; }

    // Negamax df-pn: pn = proof number that current mover at `s` wins; dn = disproof number.
    void mid(const State &s, uint64_t th_pn, uint64_t th_dn) {
        if (game.is_terminal(s)) {
            store(s, game.current_player_won(s) ? TTEntry{0ULL, INF_PN} : TTEntry{INF_PN, 0ULL});
            return;
        }
        if (nodes_expanded >= max_nodes) return;

        auto moves = game.legal_moves(s);
        if (moves.empty()) {
            store(s, {INF_PN, 0ULL});
            return;
        }

        std::vector<State> children;
        children.reserve(moves.size());
        for (const auto &mv : moves) children.push_back(game.apply(s, mv));

        ++nodes_expanded;
        while (nodes_expanded < max_nodes) {
            uint64_t min_dn = INF_PN, second_dn = INF_PN, sum_pn = 0;
            int best_idx = -1;
            for (int i = 0; i < static_cast<int>(children.size()); ++i) {
                TTEntry ce = lookup(children[i]);
                sum_pn = clamped_add(sum_pn, ce.pn);
                if (ce.dn < min_dn) {
                    second_dn = min_dn;
                    min_dn = ce.dn;
                    best_idx = i;
                } else if (ce.dn < second_dn) {
                    second_dn = ce.dn;
                }
            }

            if (min_dn >= th_pn || sum_pn >= th_dn) {
                store(s, {min_dn, sum_pn});
                return;
            }

            TTEntry best_e = lookup(children[best_idx]);
            uint64_t rem_pn = sum_pn - best_e.pn;
            uint64_t c_th_pn = (th_dn >= INF_PN) ? INF_PN : (th_dn - rem_pn);
            if (c_th_pn > INF_PN) c_th_pn = INF_PN;
            uint64_t dn2_plus = (second_dn >= INF_PN) ? INF_PN : (second_dn + 1ULL);
            uint64_t c_th_dn = std::min(th_pn, dn2_plus);

            mid(children[best_idx], c_th_pn, c_th_dn);
            TTEntry after = lookup(children[best_idx]);
            if (after.pn == best_e.pn && after.dn == best_e.dn) break;
        }

        uint64_t min_dn = INF_PN, sum_pn = 0;
        for (const auto &ch : children) {
            TTEntry ce = lookup(ch);
            min_dn = std::min(min_dn, ce.dn);
            sum_pn = clamped_add(sum_pn, ce.pn);
        }
        store(s, {min_dn, sum_pn});
    }

    Result solve(const State &root) {
        nodes_expanded = 0;
        tt.clear();
        mid(root, INF_PN, INF_PN);
        TTEntry r = lookup(root);
        Result res;
        res.nodes_expanded = nodes_expanded;
        if (r.pn == 0) {
            res.solved = true;
            res.first_player_wins = true;
            if (!game.is_terminal(root)) {
                for (const auto &mv : game.legal_moves(root)) {
                    if (lookup(game.apply(root, mv)).dn == 0) {
                        res.winning_move = mv;
                        res.has_winning_move = true;
                        break;
                    }
                }
            }
        } else if (r.dn == 0) {
            res.solved = true;
            res.first_player_wins = false;
        }
        return res;
    }
};

// -----------------------------------------------------------------------------
// 2. CFR+ (Counterfactual Regret Minimization Plus) over SequenceFormGame
// -----------------------------------------------------------------------------

/// Scalable iterative Nash Equilibrium solver for large two-player zero-sum
/// extensive-form games with Perfect Recall (`SequenceFormGame` trees).
/// Uses alternating player passes, positive regret flooring R^+ = max(0, R + delta),
/// and linear iteration weighting `t` (Tammelin 2014).
struct CFRPlusSolver {
    static SequenceFormSolution solve(const SequenceFormGame &game, int root = 0, int iters = 2000) {
        assert(iters >= 1);
        int H1 = static_cast<int>(game.p1_choices.size());
        int H2 = static_cast<int>(game.p2_choices.size());

        std::vector<std::vector<double>> reg1(H1), sum1(H1), sig1(H1), delta1(H1);
        std::vector<std::vector<double>> reg2(H2), sum2(H2), sig2(H2), delta2(H2);
        auto init_player = [](const std::vector<int> &choices,
                              std::vector<std::vector<double>> &reg,
                              std::vector<std::vector<double>> &sum,
                              std::vector<std::vector<double>> &sig,
                              std::vector<std::vector<double>> &delta) {
            for (size_t h = 0; h < choices.size(); ++h) if (choices[h] > 0) {
                int k = choices[h];
                reg[h].assign(k, 0.0);
                sum[h].assign(k, 0.0);
                delta[h].assign(k, 0.0);
                sig[h].assign(k, 1.0 / k);
            }
        };
        init_player(game.p1_choices, reg1, sum1, sig1, delta1);
        init_player(game.p2_choices, reg2, sum2, sig2, delta2);

        auto update_sigma = [](const std::vector<int> &choices,
                               std::vector<std::vector<double>> &reg,
                               std::vector<std::vector<double>> &delta,
                               std::vector<std::vector<double>> &sig) {
            for (size_t h = 0; h < choices.size(); ++h) if (choices[h] > 0) {
                int k = choices[h];
                double s = 0.0;
                for (int a = 0; a < k; ++a) {
                    reg[h][a] = std::max(0.0, reg[h][a] + delta[h][a]);
                    delta[h][a] = 0.0;
                    s += reg[h][a];
                }
                if (s > 1e-15) {
                    for (int a = 0; a < k; ++a) sig[h][a] = reg[h][a] / s;
                } else {
                    std::ranges::fill(sig[h], 1.0 / k);
                }
            }
        };

        auto cfr_pass = [&](this auto &&self,
                            int u,
                            double p1,
                            double p2,
                            double pc,
                            int target_player,
                            double iter_w) -> double {
            const auto &nd = game.nodes[u];
            if (nd.type == SequenceFormGame::NodeType::TERMINAL) return nd.payoff;
            if (nd.type == SequenceFormGame::NodeType::CHANCE) {
                double val = 0.0;
                for (const auto &e : nd.children) val += e.prob * self(e.to, p1, p2, pc * e.prob, target_player, iter_w);
                return val;
            }
            bool is_p1 = (nd.type == SequenceFormGame::NodeType::PLAYER1);
            int h = nd.info_set;
            int k = static_cast<int>(nd.children.size());
            const auto &sig = is_p1 ? sig1[h] : sig2[h];
            std::vector<double> child_u(k, 0.0);
            double node_u = 0.0;
            for (int a = 0; a < k; ++a) {
                double np1 = is_p1 ? (p1 * sig[a]) : p1;
                double np2 = is_p1 ? p2 : (p2 * sig[a]);
                child_u[a] = self(nd.children[a].to, np1, np2, pc, target_player, iter_w);
                node_u += sig[a] * child_u[a];
            }
            if ((is_p1 && target_player == 1) || (!is_p1 && target_player == 2)) {
                double opp_c = (is_p1 ? p2 : p1) * pc;
                double own_r = is_p1 ? p1 : p2;
                auto &del = is_p1 ? delta1[h] : delta2[h];
                auto &ssum = is_p1 ? sum1[h] : sum2[h];
                for (int a = 0; a < k; ++a) {
                    double inst = is_p1 ? (child_u[a] - node_u) : (node_u - child_u[a]);
                    del[a] += opp_c * inst;
                    ssum[a] += iter_w * own_r * sig[a];
                }
            }
            return node_u;
        };

        for (int t = 1; t <= iters; ++t) {
            double w = static_cast<double>(t);
            cfr_pass(root, 1.0, 1.0, 1.0, 1, w);
            update_sigma(game.p1_choices, reg1, delta1, sig1);
            cfr_pass(root, 1.0, 1.0, 1.0, 2, w);
            update_sigma(game.p2_choices, reg2, delta2, sig2);
        }

        auto normalize_avg = [](const std::vector<int> &choices, const std::vector<std::vector<double>> &sum) {
            std::vector<std::vector<double>> avg(choices.size());
            for (size_t h = 0; h < choices.size(); ++h) if (choices[h] > 0) {
                int k = choices[h];
                avg[h].assign(k, 1.0 / k);
                double s = 0.0;
                for (int a = 0; a < k; ++a) s += sum[h][a];
                if (s > 1e-15) {
                    for (int a = 0; a < k; ++a) avg[h][a] = sum[h][a] / s;
                }
            }
            return avg;
        };

        SequenceFormSolution sol;
        sol.behavioral_p1 = normalize_avg(game.p1_choices, sum1);
        sol.behavioral_p2 = normalize_avg(game.p2_choices, sum2);

        auto eval_ev = [&](this auto &&self, int u) -> double {
            const auto &nd = game.nodes[u];
            if (nd.type == SequenceFormGame::NodeType::TERMINAL) return nd.payoff;
            if (nd.type == SequenceFormGame::NodeType::CHANCE) {
                double v = 0.0;
                for (const auto &e : nd.children) v += e.prob * self(e.to);
                return v;
            }
            const auto &beh = (nd.type == SequenceFormGame::NodeType::PLAYER1)
                ? sol.behavioral_p1[nd.info_set] : sol.behavioral_p2[nd.info_set];
            double v = 0.0;
            for (size_t a = 0; a < nd.children.size(); ++a) v += beh[a] * self(nd.children[a].to);
            return v;
        };
        sol.value = eval_ev(root);
        return sol;
    }
};

// -----------------------------------------------------------------------------
// 3. UCT Monte Carlo Tree Search (MCTSSearcher<Game>)
// -----------------------------------------------------------------------------

/// Generic UCT Monte Carlo Tree Search for two-player alternating zero-sum games.
/// `Game` interface matches `AlphaBetaSearcher`: `State`, `Move`, `is_terminal`,
/// `evaluate(s)` (current-mover perspective, normalized/scaled or bounded), `legal_moves(s)`, `apply(s, mv)`.
template <class Game>
struct MCTSSearcher {
    using State = typename Game::State;
    using Move = typename Game::Move;

    struct Node {
        State state;
        int parent = -1;
        Move move_from_parent{};
        int visits = 0;
        double value_sum = 0.0; // total reward from perspective of player who JUST moved into `state`
        bool expanded = false;
        std::vector<Move> untried;
        std::vector<int> children;
    };

    const Game &game;
    double exploration_c = 1.41421356237;
    double score_scale = 1.0;
    int max_rollout_depth = 64;
    std::mt19937_64 rng;

    explicit MCTSSearcher(const Game &g,
                          double c = 1.41421356237,
                          double score_scale_ = 1.0,
                          uint64_t seed = 42ULL)
        : game(g), exploration_c(c), score_scale(score_scale_), rng(seed) {}

    double rollout_from_mover(State s) {
        int ply = 0;
        while (!game.is_terminal(s) && ply < max_rollout_depth) {
            auto mvs = game.legal_moves(s);
            if (mvs.empty()) break;
            std::uniform_int_distribution<size_t> dist(0, mvs.size() - 1);
            s = game.apply(s, mvs[dist(rng)]);
            ++ply;
        }
        double val = static_cast<double>(game.evaluate(s)) / score_scale;
        return (ply & 1) ? -val : val; // relative to player to move at rollout start
    }

    std::pair<Move, bool> search(const State &root, int iterations = 2000) {
        assert(iterations >= 1);
        if (game.is_terminal(root)) return {Move{}, false};
        auto root_moves = game.legal_moves(root);
        if (root_moves.empty()) return {Move{}, false};

        std::vector<Node> tree;
        tree.reserve(static_cast<size_t>(iterations) + 1);
        tree.push_back(Node{root, -1, Move{}, 0, 0.0, true, std::move(root_moves), {}});

        for (int it = 0; it < iterations; ++it) {
            int cur = 0;
            // Selection
            while (!game.is_terminal(tree[cur].state) && tree[cur].untried.empty() && !tree[cur].children.empty()) {
                double log_n = std::log(static_cast<double>(std::max(1, tree[cur].visits)));
                int best_c = tree[cur].children[0];
                double best_uct = -1e100;
                for (int c : tree[cur].children) {
                    double q = tree[c].value_sum / static_cast<double>(tree[c].visits);
                    double uct = q + exploration_c * std::sqrt(log_n / static_cast<double>(tree[c].visits));
                    if (uct > best_uct) { best_uct = uct; best_c = c; }
                }
                cur = best_c;
            }

            // Expansion
            if (!game.is_terminal(tree[cur].state) && !tree[cur].untried.empty()) {
                std::uniform_int_distribution<size_t> dist(0, tree[cur].untried.size() - 1);
                size_t pick = dist(rng);
                Move mv = tree[cur].untried[pick];
                tree[cur].untried[pick] = tree[cur].untried.back();
                tree[cur].untried.pop_back();

                State nxt = game.apply(tree[cur].state, mv);
                auto nxt_mvs = game.is_terminal(nxt) ? std::vector<Move>{} : game.legal_moves(nxt);
                int child_id = static_cast<int>(tree.size());
                tree[cur].children.push_back(child_id);
                tree.push_back(Node{std::move(nxt), cur, mv, 0, 0.0, true, std::move(nxt_mvs), {}});
                cur = child_id;
            }

            // Simulation: value from perspective of player to move at `tree[cur].state`
            double v_mover = rollout_from_mover(tree[cur].state);
            // Backpropagate: `tree[cur].value_sum` tracks utility for player who moved INTO `cur` (-v_mover).
            double v_incoming = -v_mover;
            while (cur != -1) {
                tree[cur].visits += 1;
                tree[cur].value_sum += v_incoming;
                v_incoming = -v_incoming;
                cur = tree[cur].parent;
            }
        }

        int best_c = tree[0].children[0];
        for (int c : tree[0].children) if (tree[c].visits > tree[best_c].visits) best_c = c;
        return {tree[best_c].move_from_parent, true};
    }
};

// -----------------------------------------------------------------------------
// 4. 2D Rectangular Grid Split Sprague-Grundy Solver & CF138D World of Darkraft
// -----------------------------------------------------------------------------

/// Memoized SG solver on 2D sub-rectangles `[r1, r2) x [c1, c2)` (`0 <= r1 <= r2 <= H`,
/// `0 <= c1 <= c2 <= W`). `SplitRule(r1, r2, c1, c2)` invokes `emit(xor_subrects)` or
/// returns reachable splits; `solve_rect_split` handles arbitrary 4-way/2-way cuts.
struct RectSplitSG {
    int H = 0, W = 0;
    std::vector<int> dp;

    RectSplitSG(int H_, int W_) : H(H_), W(W_), dp((H_ + 1) * (H_ + 1) * (W_ + 1) * (W_ + 1), -1) {}

    int idx(int r1, int r2, int c1, int c2) const noexcept {
        return (((r1 * (H + 1) + r2) * (W + 1) + c1) * (W + 1)) + c2;
    }

    template <class CutFn>
    int eval(int r1, int r2, int c1, int c2, CutFn &&cut_fn) {
        if (r1 >= r2 || c1 >= c2) return 0;
        int id = idx(r1, r2, c1, c2);
        if (dp[id] != -1) return dp[id];
        std::vector<int> children;
        cut_fn(r1, r2, c1, c2, [&](const std::vector<std::array<int, 4>> &parts) {
            int xr = 0;
            for (const auto &q : parts) xr ^= eval(q[0], q[1], q[2], q[3], cut_fn);
            children.push_back(xr);
        });
        std::ranges::sort(children);
        children.erase(std::ranges::unique(children).begin(), children.end());
        int mex = 0;
        for (int g : children) if (g == mex) ++mex; else break;
        return dp[id] = mex;
    }
};

/// Solves CF138D World of Darkraft: grid of `'L'` (slash `/`), `'R'` (backslash `\`),
/// `'X'` (cross splitting into 4 sub-rectangles). Rotates `(i + j)` parity into two
/// independent diagonal coordinate boards and returns true iff First player wins.
inline bool cf138d_first_wins(const std::vector<std::string> &grid) {
    int n = static_cast<int>(grid.size());
    if (n == 0) return false;
    int m = static_cast<int>(grid[0].size());
    int total_xor = 0;
    for (int par = 0; par < 2; ++par) {
        // Map cells with (r + c) % 2 == par to rotated box [0..H) x [0..W):
        // u = (r + c - par) / 2 in [0 .. (n+m-2)/2], v = (r - c + (m - 1) - (m - 1 - par))...
        // Using shifted (u, v) in [0..n+m): u = (r + c) / 2, v = (r - c + m) / 2 (same parity shift).
        int off = m + 1;
        int dim = (n + m) / 2 + off + 2;
        int max_u = 0, max_v = 0;
        std::vector<std::tuple<int, int, char>> pts;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < m; ++c) if (((r + c) & 1) == par &&
                (grid[r][c] == 'L' || grid[r][c] == 'R' || grid[r][c] == 'X')) {
                int u = (r + c - par) >> 1;
                int v = (r - c + (m - 1) + ((par ^ ((m - 1) & 1)) ? 1 : 0)) >> 1;
                max_u = std::max(max_u, u + 1);
                max_v = std::max(max_v, v + 1);
                pts.push_back({u, v, grid[r][c]});
            }
        }
        (void)dim;
        if (pts.empty()) continue;
        RectSplitSG solver(max_u, max_v);
        int g = solver.eval(0, max_u, 0, max_v, [&](int u1, int u2, int v1, int v2, auto emit) {
            for (auto [u, v, ch] : pts) if (u1 <= u && u < u2 && v1 <= v && v < v2) {
                if (ch == 'L') {
                    // Slash r+c = const -> cuts along u = const
                    emit({{u1, u, v1, v2}, {u + 1, u2, v1, v2}});
                } else if (ch == 'R') {
                    // Backslash r-c = const -> cuts along v = const
                    emit({{u1, u2, v1, v}, {u1, u2, v + 1, v2}});
                } else {
                    // Cross 'X' -> 4 quadrants
                    emit({{u1, u, v1, v}, {u1, u, v + 1, v2}, {u + 1, u2, v1, v}, {u + 1, u2, v + 1, v2}});
                }
            }
        });
        total_xor ^= g;
    }
    return total_xor != 0;
}

} // namespace cp
