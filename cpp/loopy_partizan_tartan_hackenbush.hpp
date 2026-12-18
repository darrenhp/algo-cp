#pragma once
#include "nimber.hpp"
#include "partizan_thermograph.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cpgame {

// -----------------------------------------------------------------------------
// 1. Blue-Red-Green Hackenbush Solver & Berlekamp LR-String Rule
//    (Winning Ways Vol. 1 Ch. 6 & Vol. 2 / Vol. 3)
// -----------------------------------------------------------------------------

enum class HackenbushColor { BLUE, RED, GREEN };

/// Exact Conway-value evaluator for finite Blue-Red-Green Hackenbush graphs
/// (up to 60 edges). Left may chop BLUE or GREEN; Right may chop RED or GREEN;
/// edges not connected to any ground vertex after a chop fall away immediately.
struct MixedHackenbush {
    struct Edge {
        int u, v;
        HackenbushColor color;
    };

    int n_verts = 0;
    std::vector<uint8_t> is_ground;
    std::vector<Edge> edges;

    MixedHackenbush() = default;
    explicit MixedHackenbush(int n, std::vector<int> ground_verts = {}) {
        init(n, ground_verts);
    }

    void init(int n, const std::vector<int> &ground_verts) {
        n_verts = n;
        is_ground.assign(n, 0);
        for (int g : ground_verts) {
            assert(0 <= g && g < n);
            is_ground[g] = 1;
        }
        edges.clear();
    }

    void set_ground(int u) {
        assert(0 <= u && u < n_verts);
        is_ground[u] = 1;
    }

    void add_edge(int u, int v, HackenbushColor c) {
        assert(0 <= u && u < n_verts && 0 <= v && v < n_verts);
        assert(edges.size() < 60);
        edges.push_back({u, v, c});
    }

    void add_edge(int u, int v, char ch) {
        if (ch == 'L' || ch == 'l' || ch == 'B' || ch == 'b') {
            add_edge(u, v, HackenbushColor::BLUE);
        } else if (ch == 'R' || ch == 'r') {
            add_edge(u, v, HackenbushColor::RED);
        } else {
            assert(ch == 'G' || ch == 'g');
            add_edge(u, v, HackenbushColor::GREEN);
        }
    }

    /// Evaluates exact canonical game ID in `arena`.
    int to_game(PartizanArena &arena) const {
        int m = static_cast<int>(edges.size());
        uint64_t full = (m == 64) ? ~0ULL : ((1ULL << m) - 1ULL);
        std::map<uint64_t, int> memo;

        // Keep only edges reachable from at least one ground vertex via mask
        auto prune_grounded = [&](uint64_t mask) -> uint64_t {
            if (mask == 0) return 0;
            std::vector<uint8_t> vis(n_verts, 0);
            std::vector<int> q;
            for (int u = 0; u < n_verts; ++u) {
                if (is_ground[u]) {
                    vis[u] = 1;
                    q.push_back(u);
                }
            }
            std::vector<std::vector<std::pair<int, int>>> adj(n_verts);
            for (int i = 0; i < m; ++i) {
                if ((mask >> i) & 1ULL) {
                    adj[edges[i].u].push_back({edges[i].v, i});
                    adj[edges[i].v].push_back({edges[i].u, i});
                }
            }
            for (size_t head = 0; head < q.size(); ++head) {
                int u = q[head];
                for (auto [v, idx] : adj[u]) {
                    (void)idx;
                    if (!vis[v]) {
                        vis[v] = 1;
                        q.push_back(v);
                    }
                }
            }
            uint64_t res = 0;
            for (int i = 0; i < m; ++i) {
                if (((mask >> i) & 1ULL) && vis[edges[i].u] && vis[edges[i].v]) {
                    res |= (1ULL << i);
                }
            }
            return res;
        };

        auto solve = [&](auto &self, uint64_t mask) -> int {
            mask = prune_grounded(mask);
            if (mask == 0) return arena.ZERO;

            // Decompose into independent components connected only via non-ground vertices
            std::vector<std::vector<int>> inc(n_verts);
            std::vector<int> active;
            for (int i = 0; i < m; ++i) {
                if ((mask >> i) & 1ULL) {
                    active.push_back(i);
                    if (!is_ground[edges[i].u]) inc[edges[i].u].push_back(i);
                    if (!is_ground[edges[i].v]) inc[edges[i].v].push_back(i);
                }
            }
            std::vector<uint8_t> edge_seen(m, 0);
            std::vector<uint64_t> comps;
            for (int start_e : active) {
                if (edge_seen[start_e]) continue;
                uint64_t cmask = 0;
                std::vector<int> eq{start_e};
                edge_seen[start_e] = 1;
                for (size_t h = 0; h < eq.size(); ++h) {
                    int e = eq[h];
                    cmask |= (1ULL << e);
                    int verts[2] = {edges[e].u, edges[e].v};
                    for (int x : verts) {
                        if (is_ground[x]) continue;
                        for (int ne : inc[x]) {
                            if (!edge_seen[ne]) {
                                edge_seen[ne] = 1;
                                eq.push_back(ne);
                            }
                        }
                    }
                }
                comps.push_back(cmask);
            }
            if (comps.size() > 1) {
                int sum = arena.ZERO;
                for (uint64_t c : comps) sum = arena.add(sum, self(self, c));
                return sum;
            }

            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int e : active) {
                int child = self(self, mask & ~(1ULL << e));
                if (edges[e].color != HackenbushColor::RED) L.push_back(child);
                if (edges[e].color != HackenbushColor::BLUE) R.push_back(child);
            }
            return memo[mask] = arena.make_canonical(std::move(L), std::move(R));
        };

