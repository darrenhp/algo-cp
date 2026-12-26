#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 零和博弈与最优混合策略。
namespace cp {

struct MatrixGameSolution {
    double value = 0.0;
    std::vector<double> p;
    std::vector<double> q;
};

struct DominanceResult {
    std::vector<int> rows, cols;
    std::vector<std::vector<double>> A_reduced;
};

// 反复删去受其他纯策略弱支配的行、列，重复策略保留较小编号。返回缩小的矩阵和原始 0 基行列号。
inline DominanceResult reduce_dominated_zero_sum(const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    auto rows = std::views::iota(0, m) | std::ranges::to<std::vector>();
    auto cols = std::views::iota(0, n) | std::ranges::to<std::vector>();

    constexpr double EPS = 1e-11;
    bool changed = true;
    while (changed) {
        changed = false;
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

// 求非空零和收益矩阵的博弈值和双方最优策略。p、q 按原行列顺序给出选择概率。
// 先找纯策略鞍点，找不到时再删去受支配策略并用单纯形法求混合策略。
inline MatrixGameSolution solve_matrix_game_full(const std::vector<std::vector<double>> &A_in) {
    int orig_m = static_cast<int>(A_in.size());
    int orig_n = static_cast<int>(A_in[0].size());
    assert(orig_m > 0 && orig_n > 0);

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
    // 整体平移到正收益后可用博弈值的倒数构造线性规划，求出策略后再还原收益。
    double shift = (min_val <= 1.0) ? (1.0 - min_val) : 0.0;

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

    // 消除浮点误差，使非零策略向量的概率和为 1。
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

// 求行玩家仅有两个动作的零和矩阵博弈。最大化各列期望收益的下包络，并用紧约束列恢复列策略。
inline MatrixGameSolution solve_2xn_envelope(const std::vector<double> &r0,
                                             const std::vector<double> &r1) {
    int n = static_cast<int>(r0.size());
    assert(static_cast<int>(r1.size()) == n && n >= 1);
    // 在 [0,1] 上，f_j(p) = (r0[j] - r1[j]) * p + r1[j]。
    // 三分搜索避免了包络线上共线点的特殊处理。
    double lo = 0.0, hi = 1.0;
    // 以概率 p 选第一行时，求对方选择最不利列后我方仍能保证的收益。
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
        // 让两列的加权斜率为零，即 q·s1 + (1−q)·s2 = 0，使两行的期望收益相同。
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

// 用虚拟对局近似求零和矩阵博弈的混合策略。iters 须为正，value 为双方经验分布下的期望收益。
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

struct ShapleyStochasticGame {
    struct State {
        int m, n;
        std::vector<std::vector<double>> reward;
        std::vector<std::vector<std::vector<double>>> trans;
    };

    int n_states;
    std::vector<State> states;

    // 为随机博弈分配编号在 [0,n_states_) 的状态，求解前须逐个设置收益和转移。
    explicit ShapleyStochasticGame(int n_states_) : n_states(n_states_), states(n_states_) {}

    // 设置状态 k 下各动作对的行玩家收益和转移。trans[i][j][s] 为转到状态 s 的概率，剩余概率表示终止。
    void set_state(int k, std::vector<std::vector<double>> reward,
                   std::vector<std::vector<std::vector<double>>> trans) {
        int m = static_cast<int>(reward.size());
        int n = static_cast<int>(reward[0].size());
        states[k] = {m, n, std::move(reward), std::move(trans)};
    }

    // 用价值迭代估计各状态的总收益和双方策略。每个动作对的继续概率都小于 1 时保证收敛。
    // 最大价值变化小于 tol 或达到 max_iter 即停止，返回最后一轮结果。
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

// 在闭区间 [xL,xR]、[yL,yR] 上近似求 max_x min_y A(x,y)，要求收益对 x 凹、对 y 凸。
// 返回 {收益,{x,y}}，其中 y 是对该 x 的最小化应答。
template <class Payoff>
inline std::pair<double, std::pair<double, double>> solve_concave_convex_game(
    double xL, double xR, double yL, double yR, Payoff A, int outer_it = 70, int inner_it = 70) {
    // 固定 x 后三分寻找使收益最小的 y，同时返回该收益。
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
    std::vector<int> p1_choices;
    std::vector<int> p2_choices;

    // 添加终局并返回从 0 开始的节点编号，payoff 是玩家一的收益。
    int add_terminal(double payoff) {
        int id = static_cast<int>(nodes.size());
        nodes.push_back({NodeType::TERMINAL, -1, payoff, {}});
        return id;
    }
    // 添加机会节点并返回编号。每条分支为 {概率,子节点编号}，概率和应为 1。
    int add_chance(std::vector<std::pair<double, int>> branches) {
        int id = static_cast<int>(nodes.size());
        Node nd{NodeType::CHANCE, -1, 0.0, {}};
        for (int i = 0; i < static_cast<int>(branches.size()); ++i) {
            nd.children.push_back({i, branches[i].second, branches[i].first});
        }
        nodes.push_back(std::move(nd));
        return id;
    }
    // 添加决策节点并返回编号，is_p1 指明是否由玩家一选择。
    // 信息集从 0 编号，同一玩家同一信息集的动作数和顺序须一致，child_ids 按动作排列。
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

    // 枚举双方完整纯策略，将以 root 为根的博弈树化为零和矩阵，求博弈值及纯策略上的混合概率。
    // 策略数随信息集数量呈指数增长，只适用于小树。
    MatrixGameSolution solve(int root) const {
        // 为每个信息集选定一个动作，按信息集编号依次展开所有纯策略。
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

        // 固定双方纯策略后求节点 u 的期望收益，机会节点按分支概率加权。
        auto eval = [&](auto &&self, int u, const std::vector<int> &s1, const std::vector<int> &s2) -> double {
            const auto &nd = nodes[u];
            if (nd.type == NodeType::TERMINAL) return nd.payoff;
            if (nd.type == NodeType::CHANCE) {
                double ans = 0.0;
                for (const auto &e : nd.children) ans += e.prob * self(self, e.to, s1, s2);
                return ans;
            }
            int a = (nd.type == NodeType::PLAYER1) ? s1[nd.info_set] : s2[nd.info_set];
            return self(self, nd.children[a].to, s1, s2);
        };

        std::vector<std::vector<double>> A(m, std::vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = eval(eval, root, S1[i], S2[j]);
        return solve_matrix_game_full(A);
    }
};

}
