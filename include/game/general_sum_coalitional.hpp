#pragma once
#include <bit>
#include "lp_simplex.hpp"
#include "zero_sum_complete.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 非零和博弈与合作博弈。
namespace cp {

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

struct ExtensiveGeneralSumTree {
    enum class Type { TERMINAL, CHANCE, P1, P2 };
    struct Node {
        Type type;
        double u1 = 0.0, u2 = 0.0;
        std::vector<std::pair<double, int>> children;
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
        auto dfs = [&](auto &&self, int u) -> std::pair<double, double> {
            const auto &nd = nodes[u];
            if (nd.type == Type::TERMINAL) return {nd.u1, nd.u2};
            if (nd.type == Type::CHANCE) {
                double s1 = 0.0, s2 = 0.0;
                for (auto [pr, v] : nd.children) {
                    auto [a, b] = self(self, v);
                    s1 += pr * a;
                    s2 += pr * b;
                }
                return {s1, s2};
            }
            std::pair<double, double> best = self(self, nd.children[0].second);
            for (size_t i = 1; i < nd.children.size(); ++i) {
                auto cur = self(self, nd.children[i].second);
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
        return dfs(dfs, root);
    }
};

struct DuopolyOutcome { double q1, q2, profit1, profit2; };

inline DuopolyOutcome solve_cournot(double alpha, double beta, double c1, double c2) {
    double q1 = std::max(0.0, (alpha - 2.0 * c1 + c2) / (3.0 * beta));
    double q2 = std::max(0.0, (alpha - 2.0 * c2 + c1) / (3.0 * beta));
    double p = std::max(0.0, alpha - beta * (q1 + q2));
    return {q1, q2, (p - c1) * q1, (p - c2) * q2};
}

inline DuopolyOutcome solve_stackelberg(double alpha, double beta, double c1, double c2) {
    double q1 = std::max(0.0, (alpha - 2.0 * c1 + c2) / (2.0 * beta));
    double q2 = std::max(0.0, (alpha - c2 - beta * q1) / (2.0 * beta));
    double p = std::max(0.0, alpha - beta * (q1 + q2));
    return {q1, q2, (p - c1) * q1, (p - c2) * q2};
}

inline std::pair<double, double> solve_bertrand_differentiated(
    double a, double b, double d, double c1, double c2) {
    double denom = 4.0 * b * b - d * d;
    double p1 = (2.0 * b * (a + b * c1) + d * (a + b * c2)) / denom;
    double p2 = (2.0 * b * (a + b * c2) + d * (a + b * c1)) / denom;
    return {p1, p2};
}

inline std::pair<double, double> nash_bargaining_ntu(
    const std::vector<std::pair<double, double>> &feasible_vertices,
    std::pair<double, double> threat) {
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

struct CoalitionalGame {
    int n;
    std::vector<double> v;

    explicit CoalitionalGame(int n_) : n(n_), v(1 << n_, 0.0) {
        assert(n >= 1 && n <= 20);
    }

    std::vector<double> shapley_value() const {
        std::vector<double> fact(n + 1, 1.0); for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
        std::vector<double> phi(n, 0.0);
        int full = (1 << n) - 1;
        // 全体联盟没有可加入的玩家，跳过它以免访问负数阶乘。
        for (int mask = 0; mask < full; ++mask) {
            int sz = std::popcount(static_cast<unsigned>(mask));
            double w = fact[sz] * fact[n - 1 - sz] / fact[n];
            for (int i = 0; i < n; ++i) if (!((mask >> i) & 1)) phi[i] += w * (v[mask | (1 << i)] - v[mask]);
        }
        return phi;
    }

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

    // 可把双方选择建模为零和矩阵博弈。
    std::pair<bool, std::vector<double>> least_core_or_nucleolus_init() const {
        int full = (1 << n) - 1;
        double base = 0.0;
        for (int i = 0; i < n; ++i) base += v[1 << i];
        double R = v[full] - base;
        if (R < -1e-9) return {false, {}};
        if (std::abs(R) <= 1e-11) {
            std::vector<double> x(n); for (int i = 0; i < n; ++i) x[i] = v[1 << i];
            return {is_in_core(x), x};
        }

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

    std::vector<double> nucleolus(int outer_rounds = 60) const {
        auto [ok, x] = least_core_or_nucleolus_init();
        int full = (1 << n) - 1;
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

}
