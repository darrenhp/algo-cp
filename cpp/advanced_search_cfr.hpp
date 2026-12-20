#pragma once
#include "sequence_lemke_recursive.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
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
                    std::fill(sig[h].begin(), sig[h].end(), 1.0 / k);
                }
            }
        };

        auto cfr_pass = [&](auto &self,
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
                for (const auto &e : nd.children) val += e.prob * self(self, e.to, p1, p2, pc * e.prob, target_player, iter_w);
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
                child_u[a] = self(self, nd.children[a].to, np1, np2, pc, target_player, iter_w);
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
            cfr_pass(cfr_pass, root, 1.0, 1.0, 1.0, 1, w);
            update_sigma(game.p1_choices, reg1, delta1, sig1);
            cfr_pass(cfr_pass, root, 1.0, 1.0, 1.0, 2, w);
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

        auto eval_ev = [&](auto &self, int u) -> double {
            const auto &nd = game.nodes[u];
            if (nd.type == SequenceFormGame::NodeType::TERMINAL) return nd.payoff;
            if (nd.type == SequenceFormGame::NodeType::CHANCE) {
                double v = 0.0;
                for (const auto &e : nd.children) v += e.prob * self(self, e.to);
                return v;
            }
            const auto &beh = (nd.type == SequenceFormGame::NodeType::PLAYER1)
                ? sol.behavioral_p1[nd.info_set] : sol.behavioral_p2[nd.info_set];
            double v = 0.0;
            for (size_t a = 0; a < nd.children.size(); ++a) v += beh[a] * self(self, nd.children[a].to);
            return v;
        };
        sol.value = eval_ev(eval_ev, root);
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
        std::sort(children.begin(), children.end());
        children.erase(std::unique(children.begin(), children.end()), children.end());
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
