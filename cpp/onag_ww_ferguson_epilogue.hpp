#pragma once
#include "general_sum_coalitional.hpp"
#include "partizan_thermograph.hpp"
#include "zero_sum_complete.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

namespace cpgame {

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
                for (int v : adj[u]) {
                    if ((dp[v] & 1) == good_child_par) {
                        has_good = true;
                        best_good = continued ? std::max(best_good, dp[v]) : std::min(best_good, dp[v]);
                    } else {
                        best_bad = continued ? std::min(best_bad, dp[v]) : std::max(best_bad, dp[v]);
                    }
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
    std::sort(terms.begin(), terms.end(), [](const auto &a, const auto &b) {
        return a.first < b.first;
    });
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
            for (int c = 0; c < N; ++c) {
                if ((r + c) % 2 == 1) {
                    id_at[r][c] = static_cast<int>(sq.size());
                    sq.push_back({r, c});
                }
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
            for (int i = 0; i < num_geese; ++i) if (tp[i] == x) return true;
            return false;
        };
        auto dfs = [&](auto &self, int tid, int f, int turn_g) -> int {
            int key = (tid * M + f) * 2 + turn_g;
            if (memo[key] != -1) return memo[key];
            const auto &tp = tuples[tid];
            if (turn_g) {
                for (int i = 0; i < num_geese; ++i) {
                    for (int nxt : goose_adj[tp[i]]) {
                        if (nxt == f || occ(tp, nxt)) continue;
                        std::array<int, 3> nt = tp;
                        nt[i] = nxt;
                        std::sort(nt.begin(), nt.begin() + num_geese);
                        if (self(self, t_id[nt], f, 0) == 1) return memo[key] = 1;
                    }
                }
                return memo[key] = 0;
            } else {
                for (int nf : fox_adj[f]) {
                    if (occ(tp, nf)) continue;
                    if (self(self, tid, nf, 1) == 0) return memo[key] = 0;
                }
                return memo[key] = 1; // Fox trapped (no legal move -> Geese win!)
            }
        };
        std::array<int, 3> init_tp{};
        for (int i = 0; i < num_geese; ++i) init_tp[i] = i; // dark squares on row 0 are indices 0..num_geese-1
        return dfs(dfs, t_id[init_tp], id_at[fox_r][fox_c], geese_move_first ? 1 : 0) == 1;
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
    for (int d = 0; d < 9; ++d) {
        if (used & (1 << d)) continue;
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
        auto dfs = [&](auto &self, int u) -> bool {
            if (vis[u] == timer) return false;
            vis[u] = timer;
            for (int v : adj[u]) {
                if (mt[v] == -1 || self(self, mt[v])) {
                    mt[v] = u;
                    return true;
                }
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

// -----------------------------------------------------------------------------
// 5. Ferguson Part II & III: Latin Square, TU Cooperative Threats & All-In Endgame
// -----------------------------------------------------------------------------

/// Ferguson Part II §2.5 Latin Square Game: checks if every row & col is a permutation
/// of sorted row 0; if true returns exact uniform Nash equilibrium in O(n^2), else falls back to LP.
inline MatrixGameSolution latin_square_zero_sum_solve(const std::vector<std::vector<double>> &A) {
    int n = static_cast<int>(A.size());
    if (n == 0 || static_cast<int>(A[0].size()) != n) return solve_matrix_game_full(A);
    std::vector<double> base = A[0];
    std::sort(base.begin(), base.end());
    bool is_latin = true;
    for (int i = 0; i < n && is_latin; ++i) {
        std::vector<double> row = A[i], col(n);
        for (int j = 0; j < n; ++j) col[j] = A[j][i];
        std::sort(row.begin(), row.end());
        std::sort(col.begin(), col.end());
        for (int j = 0; j < n; ++j) {
            if (std::abs(row[j] - base[j]) > 1e-9 || std::abs(col[j] - base[j]) > 1e-9) {
                is_latin = false;
                break;
            }
        }
    }
    if (!is_latin) return solve_matrix_game_full(A);
    double sum = std::accumulate(base.begin(), base.end(), 0.0);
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
    std::vector<std::pair<double, double>> pts;
    pts.reserve(m * n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            pts.push_back({A[i][j], B[i][j]});

    // Build closed convex hull CCW via Andrew's monotone chain
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end(), [](auto &x, auto &y) {
        return std::abs(x.first - y.first) < 1e-11 && std::abs(x.second - y.second) < 1e-11;
    }), pts.end());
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
    for (size_t i = pts.size(); i-- > 0;) {
        if (i == pts.size() - 1) continue;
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
        std::sort(upper.begin(), upper.end(), [](auto &a, auto &b) {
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
        for (size_t i = uh.size(); i-- > 0;) {
            if (uh[i].second > max_y + 1e-11) {
                pareto.push_back(uh[i]);
                max_y = uh[i].second;
            }
        }
        std::reverse(pareto.begin(), pareto.end());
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

} // namespace cpgame
