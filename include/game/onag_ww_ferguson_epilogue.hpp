#pragma once
#include "general_sum_coalitional.hpp"
#include "partizan_thermograph.hpp"
#include "zero_sum_complete.hpp"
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

// 组合博弈与策略计算补充。
namespace cp {

struct CompoundGameEngine {
    int n = 0;
    std::vector<std::vector<int>> adj;
    std::vector<int> rem_norm, rem_mis, susp_norm, susp_mis;

    // 建立含 n_ 个局面的组合游戏图，顶点编号从 0 开始，至少有一个局面。
    explicit CompoundGameEngine(int n_) : n(n_), adj(n_) { assert(n >= 1); }

    // 添加一步转移 u → v，所有边必须组成有向无环图。
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n && u != v);
        adj[u].push_back(v);
    }

    // 逆拓扑预处理正常与反常玩法下的两种结束步数。加边后重新调用，再查询各类组合。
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

        // 计算每个状态在指定规则下的步数。最先结束型取速胜或拖败，全部结束型取拖胜或速败。
        auto eval_dp = [&](bool misere, bool continued) {
            std::vector<int> dp(n, 0);
            int good_child_par = misere ? 1 : 0;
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

    // 各分量每轮都走一步，任一分量结束则全局结束，判断走出最后一步者获胜时先手能否赢。
    bool conjunctive_normal_wins(const std::vector<int> &comps) const {
        if (comps.empty()) return false;
        int mn = rem_norm[comps[0]];
        for (int u : comps) mn = std::min(mn, rem_norm[u]);
        return (mn & 1) == 1;
    }

    // 任一分量结束则全局结束，判断走出最后一步者输时先手能否赢。没有分量时先手胜。
    bool conjunctive_misere_wins(const std::vector<int> &comps) const {
        if (comps.empty()) return true;
        int mn = rem_mis[comps[0]];
        for (int u : comps) mn = std::min(mn, rem_mis[u]);
        return (mn & 1) == 0;
    }

    // 对所有未结束的分量同时走一步，直到全部结束，判断正常玩法的先手胜负。
    bool continued_normal_wins(const std::vector<int> &comps) const {
        int mx = 0;
        for (int u : comps) mx = std::max(mx, susp_norm[u]);
        return (mx & 1) == 1;
    }

    // 所有分量都结束才停，判断最后一步者输的玩法下先手能否获胜。
    bool continued_misere_wins(const std::vector<int> &comps) const {
        int mx = 0;
        for (int u : comps) mx = std::max(mx, susp_mis[u]);
        return (mx & 1) == 0;
    }

    // 每步任选非空的一组可走分量各走一步，判断正常玩法下是否有先手胜策。
    bool selective_normal_wins(const std::vector<int> &comps) const {
        for (int u : comps) if ((rem_norm[u] & 1) == 1) return true;
        return false;
    }
};

// 在 arena 内构造微小正博弈 Tiny(x)，参数和返回值均为局面编号。
inline int make_tiny(PartizanArena &arena, int x_id) {
    int neg_x = arena.neg(x_id);
    int r_child = arena.make_canonical({arena.ZERO}, {neg_x});
    return arena.make_canonical({arena.ZERO}, {r_child});
}

// 在 arena 内构造 Tiny(x) 的相反博弈 Miny(x)，返回局面编号。
inline int make_miny(PartizanArena &arena, int x_id) {
    return arena.neg(make_tiny(arena, x_id));
}

// 判断 Tiny 与 Miny 之和的符号。每项为 {正参数, 净系数}，返回 1、−1、0 分别表示正、负、零。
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

// 求 Mock Turtles 中仅第 n 枚棋子朝上时的 SG 值，位置从 0 开始，2n 须能用 64 位表示。
inline unsigned long long mock_turtles_sg(unsigned long long n) {
    unsigned long long twice = 2ULL * n;
    return (__builtin_popcountll(twice) & 1) ? twice : (twice + 1ULL);
}

// 给出 Mock Turtles 中所有朝上棋子的 0 基位置，判断先手是否必胜。
inline bool mock_turtles_first_wins(const std::vector<unsigned long long> &heads_0idx) {
    unsigned long long xr = 0;
    for (auto pos : heads_0idx) xr ^= mock_turtles_sg(pos);
    return xr != 0;
}

// 求 Acrostic Twins 在 0 基格点 (r,c) 的 SG 值，按两个坐标的尼姆和计算。
inline unsigned long long acrostic_twins_sg(unsigned long long r, unsigned long long c) {
    return r ^ c;
}

// 在偶数阶棋盘上逆推狐狸与鹅的胜负。
// 鹅从顶行出发，只能沿对角线向前移动。
struct FoxAndGeeseSolver {
    int N = 6;
    int num_geese = 3;
    std::vector<std::pair<int, int>> sq;
    std::vector<std::vector<int>> id_at;
    std::vector<std::vector<int>> goose_adj, fox_adj;

    // 为 4×4 或 6×6 棋盘预存可走格和双方的对角移动，鹅只能向行号增大的方向移动。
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