        return solve(solve, full);
    }
};

/// O(|s|) Berlekamp Rule for a Blue-Red Hackenbush stalk anchored at index 0:
/// chars in {'L','B'} for Blue (+1), {'R'} for Red (-1). Exact dyadic value.
inline Rational berlekamp_lr_string(const std::string &s) {
    if (s.empty()) return Rational(0);
    auto sign_of = [](char c) -> int {
        if (c == 'L' || c == 'l' || c == 'B' || c == 'b') return 1;
        assert(c == 'R' || c == 'r');
        return -1;
    };
    int s0 = sign_of(s[0]);
    size_t k = 0;
    while (k < s.size() && sign_of(s[k]) == s0) ++k;
    if (k == s.size()) return Rational(static_cast<long long>(s0) * static_cast<long long>(k));

    Rational ans(static_cast<long long>(s0) * static_cast<long long>(k - 1));
    ans = ans + Rational(s0, 2);
    long long den = 4;
    for (size_t i = k + 1; i < s.size(); ++i) {
        ans = ans + Rational(sign_of(s[i]), den);
        den *= 2;
    }
    return ans;
}

// -----------------------------------------------------------------------------
// 2. Conway Overheating (Winning Ways Vol. 1 Ch. 6)
// -----------------------------------------------------------------------------

/// Computes Conway's overheating operator `\int_s^X G`:
/// - For integer `n`, returns `n * s` (preserving sum linearity);
/// - For non-integer `G`, returns `{ X + overheat(G^L) | -X + overheat(G^R) }`.
inline int overheat(PartizanArena &arena, int g, int X, int s) {
    std::map<int, int> memo;
    auto rec = [&](auto &self, int node) -> int {
        node = arena.canonicalize(node);
        if (auto it = memo.find(node); it != memo.end()) return it->second;
        if (auto [is_int, n] = arena.as_integer(node); is_int) {
            int step = (n >= 0) ? s : arena.neg(s);
            long long times = (n >= 0) ? n : -n;
            int acc = arena.ZERO;
            int base = step;
            while (times > 0) {
                if (times & 1LL) acc = arena.add(acc, base);
                times >>= 1;
                if (times > 0) base = arena.add(base, base);
            }
            return memo[node] = acc;
        }
        std::vector<int> L, R;
        L.reserve(arena.nodes[node].L.size());
        R.reserve(arena.nodes[node].R.size());
        for (int gl : arena.nodes[node].L) L.push_back(arena.add(X, self(self, gl)));
        for (int gr : arena.nodes[node].R) R.push_back(arena.add(arena.neg(X), self(self, gr)));
        return memo[node] = arena.make_canonical(std::move(L), std::move(R));
    };
    return rec(rec, g);
}

// -----------------------------------------------------------------------------
// 3. Partizan Coloring & Placement Games: Col & Snort (n <= 30)
// -----------------------------------------------------------------------------

namespace detail_lpth {

inline int solve_col_or_snort(int n,
                              const std::vector<std::pair<int, int>> &edges,
                              PartizanArena &arena,
                              bool is_snort,
                              uint32_t init_can_L,
                              uint32_t init_can_R) {
    assert(0 <= n && n <= 30);
    std::vector<uint32_t> adj(n, 0);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u != v) {
            adj[u] |= (1u << v);
            adj[v] |= (1u << u);
        }
    }

    std::map<std::pair<uint32_t, uint32_t>, int> memo;
    auto rec = [&](auto &self, uint32_t can_L, uint32_t can_R) -> int {
        uint32_t active = can_L | can_R;
        if (active == 0) return arena.ZERO;

        // Connected component splitting on active uncolored vertices
        uint32_t rem = active;
        std::vector<uint32_t> comps;
        while (rem) {
            int start = __builtin_ctz(rem);
            uint32_t comp = 0;
            uint32_t frontier = (1u << start);
            rem &= ~frontier;
            while (frontier) {
                int u = __builtin_ctz(frontier);
                frontier &= ~(1u << u);
                comp |= (1u << u);
                uint32_t nxt = adj[u] & rem;
                frontier |= nxt;
                rem &= ~nxt;
            }
            comps.push_back(comp);
        }
        if (comps.size() > 1) {
            int sum = arena.ZERO;
            for (uint32_t c : comps) sum = arena.add(sum, self(self, can_L & c, can_R & c));
            return sum;
        }

        auto key = std::make_pair(can_L, can_R);
        if (auto it = memo.find(key); it != memo.end()) return it->second;

        std::vector<int> L, R;
        for (uint32_t m = can_L; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nR &= ~adj[u];
            else nL &= ~adj[u];
            L.push_back(self(self, nL, nR));
        }
        for (uint32_t m = can_R; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nL &= ~adj[u];
            else nR &= ~adj[u];
            R.push_back(self(self, nL, nR));
        }
        return memo[key] = arena.make_canonical(std::move(L), std::move(R));
    };

    return rec(rec, init_can_L, init_can_R);
}

} // namespace detail_lpth

/// Conway's Col map-coloring game: neighboring vertices cannot share a color.
inline int build_col_game(int n,
                          const std::vector<std::pair<int, int>> &edges,
                          PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, false, mask, mask);
}

/// Norton's Snort territory game: neighboring vertices cannot have opposite colors.
inline int build_snort_game(int n,
                            const std::vector<std::pair<int, int>> &edges,
                            PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, true, mask, mask);
}

