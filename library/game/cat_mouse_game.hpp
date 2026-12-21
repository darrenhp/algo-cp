

#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <ranges>
#include <vector>

namespace cp {

// General Directed Graph Two-Player Game (Retrograde Analysis)
// Reference: maspypy/library game/graph_game.hpp, adapted to AtCoder Library style.
// Rules:
// - Normal play on arbitrary directed graph (cycles allowed): unable to move -> lose.
// - States not reaching terminal Win/Lose states converge to Draw.
// - Computes optimal turn counts: winner minimizes end_turn, loser maximizes end_turn.
struct GraphGame {
    enum class Outcome : int { Draw = 0, Win = 1, Lose = -1 };

    int n;
    std::vector<std::vector<int>> adj, radj;
    std::vector<Outcome> outcome;
    std::vector<int> end_turn;
    std::vector<int> best_strategy;

    explicit GraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].push_back(v);
        radj[v].push_back(u);
    }

    // Solve with optional forced terminal states (e.g. explicit win/lose outcomes)
    // forced[v] == Win / Lose overrides outgoing transitions from v.
    void solve(const std::vector<Outcome> &forced = {}) {
        std::vector<int> outdeg(n);
        outcome.assign(n, Outcome::Draw);
        end_turn.assign(n, std::numeric_limits<int>::max() / 2);
        best_strategy.assign(n, -1);

        // Two-stage / layered BFS guarantees exact shortest-win & longest-lose end_turn!
        std::queue<int> que;
        for (int v = 0; v < n; ++v) {
            outdeg[v] = static_cast<int>(adj[v].size());
            if (!forced.empty() && forced[v] != Outcome::Draw) {
                outcome[v] = forced[v];
                end_turn[v] = 0;
                que.push(v);
            } else if (outdeg[v] == 0) {
                outcome[v] = Outcome::Lose;
                end_turn[v] = 0;
                que.push(v);
            }
        }

        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (int p : radj[v]) if (outcome[p] == Outcome::Draw) {
                if (outcome[v] == Outcome::Lose) {
                    outcome[p] = Outcome::Win;
                    end_turn[p] = end_turn[v] + 1;
                    best_strategy[p] = v;
                    que.push(p);
                } else { // outcome[v] == Outcome::Win
                    if (--outdeg[p] == 0) {
                        outcome[p] = Outcome::Lose;
                        int best = *std::ranges::max_element(adj[p], {}, [&](int to) { return end_turn[to]; });
                        best_strategy[p] = best;
                        end_turn[p] = end_turn[best] + 1;
                        que.push(p);
                    }
                }
            }
        }
    }
};

// Luogu P1288: cycle of edge weights w[0..n-1]; win iff contiguous positive run from 0 in CW or CCW is odd.
inline bool p1288_first_wins(const std::vector<int> &w) {
    int n = static_cast<int>(w.size()), cw = 0, ccw = 0;
    while (cw < n && w[cw] > 0) ++cw;
    while (ccw < n && w[n - 1 - ccw] > 0) ++ccw;
    return (cw & 1) || (ccw & 1);
}

} // namespace cp

#include <cassert>
#include <vector>

namespace cp {

// Cat and Mouse Pursuit-Evasion Game on an arbitrary directed/undirected graph.
// State encoding: id(mouse, cat, turn) where turn in {0 (Mouse), 1 (Cat)}.
// - Hole is vertex 0 (configurable): Mouse reaching hole -> Mouse wins (even if Cat can reach later).
// - Cat catching Mouse (cat == mouse) -> Cat wins.
// - Cycles without capture or escape -> Draw.
struct CatAndMouseGame {
    int n;
    int hole;
    bool cat_can_enter_hole;
    GraphGame game;

    CatAndMouseGame(int n_, const std::vector<std::vector<int>> &g, int hole_ = 0, bool cat_can_enter_hole_ = false)
        : n(n_), hole(hole_), cat_can_enter_hole(cat_can_enter_hole_), game(2 * n_ * n_) {
        std::vector<GraphGame::Outcome> forced(2 * n * n, GraphGame::Outcome::Draw);

        for (int m = 0; m < n; ++m) {
            for (int c = 0; c < n; ++c) {
                for (int t = 0; t < 2; ++t) {
                    int s = state_id(m, c, t);
                    if (m == hole) {
                        // Mouse turn: Win; Cat turn: Lose
                        forced[s] = (t == 0 ? GraphGame::Outcome::Win : GraphGame::Outcome::Lose);
                        continue;
                    }
                    if (m == c) {
                        // Cat turn: Win; Mouse turn: Lose
                        forced[s] = (t == 1 ? GraphGame::Outcome::Win : GraphGame::Outcome::Lose);
                        continue;
                    }
                    if (t == 0) {
                        for (int nm : g[m]) game.add_edge(s, state_id(nm, c, 1));
                    } else {
                        for (int nc : g[c]) if (cat_can_enter_hole || nc != hole) game.add_edge(s, state_id(m, nc, 0));
                    }
                }
            }
        }
        game.solve(forced);
    }

    int state_id(int mouse, int cat, int turn) const noexcept {
        return ((mouse * n + cat) << 1) | turn;
    }

    // Returns: 1 if Mouse wins, 2 if Cat wins, 0 if Draw (from state (mouse, cat, turn))
    int result(int mouse, int cat, int turn = 0) const noexcept {
        auto out = game.outcome[state_id(mouse, cat, turn)];
        if (out == GraphGame::Outcome::Draw) return 0;
        if (turn == 0) return out == GraphGame::Outcome::Win ? 1 : 2;
        return out == GraphGame::Outcome::Win ? 2 : 1;
    }

    int turns_to_end(int mouse, int cat, int turn = 0) const noexcept {
        return game.end_turn[state_id(mouse, cat, turn)];
    }
};

} // namespace cp
