#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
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
                        int mx = -1;
                        for (int to : adj[p]) if (end_turn[to] + 1 > mx) {
                            mx = end_turn[to] + 1;
                            best_strategy[p] = to;
                        }
                        end_turn[p] = mx;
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