/// Solves a partially restricted Col or Snort state given legal uncolored vertex masks.
inline int build_colored_restriction_game(int n,
                                          const std::vector<std::pair<int, int>> &edges,
                                          PartizanArena &arena,
                                          bool is_snort,
                                          uint32_t can_L,
                                          uint32_t can_R) {
    return detail_lpth::solve_col_or_snort(n, edges, arena, is_snort, can_L, can_R);
}

// -----------------------------------------------------------------------------
// 4. Tartan Theorem / Turning Corners (Winning Ways Vol. 2 Ch. 14)
// -----------------------------------------------------------------------------

/// Grundy value of a single coin at 0-indexed coordinates `coords` in an
/// n-dimensional Tartan coin-turning game: Nim-product over all coordinates.
inline Nimber64 tartan_nim_value(const std::vector<uint64_t> &coords) {
    Nimber64 prod(1);
    for (uint64_t x : coords) prod *= Nimber64(x);
    return prod;
}

/// Computes the Nimber64 Grundy value of a 2D Turning Corners board (`0/1` cells).
inline Nimber64 turning_corners_sg(const std::vector<std::vector<int>> &grid) {
    Nimber64 total(0);
    for (size_t r = 0; r < grid.size(); ++r) {
        for (size_t c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] & 1) total += Nimber64(r) * Nimber64(c);
        }
    }
    return total;
}

struct TartanMove {
    int r0 = -1, c0 = -1, r1 = -1, c1 = -1;
    bool found = false;
};

/// Finds a winning 4-corner flip `(r0 < r1, c0 < c1)` turning a heads coin at
/// `(r1, c1)` to tails and flipping `(r0, c0), (r0, c1), (r1, c0)` so total SG = 0.
inline TartanMove turning_corners_winning_move(const std::vector<std::vector<int>> &grid) {
    Nimber64 target = turning_corners_sg(grid);
    if (target.val() == 0) return {};
    int R = static_cast<int>(grid.size());
    for (int r1 = 1; r1 < R; ++r1) {
        int C = static_cast<int>(grid[r1].size());
        for (int c1 = 1; c1 < C; ++c1) {
            if ((grid[r1][c1] & 1) == 0) continue;
            for (int r0 = 0; r0 < r1; ++r0) {
                Nimber64 dr(static_cast<uint64_t>(r1 ^ r0));
                Nimber64 dc = target * dr.inv();
                uint64_t c0 = static_cast<uint64_t>(c1) ^ dc.val();
                if (c0 < static_cast<uint64_t>(c1)) {
                    return {r0, static_cast<int>(c0), r1, c1, true};
                }
            }
        }
    }
    return {};
}

// -----------------------------------------------------------------------------
// 5. Loopy Partizan Games & Sidling Fixed-Point Solver (Winning Ways Ch. 11)
// -----------------------------------------------------------------------------

struct LoopyPartizanSolver {
    enum class Outcome { WIN_L, DRAW, WIN_R };

    struct DrawGraphResult {
        std::vector<Outcome> left_to_move;
        std::vector<Outcome> right_to_move;
    };

    /// Computes exact minimax finite-step winning states under draw-on-repetition rules.
    static DrawGraphResult solve_draw_loopy(int n,
                                            const std::vector<std::vector<int>> &L_adj,
                                            const std::vector<std::vector<int>> &R_adj) {
        assert(static_cast<int>(L_adj.size()) == n && static_cast<int>(R_adj.size()) == n);
        std::vector<uint8_t> winL_L(n, 0), winL_R(n, 0);
        std::vector<uint8_t> winR_R(n, 0), winR_L(n, 0);

        bool changed = true;
        while (changed) {
            changed = false;
            for (int u = 0; u < n; ++u) {
                if (!winL_L[u]) {
                    for (int v : L_adj[u]) {
                        if (winL_R[v]) { winL_L[u] = 1; changed = true; break; }
                    }
                }
                if (!winL_R[u]) {
                    bool all_win = true;
                    for (int v : R_adj[u]) {
                        if (!winL_L[v]) { all_win = false; break; }
                    }
                    if (all_win) { winL_R[u] = 1; changed = true; }
                }
                if (!winR_R[u]) {
                    for (int v : R_adj[u]) {
                        if (winR_L[v]) { winR_R[u] = 1; changed = true; break; }
                    }
                }
                if (!winR_L[u]) {
                    bool all_win = true;
                    for (int v : L_adj[u]) {
                        if (!winR_R[v]) { all_win = false; break; }
                    }
                    if (all_win) { winR_L[u] = 1; changed = true; }
                }
            }
        }

        DrawGraphResult res;
        res.left_to_move.assign(n, Outcome::DRAW);
        res.right_to_move.assign(n, Outcome::DRAW);
        for (int u = 0; u < n; ++u) {
            assert(!(winL_L[u] && winR_L[u]));
            assert(!(winL_R[u] && winR_R[u]));
            if (winL_L[u]) res.left_to_move[u] = Outcome::WIN_L;
            else if (winR_L[u]) res.left_to_move[u] = Outcome::WIN_R;
            if (winL_R[u]) res.right_to_move[u] = Outcome::WIN_L;
            else if (winR_R[u]) res.right_to_move[u] = Outcome::WIN_R;
        }
        return res;
    }

    struct SurvivalResult {
        std::vector<uint8_t> left_wins_when_L;
        std::vector<uint8_t> left_wins_when_R;
    };

