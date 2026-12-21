#pragma once
#include "graph_game.hpp"
#include <cassert>
#include <vector>

// 猫鼠追逐。状态由鼠的位置、猫的位置和行动方组成，鼠进洞或被捕即结束。
namespace cp {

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
                        forced[s] = (t == 0 ? GraphGame::Outcome::Win : GraphGame::Outcome::Lose);
                        continue;
                    }
                    if (m == c) {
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

}