    // 判断顶行的鹅能否困住狐狸。狐狸起点为未被占用的 0 基深色格，默认狐狸先走。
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
        std::vector<int> memo(tot * 2, -1);
        // 检查目标格 x 是否已被任意一只鹅占据。
        auto occ = [&](const std::array<int, 3> &tp, int x) {
            return std::ranges::contains(tp | std::views::take(num_geese), x);
        };
        // 按鹅群位置、狐狸位置和行动方记忆化搜索，1 表示鹅群有必胜策略。
        auto dfs = [&](auto &&self, int tid, int f, int turn_g) -> int {
            int key = (tid * M + f) * 2 + turn_g;
            if (memo[key] != -1) return memo[key];
            const auto &tp = tuples[tid];
            if (turn_g) {
                for (int i = 0; i < num_geese; ++i) {
                    for (int nxt : goose_adj[tp[i]]) if (nxt != f && !occ(tp, nxt)) {
                        std::array<int, 3> nt = tp;
                        nt[i] = nxt;
                        std::ranges::sort(nt | std::views::take(num_geese));
                        if (self(self, t_id[nt], f, 0) == 1) return memo[key] = 1;
                    }
                }
                return memo[key] = 0;
            } else {
                for (int nf : fox_adj[f]) if (!occ(tp, nf)) {
                    if (self(self, tid, nf, 1) == 0) return memo[key] = 0;
                }
                return memo[key] = 1;
            }
        };
        std::array<int, 3> init_tp{};
        for (int i = 0; i < num_geese; ++i) init_tp[i] = i;
        return dfs(dfs, t_id[init_tp], id_at[fox_r][fox_c], geese_move_first ? 1 : 0) == 1;
    }
};

// 求凑十五游戏的最优结果及下一手数字。掩码第 i 位对应数字 i+1，第一项为玩家一视角的胜 1、平 0、负 −1，终局走法为 −1。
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
    // 检查已选数字中是否有三个不同数字之和为 15。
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

// 判断 n×n 棋盘上 Lewthwaite 游戏的先手胜负，空格坐标从 0 开始。
inline bool lewthwaite_first_wins(int n, int hole_r, int hole_c) {
    assert(n >= 1 && 0 <= hole_r && hole_r < n && 0 <= hole_c && hole_c < n);
    int N2 = n * n;
    // 求跳过指定格后的网格最大匹配数，skip_id 为 −1 时保留全部格子。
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
        // 从黑格 u 寻找一条增广路，必要时重新安排已有配对。
        auto dfs = [&](auto &&self, int u) -> bool {
            if (vis[u] == timer) return false;
            vis[u] = timer;
            for (int v : adj[u]) if (mt[v] == -1 || self(self, mt[v])) {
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
                    if (dfs(dfs, u)) ++match;
                }
            }
        }
        return match;
    };
    return run_matching(-1) > run_matching(hole_r * n + hole_c);
}

// 求拉丁方型零和矩阵的博弈值与双方混合策略。行列不能由同一组数排列得到时改用通用求解器。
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

struct TUCoopSolution {
    double sigma = 0.0;
    double delta = 0.0;
    std::pair<int, int> coop_cell{0, 0};
    std::pair<double, double> threat_point{0.0, 0.0};
    std::pair<double, double> phi{0.0, 0.0};
    double side_payment_2_to_1 = 0.0;
};

// 求可转移效用双人博弈的合作解，返回最大总收益、合作位置、威胁点、分配额及玩家二给玩家一的转移额。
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

// 为不可转移效用博弈搜索可行分配，返回 {玩家一收益, 玩家二收益, 缩放系数}。数值搜索失败时回退到系数 1，需复核可行性。
inline std::tuple<double, double, double> ntu_lambda_transfer_solution(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    std::vector<std::pair<double, double>> pts; pts.reserve(m * n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            pts.push_back({A[i][j], B[i][j]});

    std::ranges::sort(pts);
    // 合并两名玩家收益都近似相同的结果点。
    pts.erase(std::ranges::unique(pts, [](auto &x, auto &y) {
        return std::abs(x.first - y.first) < 1e-11 && std::abs(x.second - y.second) < 1e-11;
    }).begin(), pts.end());
    // 用有向面积判断收益点转向，以构造可行域的边界。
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

    // 检查候选收益能否由原始结果的凸组合实现，单点和线段单独处理。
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

    // 按正系数缩放玩家一的收益，求可转移解后换回原单位。
    auto eval_lambda = [&](double lam) -> std::pair<double, double> {
        std::vector<std::vector<double>> lA(m, std::vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                lA[i][j] = lam * A[i][j];
        auto tu = tu_cooperative_nash_solution(lA, B);
        return {tu.phi.first / lam, tu.phi.second};
    };

    std::vector<std::pair<double, double>> pareto;
    {
        auto upper = pts;
        // 先按玩家一的收益排序，近似相等时再比较玩家二的收益。
        std::ranges::sort(upper, [](auto &a, auto &b) {
            if (std::abs(a.first - b.first) > 1e-11) return a.first < b.first;
            return a.second < b.second;
        });
        std::vector<std::pair<double, double>> uh;
        for (auto &p : upper) {
            while (uh.size() >= 2 && cross(uh[uh.size() - 2], uh.back(), p) >= -1e-11) uh.pop_back();
            uh.push_back(p);
        }
        double max_y = -1e100;
        for (const auto &pt : uh | std::views::reverse) if (pt.second > max_y + 1e-11) {
            pareto.push_back(pt);
            max_y = pt.second;
        }
        std::ranges::reverse(pareto);
    }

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

    for (int s = -60; s <= 60; ++s) {
        double lam = std::pow(1.2, s);
        auto [u1, u2] = eval_lambda(lam);
        if (in_hull(u1, u2)) return {u1, u2, lam};
    }
    auto [u1, u2] = eval_lambda(1.0);
    return {u1, u2, 1.0};
}

struct AllInEndgameSolution {
    std::pair<double, double> honest_equilibrium_payoffs{0.0, 0.0};
    double max_harmless_bluff_prob = 0.0;
    double ntu_p1_payoff = 0.0;
    double ntu_p2_payoff = 0.0;
};

// 给定底池、下注额和胜率，求 Ferguson 全押残局的诚实均衡收益、无害诈唬比例上界与合作收益估计。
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

}