    /// Conway-Bach Sidling Fixed-Point solver for FIXED loopy games:
    /// - `l_wins_infinite = true`  -> on-side  G^+ (greatest fixed point: infinite play favors L);
    /// - `l_wins_infinite = false` -> off-side G^- (least fixed point: infinite play favors R).
    static SurvivalResult solve_sidling(int n,
                                        const std::vector<std::vector<int>> &L_adj,
                                        const std::vector<std::vector<int>> &R_adj,
                                        bool l_wins_infinite) {
        uint8_t init_val = l_wins_infinite ? 1 : 0;
        std::vector<uint8_t> wL(n, init_val), wR(n, init_val);
        bool changed = true;
        while (changed) {
            changed = false;
            for (int u = 0; u < n; ++u) {
                uint8_t next_wL = 0;
                for (int v : L_adj[u]) {
                    if (wR[v]) { next_wL = 1; break; }
                }
                if (next_wL != wL[u]) { wL[u] = next_wL; changed = true; }

                uint8_t next_wR = 1;
                for (int v : R_adj[u]) {
                    if (!wL[v]) { next_wR = 0; break; }
                }
                if (next_wR != wR[u]) { wR[u] = next_wR; changed = true; }
            }
        }
        return {std::move(wL), std::move(wR)};
    }

    /// Evaluates the disjoint sum G1 + G2 in draw-loopy play for all pairs `(u1, u2)`.
    static DrawGraphResult solve_sum_draw_loopy(
        int n1, const std::vector<std::vector<int>> &L1, const std::vector<std::vector<int>> &R1,
        int n2, const std::vector<std::vector<int>> &L2, const std::vector<std::vector<int>> &R2) {
        int N = n1 * n2;
        std::vector<std::vector<int>> L(N), R(N);
        for (int u = 0; u < n1; ++u) {
            for (int v = 0; v < n2; ++v) {
                int id = u * n2 + v;
                for (int nu : L1[u]) L[id].push_back(nu * n2 + v);
                for (int nv : L2[v]) L[id].push_back(u * n2 + nv);
                for (int nu : R1[u]) R[id].push_back(nu * n2 + v);
                for (int nv : R2[v]) R[id].push_back(u * n2 + nv);
            }
        }
        return solve_draw_loopy(N, L, R);
    }
};

// -----------------------------------------------------------------------------
// 6. Sylver Coinage Finite Post-Coprime Solver (Winning Ways Vol. 3 Ch. 18)
// -----------------------------------------------------------------------------

/// Exact DP solver for Sylver Coinage states once `gcd(played_moves) == 1`.
/// Naming a positive integer `x` closes the numerical semigroup; whoever is
/// left with only `{1}` (and forced to name `1`) loses.
struct SylverCoinageSolver {
    struct Result {
        bool first_wins = false;
        int best_move = -1;
        int unrepresentable_ge2 = 0;
    };

    static Result solve_from_moves(const std::vector<int> &moves) {
        assert(!moves.empty());
        int g = 0;
        for (int x : moves) {
            assert(x >= 1);
            if (x == 1) return {false, -1, 0}; // 1 already taken -> game over
            g = std::gcd(g, x);
        }
        assert(g == 1 && "gcd(moves) must be 1 for finite Frobenius gap region");

        std::vector<int> sorted = moves;
        std::sort(sorted.begin(), sorted.end());
        sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
        int m0 = sorted[0];

        // Shortest-path (Dijkstra / residue congruence) mod m0 to find exact max unrepresentable
        const int INF = 1e9;
        std::vector<int> min_rep(m0, INF);
        min_rep[0] = 0;
        using P = std::pair<int, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, r] = pq.top();
            pq.pop();
            if (d != min_rep[r]) continue;
            for (int a : sorted) {
                int nd = d + a;
                int nr = nd % m0;
                if (nd < min_rep[nr]) {
                    min_rep[nr] = nd;
                    pq.push({nd, nr});
                }
            }
        }
        int frobenius = 0;
        for (int r = 0; r < m0; ++r) frobenius = std::max(frobenius, min_rep[r] - m0);

        std::vector<int> holes;
        for (int x = 2; x <= frobenius; ++x) {
            if (min_rep[x % m0] > x) holes.push_back(x);
        }
        int H = static_cast<int>(holes.size());
        assert(H <= 62);
        if (H == 0) return {false, 1, 0}; // Forced to name 1 and lose!

        std::vector<int> idx_of(frobenius + 1, -1);
        for (int i = 0; i < H; ++i) idx_of[holes[i]] = i;

        std::vector<uint8_t> reachable_base(frobenius + 1, 0);
        for (int x = 0; x <= frobenius; ++x) {
            if (min_rep[x % m0] <= x) reachable_base[x] = 1;
        }

        // Precompute semigroup closure transition masks:
        // choosing hole[i] closes all hole[j] >= hole[i] where (hole[j] - hole[i]) is representable
        // (either already in S, or involving multiple copies k*hole[i] + s).
        std::vector<uint64_t> close_mask(H, 0);
        for (int i = 0; i < H; ++i) {
            int val = holes[i];
            std::vector<uint8_t> reach = reachable_base;
            for (int x = val; x <= frobenius; ++x) {
                if (reach[x - val]) reach[x] = 1;
            }
            uint64_t cm = 0;
            for (int j = 0; j < H; ++j) {
                if (reach[holes[j]]) cm |= (1ULL << j);
            }
            close_mask[i] = cm;
        }

        // Also update pairwise interactions dynamically for arbitrary remaining hole sets
        std::map<uint64_t, std::pair<bool, int>> memo;
        auto dfs = [&](auto &self, uint64_t mask) -> std::pair<bool, int> {
            if (mask == 0) return {false, 1};
            if (auto it = memo.find(mask); it != memo.end()) return it->second;

            // Collect currently representable integers <= frobenius from present closure
            // Since closing mask removes everything formed from S union {new_moves},
            // we iteratively close S + all already-chosen holes.
            std::vector<int> present;
            for (int i = 0; i < H; ++i) {
                if (!((mask >> i) & 1ULL)) present.push_back(holes[i]);
            }

            for (int i = 0; i < H; ++i) {
                if (!((mask >> i) & 1ULL)) continue;
                int v = holes[i];
                // Recompute reachable under base U (closed old holes + v) is equivalent to
                // adding `v` to current semigroup! Wait: an old hole that was CLOSED might
                // NOT have been added as an arbitrary generator unless it became representable.
                // Actually, any legal move sequence uniquely determines exact semigroup generators,
                // wait: closed holes ARE already representable in S! So S only gains `+ v`!
                // Wait: what if `x = v + (something closed earlier)`? Anything closed earlier IS ALREADY in S!
                // Wait: check by propagating S_current = integers in [0..frobenius] NOT remaining in `mask` (excluding 1)!
                uint64_t next_mask = mask & ~close_mask[i];
                // Wait: what if `holes[j] = k1 * holes[i] + closed_hole`? Since closed_hole was ALREADY in S,
                // let's compute exact DP step using known representables `(S_curr) + val`:
                if (mask != ((1ULL << H) - 1ULL)) {
                    std::vector<uint8_t> reach(frobenius + 1, 0);
                    reach[0] = 1;
                    for (int a : sorted) {
                        for (int x = a; x <= frobenius; ++x) {
                            if (reach[x - a]) reach[x] = 1;
                        }
                    }
                    // Also any `x >= 2` NOT in `mask` is in current semigroup!
                    std::vector<int> cur_sem = sorted;
                    for (int p = 0; p < H; ++p) {
                        if (!((mask >> p) & 1ULL)) cur_sem.push_back(holes[p]);
                    }
                    cur_sem.push_back(v);
                    for (int a : cur_sem) {
                        for (int x = a; x <= frobenius; ++x) {
                            if (reach[x - a]) reach[x] = 1;
                        }
                    }
                    next_mask = mask;
                    for (int j = 0; j < H; ++j) {
                        if (reach[holes[j]]) next_mask &= ~(1ULL << j);
                    }
                }
                if (!self(self, next_mask).first) {
                    return memo[mask] = {true, v};
                }
            }
            return memo[mask] = {false, -1};
        };

        uint64_t full_mask = (1ULL << H) - 1ULL;
        auto [win, best] = dfs(dfs, full_mask);
        return {win, best, H};
    }
};

