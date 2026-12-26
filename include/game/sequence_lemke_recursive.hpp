#pragma once
#include "general_sum_coalitional.hpp"
#include "lp_simplex.hpp"
#include "zero_sum_complete.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <functional>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 序列形式、互补问题与递归博弈。
namespace cp {

namespace detail_slr {

using cp::solve_square_linear;

// 已知 p、q 为合法概率分布，检查行策略能否保底 V、列策略能否把对方收益压到 V，允许误差 tol。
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

}

struct SequenceFormSolution {
    double value = 0.0;
    std::vector<std::vector<double>> behavioral_p1;
    std::vector<std::vector<double>> behavioral_p2;
};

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
        int m1 = 1, m2 = 1;
        int r1 = 1, r2 = 1;
        std::vector<std::vector<double>> E, F, A_seq;
        std::vector<double> e, f;
        std::vector<int> p1_infoset_order, p2_infoset_order;
        std::vector<int> p1_parent_seq, p2_parent_seq;
        std::vector<int> p1_seq_base, p2_seq_base;
    };

    std::vector<Node> nodes;
    std::vector<int> p1_choices;
    std::vector<int> p2_choices;

    // 添加玩家一收益为 payoff 的终局并返回 0 基节点编号，玩家二的收益为其相反数。
    int add_terminal(double payoff) {
        int id = static_cast<int>(nodes.size());
        nodes.push_back({NodeType::TERMINAL, -1, payoff, {}});
        return id;
    }

    // 按 {概率,子节点编号} 添加机会节点并返回编号，分支列表须非空且概率和为 1。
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

    // 为指定玩家添加决策节点并返回编号。信息集和动作从 0 开始，同一玩家同一信息集须有相同的动作顺序。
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

    // 把有完美记忆的博弈树转成序列形式，生成双方实现计划的流量约束和含机会概率的收益矩阵。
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

        // 记录到节点 u 时双方各自最后的行动序列 s1、s2，沿途只把机会分支的概率乘入 cprob。
        auto dfs = [&](auto &&self, int u, int s1, int s2, double cprob) -> void {
            const auto &nd = nodes[u];
            if (nd.type == NodeType::TERMINAL) {
                leaves.push_back({s1, s2, cprob * nd.payoff});
                return;
            }
            if (nd.type == NodeType::CHANCE) {
                for (const auto &edge : nd.children) self(self, edge.to, s1, s2, cprob * edge.prob);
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

        // 空序列的实现概率为 1。每个信息集各动作的实现概率之和等于对应父序列的实现概率。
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

    // 用序列形式的线性规划求双人零和博弈值及各信息集的行为策略。root 须传入实际根节点编号。
    SequenceFormSolution solve(int root = 0) const {
        SequenceFormData sf = build_sequence_form(root);
        const int M1 = sf.m1, M2 = sf.m2, R1 = sf.r1, R2 = sf.r2;
        const int R = R1 + M2;

        // 以 x 表示玩家一的实现计划，将可正可负的对偶变量拆成两个非负变量之差。
        const int col_x = 0;
        const int col_qp = M1;
        const int col_qm = M1 + R2;
        const int col_s = M1 + 2 * R2;
        const int col_art = M1 + 2 * R2 + M2;
        const int rhs_col = col_art + R1;

        std::vector<std::vector<double>> tab(R + 1, std::vector<double>(rhs_col + 1, 0.0));

        for (int i = 0; i < R1; ++i) {
            for (int j = 0; j < M1; ++j) tab[i][col_x + j] = sf.E[i][j];
            tab[i][col_art + i] = 1.0;
            tab[i][rhs_col] = sf.e[i];
        }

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

        for (int i = 0; i < R1; ++i) tab[R][col_art + i] = 1.0;
        for (int i = 0; i < R1; ++i) {
            for (int j = 0; j <= rhs_col; ++j) tab[R][j] -= tab[i][j];
        }
        // 两阶段都要更新单纯形表和基变量，关闭断言时也要执行。
        [[maybe_unused]] const bool bounded1 = TwoPhaseSimplex::run_simplex(tab, basis, rhs_col);
        assert(bounded1 && "SequenceFormGame LP unbounded");
        assert(std::abs(tab[R][rhs_col]) < 1e-5 && "SequenceFormGame Phase I infeasible");

        TwoPhaseSimplex::drive_out_artificial(tab, basis, col_art);

        std::vector<double> cost(col_art, 0.0);
        cost[col_qp] = -1.0;
        cost[col_qm] = 1.0;
        TwoPhaseSimplex::set_objective(tab, basis, cost, col_art);
        [[maybe_unused]] const bool bounded2 = TwoPhaseSimplex::run_simplex(tab, basis, col_art);
        assert(bounded2 && "SequenceFormGame Phase II unbounded");

        // 从基变量读取玩家一的实现概率，从松弛变量的检验数读取玩家二的实现概率。
        std::vector<double> x(M1, 0.0), y(M2, 0.0);
        for (int i = 0; i < R; ++i) if (basis[i] < M1) x[basis[i]] = std::max(0.0, tab[i][rhs_col]);
        for (int k = 0; k < M2; ++k) y[k] = std::max(0.0, tab[R][col_s + k]);

        // 用动作序列的实现概率除以父序列概率，恢复各信息集的条件策略，未到达处默认均匀选择。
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

// 用 Lemke–Howson 互补枢轴法寻找双矩阵博弈的一组纳什均衡，A、B 分别为行、列玩家的收益。
// 若所有路径都失败，退回 A 的零和解，此时不保证是原博弈的均衡。
inline NashEquilibrium lemke_howson_nash(const std::vector<std::vector<double>> &A,
                                         const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size());
    assert(m > 0);
    int n = static_cast<int>(A[0].size());
    assert(n > 0 && static_cast<int>(B.size()) == m && static_cast<int>(B[0].size()) == n);

    if (m == 1 && n == 1) return {{1.0}, {1.0}, A[0][0], B[0][0]};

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

    // 计算两方当前期望收益，并返回单方改用最佳应答最多能增加的收益。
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

    // 按字典序比值检验选择离基行，换基后返回离基变量的标签，无可用主元时返回 −1。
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

                // 比较归一化后的两行在第 c 列的值，超出相对误差时才决定次序。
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

    // 轮流尝试各个初始缺失标签，在两张表间交替换基，直到该标签重新出现。
    for (int k0 = 0; k0 < L; ++k0) {
        std::vector<std::vector<double>> TP(n, std::vector<double>(rhs_col + 1, 0.0));
        std::vector<int> basis_P(n);
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < m; ++i) TP[j][i] = Bp[i][j];
            TP[j][m + j] = 1.0;
            TP[j][rhs_col] = 1.0;
            basis_P[j] = m + j;
        }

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
    auto ms = solve_matrix_game_full(A);
    double u1 = 0.0, u2 = 0.0;
    eval_regret(ms.p, ms.q, u1, u2);
    return {ms.p, ms.q, u1, u2};
}

// 双方所有纯策略都等收益时，V = 1 / (1^T A^-1 1),  p^T = V * 1^T A^-1,  q = V * A^-1 1.
// 对非奇异方阵尝试用线性方程组求零和博弈值和双方策略，条件不满足或校验失败时改用通用求解器。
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

// 只给出非空对角线，求其余元素为零的矩阵博弈。非零且同号时按倒数配比，否则博弈值为 0。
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

// 对上三角或下三角收益矩阵用代入法求零和博弈解，策略无效时改用通用求解器。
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

// 按行列策略的对称轨道压缩收益矩阵，每个新元素取对应子矩阵的均值。轨道须分别构成原行列的 0 基划分。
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

// 在压缩后的零和博弈中求解，再将概率均分回各轨道的原策略。调用方须保证给出的轨道确实保持博弈对称性。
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

struct EverettSolution {
    std::vector<double> values;
    std::vector<std::vector<double>> eps_optimal_p;
    std::vector<std::vector<double>> eps_optimal_q;
};

struct EverettRecursiveGame {
    struct State {
        int m = 0, n = 0;
        std::vector<std::vector<double>> reward;
        std::vector<std::vector<std::vector<double>>> trans;
    };

    int n_states = 0;
    std::vector<State> states;

    // 创建含 n_states_ 个非终止状态的递归博弈。状态编号为 [0,n_states_)，永不终止时收益为零。
    explicit EverettRecursiveGame(int n_states_) : n_states(n_states_), states(n_states_) {
        assert(n_states > 0);
    }

    // 设置状态 k 下每对动作的即时收益期望及转移概率。trans[i][j][s] 为继续到状态 s 的概率。
    // 未转移的概率表示终止，reward[i][j] 应已计入相应终局的概率权重。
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

    // 估计递归零和博弈各状态的值和双方平稳策略。tol 控制价值迭代停止条件，eps 是目标策略误差。
    // 迭代次数有限，未达到目标精度时仍返回最后的候选策略。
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

        // 以 v 估计后续收益，在状态 k 解一次矩阵博弈，beta 只折扣继续部分。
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

        // 对所有状态同时应用一次不折扣的价值更新算子。
        auto eval_T = [&](const std::vector<double> &v) {
            std::vector<double> out(n_states); for (int k = 0; k < n_states; ++k) out[k] = eval_state(k, v).value;
            return out;
        };

        // 将每个状态的正、负两部分合并为完整的价值向量。
        auto add_vec = [&](const std::vector<double> &a, const std::vector<double> &b) {
            std::vector<double> c(n_states); for (int k = 0; k < n_states; ++k) c[k] = a[k] + b[k];
            return c;
        };

        // 固定当前局部最优策略，联立 (I−P)v=r 直接估值。矩阵奇异时放弃这次更新。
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

        // 固定非正部分 u，从零向上逼近各状态的非负部分 w。
        auto solve_pos_part = [&](const std::vector<double> &u) {
            std::vector<double> w(n_states, 0.0);
            for (int it = 0; it < max_iter; ++it) {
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
                        // 检查增大 w 后各变动坐标是否仍严格低于下一步更新值，用于限制步长。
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

                auto tv = eval_T(add_vec(w, u));
                double diff = 0.0;
                for (int k = 0; k < n_states; ++k) {
                    diff = std::max(diff, std::abs(std::max(0.0, tv[k]) - w[k]));
                }
                if (diff < tol) break;
            }
            return w;
        };

        // 固定非负部分 w，从零向下逼近各状态的非正部分 u。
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
                        // 检查减小 u 后各变动坐标是否仍严格高于下一步更新值，用于限制步长。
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

        // 在折扣系数 beta 下交替改进双方策略，得到原递归博弈的候选平稳策略。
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

        // 固定一方策略并让对手尽量改善自身收益，估计各状态下玩家一的收益。永不终止按零处理。
        auto eval_mdp_zero_stop = [&](const std::vector<std::vector<double>> &strat, bool is_p1) {
            std::vector<double> val(n_states, 0.0);
            std::vector<int> act(n_states, 0);

            // 给定对方在各状态的纯动作，只对可达终止条件的状态解线性方程组，其余状态价值取零。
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

            // 根据当前价值，逐状态为未固定策略的一方选取初始纯动作。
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

            // 分别测试双方策略面对最佳应答时的损失，超过目标误差就尝试更接近 1 的折扣系数。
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

struct UniformPokerSolution {
    double value = 0.0;
    double p2_call_threshold = 0.0;
    double p1_bluff_threshold = 0.0;
    double p1_value_threshold = 0.0;
};

// 玩家一可弃牌或下注的均匀牌力模型中，求玩家一的博弈值以及双方下注、跟注阈值，下注额 beta>0。
inline UniformPokerSolution solve_uniform_poker_check_bet(double beta) {
    assert(beta > 0.0);
    double b = beta / (beta + 2.0);
    double a = b - b * b;
    double value = -b * b;
    return {value, b, a, b};
}

// 玩家一可过牌摊牌或下注时，求均匀牌力模型的博弈值、跟注阈值以及诈唬和价值下注阈值。
inline UniformPokerSolution solve_uniform_poker_check_or_bet(double beta) {
    assert(beta > 0.0);
    double denom = (beta + 1.0) * (beta + 4.0);
    double a = beta / denom;
    double b = beta * (beta + 3.0) / denom;
    double c = 0.5 * (1.0 + b);
    return {a, b, a, c};
}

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

    // 把均匀牌力分成至少两个等概率区间。beta 为正的下注额，未指定正的加注额时沿用 beta。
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

    // 根据 0 基牌力区间编号计算摊牌时玩家一的净收益。编号较大者赢得 stake，同一区间按平局计。
    static double interval_showdown(int i, int j, double stake) {
        if (i > j) return stake;
        if (i < j) return -stake;
        return 0.0;
    }

    // 按选定的下注规则构造离散扑克博弈树，用 root_out 传回发牌机会节点的编号。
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

    // 求离散扑克博弈的均衡候选，并用双方最佳应答检查最大单边改进收益 max_exploitability。
    SolveResult solve() const {
        int root = -1;
        SequenceFormGame g = build_tree(root);
        auto sol = g.solve(root);

        double max_p1_br = best_response_value(g, root, sol.behavioral_p2, true);
        double min_p2_br = best_response_value(g, root, sol.behavioral_p1, false);
        double exploit = std::max(max_p1_br - sol.value, sol.value - min_p2_br);
        return {sol.value, std::move(sol), std::max(0.0, exploit)};
    }

    // 对固定的对手行为策略计算最佳应答。始终返回玩家一的收益，玩家一应答时取最大，玩家二应答时取最小。
    static double best_response_value(const SequenceFormGame &g,
                                      int root,
                                      const std::vector<std::vector<double>> &opp_behav,
                                      bool p1_best_responding) {
        const auto &nodes = g.nodes;
        const auto &self_choices = p1_best_responding ? g.p1_choices : g.p2_choices;
        std::vector<std::vector<double>> action_ev(self_choices.size());
        for (size_t h = 0; h < self_choices.size(); ++h) action_ev[h].assign(self_choices[h], 0.0);

        // 沿机会和对手分支累积到达概率，遇到己方决策点即停止。实际最佳应答由下方序列 DP 计算。
        auto accum = [&](auto &&self, int u, double reach) -> double {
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
            // 多阶段博弈中按信息集的逆拓扑序传播。
            return 0.0;
        };
        (void)accum;

        auto sf = g.build_sequence_form(root);
        const auto &opp_order = p1_best_responding ? sf.p2_infoset_order : sf.p1_infoset_order;
        const auto &opp_parent = p1_best_responding ? sf.p2_parent_seq : sf.p1_parent_seq;
        const auto &opp_base = p1_best_responding ? sf.p2_seq_base : sf.p1_seq_base;
        const auto &opp_ch = p1_best_responding ? g.p2_choices : g.p1_choices;

        // 按父序列在前的顺序，把对手的行为策略转为各行动序列的实现概率。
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
        // 从最后的信息集往前选最佳动作，把其收益累加到父序列，最终读取空序列的收益。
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

    // 用正整数 grid 划分牌力区间，数值检验弃牌或下注模型的阈值策略。
    // 返回估计收益与给定博弈值之差的绝对值、双方单边改进收益三者的最大值。
    static double verify_la_relance_integral(double beta,
                                             const UniformPokerSolution &sol,
                                             int grid = 1000) {
        double a = sol.p1_bluff_threshold;
        double b = sol.p2_call_threshold;
        double c = sol.p1_value_threshold;
        double dy = 1.0 / grid;

        // 玩家一用低牌诈唬、高牌下注，中间牌弃牌。
        auto p1_bets = [&](double x) { return x <= a || x >= c; };
        // 玩家二仅在牌力达到阈值 b 时跟注。
        auto p2_calls = [&](double y) { return y >= b; };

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

    // 用正整数 grid 划分牌力区间，数值检验过牌或下注模型的阈值策略。返回收益误差与双方单边改进收益的最大值。
    static double verify_check_or_bet_integral(double beta,
                                               const UniformPokerSolution &sol,
                                               int grid = 1000) {
        double a = sol.p1_bluff_threshold;
        double b = sol.p2_call_threshold;
        double c = sol.p1_value_threshold;
        double dy = 1.0 / grid;

        // 玩家一用低牌诈唬、高牌下注，中间牌直接摊牌。
        auto p1_bets = [&](double x) { return x <= a || x >= c; };
        // 玩家二面对下注时仅在牌力达到阈值 b 才跟注。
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

}
