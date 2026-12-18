#pragma once
#include "general_sum_coalitional.hpp"
#include "zero_sum_complete.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

namespace cpgame {

namespace detail_slr {

// Gaussian elimination with partial pivoting for square system M * x = b.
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
        for (int row = 0; row < n; ++row) {
            if (row == col || std::abs(M[row][col]) <= 1e-15) continue;
            double f = M[row][col];
            for (int j = col; j < n; ++j) M[row][j] -= f * M[col][j];
            b[row] -= f * b[col];
        }
    }
    return {true, std::move(b)};
}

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
        if (choices[info_set] != 0) {
            assert(choices[info_set] == static_cast<int>(child_ids.size()));
        }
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

        auto dfs = [&](auto &self, int u, int s1, int s2, double cprob) -> void {
            const auto &nd = nodes[u];
            if (nd.type == NodeType::TERMINAL) {
                leaves.push_back({s1, s2, cprob * nd.payoff});
                return;
            }
            if (nd.type == NodeType::CHANCE) {
                for (const auto &edge : nd.children) {
                    self(self, edge.to, s1, s2, cprob * edge.prob);
                }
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
                    self(self, nd.children[a].to, sf.p1_seq_base[h] + a, s2, cprob);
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
                    self(self, nd.children[b].to, s1, sf.p2_seq_base[h] + b, cprob);
                }
            }
        };

        dfs(dfs, root, 0, 0, 1.0);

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
            for (int a = 0; a < p1_choices[h]; ++a) {
                sf.E[idx + 1][sf.p1_seq_base[h] + a] = 1.0;
            }
        }

        sf.F[0][0] = 1.0;
        sf.f[0] = 1.0;
        for (int idx = 0; idx < static_cast<int>(sf.p2_infoset_order.size()); ++idx) {
            int h = sf.p2_infoset_order[idx];
            sf.F[idx + 1][sf.p2_parent_seq[h]] = -1.0;
            for (int b = 0; b < p2_choices[h]; ++b) {
                sf.F[idx + 1][sf.p2_seq_base[h] + b] = 1.0;
            }
        }

        sf.A_seq.assign(sf.m1, std::vector<double>(sf.m2, 0.0));
        for (const auto &lf : leaves) {
            sf.A_seq[lf.s1][lf.s2] += lf.w;
        }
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

        std::vector<int> basis(R);
        for (int i = 0; i < R1; ++i) basis[i] = col_art + i;
        for (int i = 0; i < M2; ++i) basis[R1 + i] = col_s + i;

        auto pivot_op = [&](int row, int col) {
            double inv = 1.0 / tab[row][col];
            for (int j = 0; j <= rhs_col; ++j) {
                if (std::abs(tab[row][j]) > 1e-15) tab[row][j] *= inv;
                else tab[row][j] = 0.0;
            }
            tab[row][col] = 1.0;
            for (int i = 0; i <= R; ++i) {
                if (i == row || std::abs(tab[i][col]) <= 1e-15) continue;
                double f = tab[i][col];
                for (int j = 0; j <= rhs_col; ++j) {
                    if (std::abs(tab[row][j]) > 1e-15) {
                        tab[i][j] -= f * tab[row][j];
                    }
                }
                tab[i][col] = 0.0;
            }
        };

        // Hybrid Dantzig + Bland-on-stall Simplex guaranteeing finite termination on degenerate trees.
        auto run_simplex = [&](int active_cols) {
            constexpr double EPS = 1e-9;
            int stall = 0;
            double last_rhs = tab[R][rhs_col];
            for (int iter = 0; iter < 200000; ++iter) {
                bool use_bland = (stall >= 24);
                int col = -1;
                if (use_bland) {
                    for (int j = 0; j < active_cols; ++j) {
                        if (tab[R][j] < -EPS) {
                            col = j;
                            break;
                        }
                    }
                } else {
                    double best_c = -EPS;
                    for (int j = 0; j < active_cols; ++j) {
                        if (tab[R][j] < best_c) {
                            best_c = tab[R][j];
                            col = j;
                        }
                    }
                }
                if (col == -1) break;

                int row = -1;
                double best_ratio = std::numeric_limits<double>::infinity();
                for (double piv_thresh : {1e-10, 1e-12}) {
                    for (int i = 0; i < R; ++i) {
                        if (tab[i][col] > piv_thresh) {
                            double r = std::max(0.0, tab[i][rhs_col]) / tab[i][col];
                            if (r < best_ratio - 1e-12 ||
                                (std::abs(r - best_ratio) <= 1e-12 &&
                                 (row == -1 || basis[i] < basis[row]))) {
                                best_ratio = r;
                                row = i;
                            }
                        }
                    }
                    if (row != -1) break;
                }
                assert(row != -1 && "SequenceFormGame LP unbounded");

                pivot_op(row, col);
                basis[row] = col;

                if (tab[R][rhs_col] > last_rhs + 1e-11) {
                    last_rhs = tab[R][rhs_col];
                    stall = 0;
                } else {
                    ++stall;
                }
            }
        };

        // Phase I: minimize sum of artificial variables on rows 0..R1-1
        for (int i = 0; i < R1; ++i) tab[R][col_art + i] = 1.0;
        for (int i = 0; i < R1; ++i) {
            for (int j = 0; j <= rhs_col; ++j) tab[R][j] -= tab[i][j];
        }
        run_simplex(rhs_col);
        assert(std::abs(tab[R][rhs_col]) < 1e-5 && "SequenceFormGame Phase I infeasible");

        // Drive any zero-valued artificial variable out of the basis before Phase II
        for (int i = 0; i < R; ++i) {
            if (basis[i] >= col_art) {
                int piv_col = -1;
                double best_abs = 1e-9;
                for (int j = 0; j < col_art; ++j) {
                    if (std::abs(tab[i][j]) > best_abs) {
                        best_abs = std::abs(tab[i][j]);
                        piv_col = j;
                    }
                }
                if (piv_col != -1) {
                    pivot_op(i, piv_col);
                    basis[i] = piv_col;
                }
            }
        }

        // Phase II: minimize -q_0 = -q_0^+ + q_0^- (so tab[R][rhs_col] = max q_0 = V)
        std::fill(tab[R].begin(), tab[R].end(), 0.0);
        tab[R][col_qp] = -1.0;
        tab[R][col_qm] = 1.0;
        for (int i = 0; i < R; ++i) {
            double cb = 0.0;
            if (basis[i] == col_qp) cb = -1.0;
            else if (basis[i] == col_qm) cb = 1.0;
            if (cb != 0.0) {
                for (int j = 0; j < col_art; ++j) tab[R][j] -= cb * tab[i][j];
                tab[R][rhs_col] -= cb * tab[i][rhs_col];
            }
        }
        run_simplex(col_art);

        std::vector<double> x(M1, 0.0), y(M2, 0.0);
        for (int i = 0; i < R; ++i) {
            if (basis[i] < M1) x[basis[i]] = std::max(0.0, tab[i][rhs_col]);
        }
        for (int k = 0; k < M2; ++k) {
            y[k] = std::max(0.0, tab[R][col_s + k]);
        }

        // Recover behavioral strategies b(h, a) = realization(h, a) / realization(parent(h))
        SequenceFormSolution sol;
        sol.value = tab[R][rhs_col];
        sol.behavioral_p1.resize(p1_choices.size());
        for (int h = 0; h < static_cast<int>(p1_choices.size()); ++h) {
            int k = p1_choices[h];
            if (k <= 0) continue;
            sol.behavioral_p1[h].assign(k, 1.0 / k);
            if (sf.p1_seq_base[h] != -1) {
                double p_mass = x[sf.p1_parent_seq[h]];
                if (p_mass > 1e-11) {
                    double s = 0.0;
                    for (int a = 0; a < k; ++a) {
                        sol.behavioral_p1[h][a] = x[sf.p1_seq_base[h] + a] / p_mass;
                        s += sol.behavioral_p1[h][a];
                    }
                    if (s > 1e-12) {
                        for (double &v : sol.behavioral_p1[h]) v /= s;
                    }
                }
            }
        }

        sol.behavioral_p2.resize(p2_choices.size());
        for (int h = 0; h < static_cast<int>(p2_choices.size()); ++h) {
            int k = p2_choices[h];
            if (k <= 0) continue;
            sol.behavioral_p2[h].assign(k, 1.0 / k);
            if (sf.p2_seq_base[h] != -1) {
                double p_mass = y[sf.p2_parent_seq[h]];
                if (p_mass > 1e-11) {
                    double s = 0.0;
                    for (int b = 0; b < k; ++b) {
                        sol.behavioral_p2[h][b] = y[sf.p2_seq_base[h] + b] / p_mass;
                        s += sol.behavioral_p2[h][b];
                    }
                    if (s > 1e-12) {
                        for (double &v : sol.behavioral_p2[h]) v /= s;
                    }
                }
            }
        }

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

    if (m == 1 && n == 1) {
        return {{1.0}, {1.0}, A[0][0], B[0][0]};
    }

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
        double best1 = *std::max_element(Aq.begin(), Aq.end());
        double best2 = *std::max_element(pB.begin(), pB.end());
        return std::max(best1 - u1, best2 - u2);
    };

    auto lex_pivot = [&](std::vector<std::vector<double>> &T,
                         std::vector<int> &basis,
                         int n_rows,
                         int slack_start,
                         int enter_col) -> int {
        int best_r = -1;
        for (double thresh : {1e-10, 1e-12}) {
            for (int r = 0; r < n_rows; ++r) {
                if (T[r][enter_col] <= thresh) continue;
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
        for (int r = 0; r < n_rows; ++r) {
            if (r == best_r || std::abs(T[r][enter_col]) <= 1e-15) continue;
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
        for (int r = 0; r < n; ++r) {
            if (basis_P[r] < m) {
                double val = std::max(0.0, TP[r][rhs_col]);
                p[basis_P[r]] = val;
                sx += val;
            }
        }
        for (int r = 0; r < m; ++r) {
            if (basis_Q[r] >= m) {
                double val = std::max(0.0, TQ[r][rhs_col]);
                q[basis_Q[r] - m] = val;
                sy += val;
            }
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
    double sp = std::accumulate(p.begin(), p.end(), 0.0);
    double sq = std::accumulate(q.begin(), q.end(), 0.0);
    if (sp <= 1e-12 || sq <= 1e-12) return solve_matrix_game_full(A);
    for (double &v : p) v /= sp;
    for (double &v : q) v /= sq;

    if (!detail_slr::verify_zero_sum_solution(A, V, p, q, 1e-7)) {
        return solve_matrix_game_full(A);
    }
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

    double sum_x = std::accumulate(x.begin(), x.end(), 0.0);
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
    double sp = std::accumulate(p.begin(), p.end(), 0.0);
    double sq = std::accumulate(q.begin(), q.end(), 0.0);
    for (double &v : p) v /= sp;
    for (double &v : q) v /= sq;

    if (!detail_slr::verify_zero_sum_solution(A, V, p, q, 1e-7)) {
        return solve_matrix_game_full(A);
    }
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
            for (int j = 0; j < n; ++j) {
                assert(static_cast<int>(trans[i][j].size()) == n_states);
            }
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
                    for (int s = 0; s < n_states; ++s) {
                        val += beta * st.trans[i][j][s] * v[s];
                    }
                    M[i][j] = val;
                }
            }
            return solve_matrix_game_full(M);
        };

        auto eval_T = [&](const std::vector<double> &v) {
            std::vector<double> out(n_states);
            for (int k = 0; k < n_states; ++k) out[k] = eval_state(k, v).value;
            return out;
        };

        auto add_vec = [&](const std::vector<double> &a, const std::vector<double> &b) {
            std::vector<double> c(n_states);
            for (int k = 0; k < n_states; ++k) c[k] = a[k] + b[k];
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
                        for (int s = 0; s < n_states; ++s) {
                            IminusP[k][s] -= w * st.trans[i][j][s];
                        }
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
                                } else if (phi + 1e-13 < wc[k]) {
                                    return false;
                                }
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
                                } else if (phi - 1e-13 > uc[k]) {
                                    return false;
                                }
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
                    for (int k = 0; k < n_states; ++k) {
                        if (can_stop[k]) continue;
                        for (int s = 0; s < n_states; ++s) {
                            if (P_mat[k][s] > 1e-13 && can_stop[s]) can_stop[k] = true;
                        }
                    }
                }
                std::vector<int> idx;
                for (int k = 0; k < n_states; ++k) if (can_stop[k]) idx.push_back(k);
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
        std::vector<std::pair<double, int>> p1_deal;
        p1_deal.reserve(n_buckets);
        double inv_n = 1.0 / static_cast<double>(n_buckets);

        if (model == Model::LA_RELANCE) {
            int t_p1_fold = g.add_terminal(-1.0);
            int t_p2_fold = g.add_terminal(1.0);
            for (int i = 0; i < n_buckets; ++i) {
                std::vector<std::pair<double, int>> p2_deal;
                p2_deal.reserve(n_buckets);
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
                std::vector<std::pair<double, int>> chk_deal, bet_deal;
                chk_deal.reserve(n_buckets);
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
                std::vector<std::pair<double, int>> chk_deal, bet_deal;
                chk_deal.reserve(n_buckets);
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
        for (size_t h = 0; h < self_choices.size(); ++h) {
            action_ev[h].assign(self_choices[h], 0.0);
        }

        // Accumulate expected payoff of every (info_set, action) subtree weighted by opp * chance
        auto accum = [&](auto &self, int u, double reach) -> double {
            const auto &nd = nodes[u];
            if (nd.type == SequenceFormGame::NodeType::TERMINAL) return reach * nd.payoff;
            if (nd.type == SequenceFormGame::NodeType::CHANCE) {
                double tot = 0.0;
                for (const auto &e : nd.children) tot += self(self, e.to, reach * e.prob);
                return tot;
            }
            bool is_self = (nd.type == SequenceFormGame::NodeType::PLAYER1) == p1_best_responding;
            if (!is_self) {
                double tot = 0.0;
                for (int a = 0; a < static_cast<int>(nd.children.size()); ++a) {
                    tot += self(self, nd.children[a].to, reach * opp_behav[nd.info_set][a]);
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
        std::vector<double> opp_seq(m_opp, 0.0);
        opp_seq[0] = 1.0;
        for (int h : opp_order) {
            double pm = opp_seq[opp_parent[h]];
            for (int a = 0; a < opp_ch[h]; ++a) {
                opp_seq[opp_base[h] + a] = pm * opp_behav[h][a];
            }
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

} // namespace cpgame