// -----------------------------------------------------------------------------
// 7. Welter's Game & Misere Welter Abacus Strategy (Winning Ways Vol. 3 Ch. 15)
// -----------------------------------------------------------------------------

/// Computes Conway's exact Welter function `[a_0 | a_1 | ... | a_{k-1}]`
/// via recursive congruence-pair mating (`O(k^2)`).
inline uint64_t welter_function(std::vector<uint64_t> pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return 0;
    if (k == 1) return pos[0];
    std::vector<uint8_t> used(k, 0);
    uint64_t ans = 0;
    int rem = k;
    while (rem >= 2) {
        int best_i = -1, best_j = -1;
        int best_tz = -1;
        for (int i = 0; i < k; ++i) {
            if (used[i]) continue;
            for (int j = i + 1; j < k; ++j) {
                if (used[j]) continue;
                uint64_t diff = pos[i] ^ pos[j];
                assert(diff != 0 && "Welter coin positions must be distinct");
                int tz = __builtin_ctzll(diff);
                if (tz > best_tz) {
                    best_tz = tz;
                    best_i = i;
                    best_j = j;
                }
            }
        }
        used[best_i] = used[best_j] = 1;
        ans ^= ((pos[best_i] ^ pos[best_j]) - 1ULL);
        rem -= 2;
    }
    for (int i = 0; i < k; ++i) {
        if (!used[i]) ans ^= pos[i];
    }
    return ans;
}

/// Checks whether a k-coin position is a fickle Conway Abacus Position:
/// all coins lie in `[0, 2k - 1]` and each pair `{x, 2k - 1 - x}` (`0 <= x < k`)
/// contains exactly one coin.
inline bool is_welter_abacus(const std::vector<uint64_t> &pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return true;
    std::vector<uint8_t> seen(k, 0);
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (uint64_t a : pos) {
        if (a >= lim) return false;
        uint64_t p = std::min(a, lim - 1ULL - a);
        if (seen[p]) return false;
        seen[p] = 1;
    }
    return true;
}

/// Evaluates the Welter function of `vals` reduced modulo `mask + 1` (power of 2)
/// by collapsing duplicate congruence classes first (`(c / 2) % 2` pairs -> `mask`).
inline uint64_t welter_mod_mask(std::vector<uint64_t> vals, uint64_t mask) {
    for (auto &v : vals) v &= mask;
    std::sort(vals.begin(), vals.end());
    std::vector<uint64_t> uniq;
    uniq.reserve(vals.size());
    uint64_t ans = 0;
    for (size_t i = 0; i < vals.size();) {
        size_t j = i;
        while (j < vals.size() && vals[j] == vals[i]) ++j;
        size_t cnt = j - i;
        if ((cnt / 2) & 1U) ans ^= mask;
        if (cnt & 1U) uniq.push_back(vals[i]);
        i = j;
    }
    return (ans ^ welter_function(uniq)) & mask;
}

/// Computes a single-coin lowering move `{from_val, to_val}` achieving
/// `welter_function(next) == target` via LSB congruence pruning (supports 62-bit heaps).
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_find_move_to(const std::vector<uint64_t> &pos, uint64_t target) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::sort(sorted.begin(), sorted.end());
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    uint64_t global_max = target;
    for (uint64_t x : sorted) global_max = std::max(global_max, x);
    int max_bits = 1;
    while (max_bits < 62 && (1ULL << max_bits) <= global_max) ++max_bits;

    for (int i = 0; i < k; ++i) {
        uint64_t orig = sorted[i];
        if (orig == 0) continue;
        std::vector<uint64_t> base;
        base.reserve(k);
        for (int t = 0; t < k; ++t) if (t != i) base.push_back(sorted[t]);
        base.push_back(0ULL);

        std::vector<uint64_t> cands{0ULL};
        for (int b = 0; b < max_bits && !cands.empty(); ++b) {
            uint64_t bit = 1ULL << b;
            uint64_t mask = (bit << 1) - 1ULL;
            uint64_t tgt_m = target & mask;
            std::vector<uint64_t> next_cands;
            for (uint64_t pref : cands) {
                for (int d = 0; d < 2; ++d) {
                    uint64_t v = pref | (d ? bit : 0ULL);
                    if (v >= orig) continue;
                    base.back() = v;
                    if (welter_mod_mask(base, mask) == tgt_m) {
                        next_cands.push_back(v);
                    }
                }
            }
            std::sort(next_cands.begin(), next_cands.end());
            next_cands.erase(std::unique(next_cands.begin(), next_cands.end()), next_cands.end());
            cands.swap(next_cands);
        }
        for (uint64_t v : cands) {
            if (v < orig && !occ.count(v)) {
                auto check = base;
                check.back() = v;
                if (welter_function(check) == target) {
                    return {true, {orig, v}};
                }
            }
        }
    }
    return {false, {0ULL, 0ULL}};
}

/// Complete Normal + Misere Welter solver using Conway's Abacus Theorem:
/// - In normal play (`misere = false`), wins iff `welter_function(pos) != 0`.
/// - In misere play (`misere = true`), Abacus positions behave identically to
///   `*0` and `*1` (`Abacus(1)` is P-position, `Abacus(0)` is N-position); all
///   non-Abacus positions are firm (`play normal move unless it enters Abacus,
///   in which case move into Abacus(1)`).
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_winning_move(const std::vector<uint64_t> &pos, bool misere = false) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::sort(sorted.begin(), sorted.end());
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    // Terminal check: can ANY coin decrease?
    bool has_move = false;
    for (int i = 0; i < k; ++i) {
        if (sorted[i] != static_cast<uint64_t>(i)) { has_move = true; break; }
    }
    if (!has_move) {
        // No moves available: normal loses, misere wins
        return {misere, {0ULL, 0ULL}};
    }

    if (!misere) {
        return welter_find_move_to(sorted, 0ULL);
    }

    // Check Misere Abacus state
    if (is_welter_abacus(sorted)) {
        uint64_t w = welter_function(sorted);
        if (w == 1ULL) return {false, {0ULL, 0ULL}}; // Misere P-position!
        // w == 0 and non-terminal -> there MUST be a move to Abacus(1)!
        uint64_t lim = 2ULL * static_cast<uint64_t>(k);
        for (int i = 0; i < k; ++i) {
            uint64_t partner = lim - 1ULL - sorted[i];
            if (partner < sorted[i] && !occ.count(partner)) {
                auto next = sorted;
                next[i] = partner;
                if (is_welter_abacus(next) && welter_function(next) == 1ULL) {
                    return {true, {sorted[i], partner}};
                }
            }
        }
    }

    // Non-Abacus (firm) position: first check if normal winning move avoids Abacus!
    auto [norm_ok, norm_mv] = welter_find_move_to(sorted, 0ULL);
    if (norm_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == norm_mv.first) { x = norm_mv.second; break; }
        if (!is_welter_abacus(next)) {
            return {true, norm_mv};
        }
    }
    // Otherwise normal move enters an Abacus position (necessarily Abacus(0)), so
    // by Winning Ways Vol. 3 Ch. 15, move into Abacus(1) instead!
    auto [ab1_ok, ab1_mv] = welter_find_move_to(sorted, 1ULL);
    if (ab1_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == ab1_mv.first) { x = ab1_mv.second; break; }
        if (is_welter_abacus(next)) return {true, ab1_mv};
    }
    // General fallback check among all legal moves into Abacus(1)
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (int i = 0; i < k; ++i) {
        for (uint64_t v = 0; v < std::min(sorted[i], lim); ++v) {
            if (occ.count(v)) continue;
            auto next = sorted;
            next[i] = v;
            if (is_welter_abacus(next) && welter_function(next) == 1ULL) {
                return {true, {sorted[i], v}};
            }
        }
    }
    return {false, {0ULL, 0ULL}};
}

// -----------------------------------------------------------------------------
// 8. Epstein's Put-or-Take-a-Square & Brussels Sprouts (Winning Ways Ch. 15/17)
// -----------------------------------------------------------------------------

enum class EpsteinOutcome { PROVEN_N, PROVEN_P, DRAW_CLOSED, DRAW_OPEN };

/// Evaluates Epstein's Put-or-Take-a-Square (`n -> n +/- floor(sqrt(n))^2`)
/// up to `bound` using sound three-valued retrograde propagation plus closed
/// draw-component detection, returning outcomes for `0..max_n`.
inline std::vector<EpsteinOutcome> epstein_put_take_square(int max_n, int bound = 200000) {
    assert(0 <= max_n && max_n <= bound);
    // 1 = PROVEN_N, -1 = PROVEN_P, 0 = UNKNOWN
    std::vector<int8_t> st(bound + 1, 0);
    st[0] = -1;

    auto isqrt = [](int x) -> int {
        int s = static_cast<int>(std::sqrt(static_cast<double>(x)));
        while (1LL * (s + 1) * (s + 1) <= x) ++s;
        while (1LL * s * s > x) --s;
        return s;
    };

    std::vector<int> sq_of(bound + 1, 0);
    for (int n = 1; n <= bound; ++n) {
        int s = isqrt(n);
        sq_of[n] = s * s;
    }

    // Queue-based retrograde + pass stabilization
    for (int pass = 0; pass < 40; ++pass) {
        bool changed = false;
        for (int n = 1; n <= bound; ++n) {
            int m1 = n - sq_of[n];
            int m2 = n + sq_of[n];
            if (st[m1] == -1 || (m2 <= bound && st[m2] == -1)) {
                if (st[n] != 1) { st[n] = 1; changed = true; }
            } else if (m2 <= bound && st[m1] == 1 && st[m2] == 1) {
                if (st[n] != -1) { st[n] = -1; changed = true; }
            }
        }
        if (!changed) break;
    }

    // Identify CLOSED draw vertices among UNKNOWNs whose UNKNOWN subgraph never leaves `bound`
    std::vector<uint8_t> reaches_overflow(bound + 1, 0);
    std::vector<std::vector<int>> rev_u(bound + 1);
    std::vector<int> q;
    for (int n = 1; n <= bound; ++n) {
        if (st[n] != 0) continue;
        int m1 = n - sq_of[n];
        int m2 = n + sq_of[n];
        if (m2 > bound) {
            reaches_overflow[n] = 1;
            q.push_back(n);
        } else {
            if (st[m1] == 0) rev_u[m1].push_back(n);
            if (st[m2] == 0) rev_u[m2].push_back(n);
        }
    }
    for (size_t h = 0; h < q.size(); ++h) {
        int u = q[h];
        for (int p : rev_u[u]) {
            if (!reaches_overflow[p]) {
                reaches_overflow[p] = 1;
                q.push_back(p);
            }
        }
    }

    std::vector<EpsteinOutcome> out(max_n + 1);
    for (int n = 0; n <= max_n; ++n) {
        if (st[n] == 1) out[n] = EpsteinOutcome::PROVEN_N;
        else if (st[n] == -1) out[n] = EpsteinOutcome::PROVEN_P;
        else if (!reaches_overflow[n]) out[n] = EpsteinOutcome::DRAW_CLOSED;
        else out[n] = EpsteinOutcome::DRAW_OPEN;
    }
    return out;
}

/// Conway-Paterson Euler-Characteristic Theorem for Brussels Sprouts with
/// `n_crosses` initial crosses: every legal game terminates in `5n - 2` moves,
/// so normal play wins iff `n` is odd and misere play wins iff `n` is even.
inline bool brussels_sprouts_first_wins(long long n_crosses, bool misere = false) {
    assert(n_crosses >= 1);
    bool odd_moves = ((n_crosses & 1LL) != 0); // 5n - 2 is odd iff n is odd
    return misere ? !odd_moves : odd_moves;
}

// -----------------------------------------------------------------------------
// 9. Hare and Hounds (Winning Ways Vol. 3 Ch. 22)
// -----------------------------------------------------------------------------

/// Exact retrograde solver on the classic 11-vertex French Military / Hare-and-Hounds
/// board: 3 Hounds (moving right or vertically, `x_next >= x_cur`) try to trap 1 Hare
/// (moving along any incident edge). State space size = 11*10*9/6 * 11 * 2? Even smaller:
/// total valid `(h0 < h1 < h2, hare, hounds_turn)` triples = 165 * 8 * 2 = 2,640 states!
struct HareAndHoundsSolver {
    static constexpr int N_NODES = 11;
    // Standard 11-node coordinates:
    //  0:(0,1)
    //  1:(1,0)  2:(1,1)  3:(1,2)
    //  4:(2,0)  5:(2,1)  6:(2,2)
    //  7:(3,0)  8:(3,1)  9:(3,2)
    // 10:(4,1)
    static constexpr std::array<int, N_NODES> NODE_X = {0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4};
    static constexpr std::array<int, N_NODES> NODE_Y = {1, 0, 1, 2, 0, 1, 2, 0, 1, 2, 1};

    struct State {
        std::array<int, 3> hounds{};
        int hare = 10;
        bool hounds_turn = true;
    };

    std::vector<std::vector<int>> adj;
    // State index = encode(h0, h1, h2, hare, turn)
    // To keep encoding trivial and compact: total combinations C(11, 3) = 165 -> 165 * 11 * 2 = 3630 slots
    std::array<std::array<std::array<int, N_NODES>, N_NODES>, N_NODES> triple_id{};
    std::vector<std::array<int, 3>> id_to_triple;
    std::vector<uint8_t> hounds_win;
    std::vector<int> dist_to_trap;

    HareAndHoundsSolver() {
        build_board();
        solve_retrograde();
    }

    int encode(std::array<int, 3> h, int hare, bool hounds_turn) const {
        std::sort(h.begin(), h.end());
        int tid = triple_id[h[0]][h[1]][h[2]];
        assert(tid >= 0);
        return ((tid * N_NODES) + hare) * 2 + (hounds_turn ? 1 : 0);
    }

    void build_board() {
        adj.assign(N_NODES, {});
        int grid[5][3];
        for (auto &row : grid) std::fill(std::begin(row), std::end(row), -1);
        for (int u = 0; u < N_NODES; ++u) grid[NODE_X[u]][NODE_Y[u]] = u;

        auto add_edge = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        for (int u = 0; u < N_NODES; ++u) {
            int x = NODE_X[u], y = NODE_Y[u];
            // Horizontal right & vertical up
            if (x + 1 <= 4 && grid[x + 1][y] != -1) add_edge(u, grid[x + 1][y]);
            if (y + 1 <= 2 && grid[x][y + 1] != -1) add_edge(u, grid[x][y + 1]);
            // Odd-parity `(x + y) % 2 == 1` diagonal links
            if ((x + y) & 1) {
                for (int dy : {-1, 1}) {
                    if (x + 1 <= 4 && 0 <= y + dy && y + dy <= 2 && grid[x + 1][y + dy] != -1) {
                        add_edge(u, grid[x + 1][y + dy]);
                    }
                }
            }
        }
        for (auto &a : adj) {
            std::sort(a.begin(), a.end());
            a.erase(std::unique(a.begin(), a.end()), a.end());
        }

        for (auto &m1 : triple_id)
            for (auto &m2 : m1) m2.fill(-1);
        id_to_triple.clear();
        for (int a = 0; a < N_NODES; ++a)
            for (int b = a + 1; b < N_NODES; ++b)
                for (int c = b + 1; c < N_NODES; ++c) {
                    triple_id[a][b][c] = static_cast<int>(id_to_triple.size());
                    id_to_triple.push_back({a, b, c});
                }
    }

    void solve_retrograde() {
        int S = static_cast<int>(id_to_triple.size()) * N_NODES * 2;
        hounds_win.assign(S, 0);
        dist_to_trap.assign(S, -1);

        std::vector<std::vector<int>> children(S), parents(S);
        std::vector<int> outdeg(S, 0);
        std::vector<uint8_t> valid(S, 0);

        for (int tid = 0; tid < static_cast<int>(id_to_triple.size()); ++tid) {
            auto h = id_to_triple[tid];
            for (int hare = 0; hare < N_NODES; ++hare) {
                if (hare == h[0] || hare == h[1] || hare == h[2]) continue;
                for (int t = 0; t <= 1; ++t) {
                    int s = ((tid * N_NODES) + hare) * 2 + t;
                    valid[s] = 1;
                    if (t == 1) {
                        // Hounds turn: move one hound `hi` to unoccupied `nxt` with NODE_X[nxt] >= NODE_X[hi]
                        for (int idx = 0; idx < 3; ++idx) {
                            int u = h[idx];
                            for (int v : adj[u]) {
                                if (NODE_X[v] < NODE_X[u]) continue;
                                if (v == hare || v == h[0] || v == h[1] || v == h[2]) continue;
                                auto nh = h;
                                nh[idx] = v;
                                int ns = encode(nh, hare, false);
                                children[s].push_back(ns);
                                parents[ns].push_back(s);
                            }
                        }
                    } else {
                        // Hare turn: move to any adjacent unoccupied node
                        for (int v : adj[hare]) {
                            if (v == h[0] || v == h[1] || v == h[2]) continue;
                            int ns = encode(h, v, true);
                            children[s].push_back(ns);
                            parents[ns].push_back(s);
                        }
                    }
                    outdeg[s] = static_cast<int>(children[s].size());
                }
            }
        }

        std::queue<int> q;
        for (int s = 0; s < S; ++s) {
            if (!valid[s]) continue;
            bool hare_turn = ((s & 1) == 0);
            if (hare_turn && outdeg[s] == 0) {
                hounds_win[s] = 1;
                dist_to_trap[s] = 0;
                q.push(s);
            }
        }

        while (!q.empty()) {
            int s = q.front();
            q.pop();
            for (int p : parents[s]) {
                if (!valid[p] || hounds_win[p]) continue;
                bool p_hounds_turn = ((p & 1) == 1);
                if (p_hounds_turn) {
                    // Any winning child wins immediately for Hounds
                    hounds_win[p] = 1;
                    dist_to_trap[p] = dist_to_trap[s] + 1;
                    q.push(p);
                } else {
                    // Hare turn: Hare loses only when ALL exits reach Hounds-win
                    if (--outdeg[p] == 0) {
                        hounds_win[p] = 1;
                        dist_to_trap[p] = dist_to_trap[s] + 1;
                        q.push(p);
                    }
                }
            }
        }
    }

    static State initial_state() { return {{0, 1, 3}, 10, true}; }

    bool can_hounds_force_win(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return hounds_win[s] != 0;
    }

    int moves_to_trap(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return dist_to_trap[s];
    }

    /// Returns optimal next state (`{hounds_arr, hare_pos, next_turn}`), preferring
    /// fastest trap for Hounds (if won) or non-losing / slowest loss for Hare.
    State best_move(const State &st) const {
        auto h = st.hounds;
        std::sort(h.begin(), h.end());
        State best = st;
        bool has_any = false;
        if (st.hounds_turn) {
            int best_score = 1e9;
            for (int idx = 0; idx < 3; ++idx) {
                int u = h[idx];
                for (int v : adj[u]) {
                    if (NODE_X[v] < NODE_X[u]) continue;
                    if (v == st.hare || v == h[0] || v == h[1] || v == h[2]) continue;
                    auto nh = h;
                    nh[idx] = v;
                    std::sort(nh.begin(), nh.end());
                    int ns = encode(nh, st.hare, false);
                    int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                    if (!has_any || score < best_score) {
                        has_any = true;
                        best_score = score;
                        best = {nh, st.hare, false};
                    }
                }
            }
        } else {
            int best_score = -1;
            for (int v : adj[st.hare]) {
                if (v == h[0] || v == h[1] || v == h[2]) continue;
                int ns = encode(h, v, true);
                int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                if (!has_any || score > best_score) {
                    has_any = true;
                    best_score = score;
                    best = {h, v, true};
                }
            }
        }
        return best;
    }
};

} // namespace cpgame
