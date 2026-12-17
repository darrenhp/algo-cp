#include "nimber.hpp"
#include "dyadic_rational.hpp"
#include "partizan_solver.hpp"
#include "graph_game.hpp"
#include "cat_mouse_game.hpp"
#include "graph_path_game.hpp"
#include "green_hackenbush.hpp"
#include "weighted_graph_game.hpp"
#include "take_break_sg.hpp"
#include "wythoff_fibonacci.hpp"
#include "matrix_game_simplex.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace cpgame;

int main() {
    // 1. Test Nimber64
    {
        Nimber64 a(3), b(5);
        assert((a * b).val() == 15);
        assert((a * Nimber64(6)).val() == 13);
        assert((Nimber64(2) * Nimber64(3)).val() == 1);
        assert((Nimber64(256) * Nimber64(256)).val() == 384); // 3/2 * 256 = 384
        Nimber64 x(0x123456789abcdef0ULL);
        assert((x * x.inv()).val() == 1);
        assert((x.sqrt() * x.sqrt()) == x);
        auto roots = Nimber64::solve_quadratic_monic(x * x + x);
        assert(roots.size() == 2);
        assert(roots[0] == x || roots[1] == x);
        assert((roots[0] * roots[0] + roots[0]) == (x * x + x));
    }

    // 2. Test DyadicRational & NumberAndStar
    {
        using D = DyadicRational<long long>;
        assert(D::simplest(D(0), D(1)) == D::from_parts(0, D::denom >> 1));
        assert(D::simplest(D(-1), D(1)) == D(0));
        assert(D::simplest(D(1), D(3)) == D(2));

        // Push test from maspypy/library
        std::vector<std::string> states = {"LR", ".RL", ".R", "RRL"};
        auto get_ops = [](const std::string &s) {
            std::vector<std::string> l, r;
            for (int i = 0; i < (int)s.size(); ++i) {
                if (s[i] == '.') continue;
                std::string t = s;
                char x = '.';
                int p = i;
                while (p >= 0) {
                    std::swap(x, t[p--]);
                    if (x == '.') break;
                }
                if (s[i] == 'L') l.push_back(t);
                else r.push_back(t);
            }
            return std::make_pair(l, r);
        };
        auto mp = solve_partizan_game(states, get_ops);
        assert(mp["LR"].to_string() == "-3/2");
        assert(mp[".RL"].to_string() == "7/4");
        assert(mp[".R"].to_string() == "-2");
        assert(mp["RRL"].to_string() == "13/8");
    }

    // 3. Test CatAndMouseGame (LeetCode 913 canonical example -> Draw = 0)
    {
        std::vector<std::vector<int>> g = {
            {2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}
        };
        CatAndMouseGame cm(6, g);
        assert(cm.result(1, 2, 0) == 0);

        // Simple line graph 0 - 1 - 2: mouse at 1, cat at 2, mouse turn -> mouse wins in 1 turn
        std::vector<std::vector<int>> line = {{1}, {0, 2}, {1}};
        CatAndMouseGame cm2(3, line);
        assert(cm2.result(1, 2, 0) == 1);
        assert(cm2.turns_to_end(1, 2, 0) == 1);
    }

    // 4. Test GraphPathGame (Bipartite game on 0 - 1 - 2, cap = 1)
    {
        GraphPathGame gp(3);
        gp.add_edge(0, 1);
        gp.add_edge(1, 2);
        auto wins = gp.winning_starts({1, 1, 1});
        // Maximum matching has size 1 ({0,1} or {1,2}); only vertex 1 is in EVERY max matching!
        assert(wins == std::vector<int>({1}));
    }

    // 5. Test GreenHackenbush (Fusion Principle: odd cycle = 1, even cycle = 0)
    {
        GreenHackenbush gh_tri(3);
        gh_tri.add_edge(0, 1);
        gh_tri.add_edge(1, 2);
        gh_tri.add_edge(2, 0);
        assert(gh_tri.grundy(0) == 1);

        GreenHackenbush gh_sq(4);
        gh_sq.add_edge(0, 1);
        gh_sq.add_edge(1, 2);
        gh_sq.add_edge(2, 3);
        gh_sq.add_edge(3, 0);
        assert(gh_sq.grundy(0) == 0);
    }

    // 6. Test WeightedGraphGame (Min-Max Dijkstra with cycle)
    {
        WeightedGraphGame wg(3);
        wg.add_edge(0, 1, 5);
        wg.add_edge(0, 2, 10);
        wg.add_edge(1, 0, 1); // Cycle 0 <-> 1
        auto dp = wg.solve();
        // From 0, Min's turn: can go 0->2 (cost 10) or 0->1->...; Max at 1 wants cycle (INF) or 1->0->2 (11).
        // So Min at 0 goes directly to 2 with cost 10.
        assert(dp[0] == 10);
        // From 1, Max's turn: goes 1->0, then Min at 0 goes 0->2 (total 11).
        assert(dp[(1 << 1) | 1] == 11);
    }

    // 7. Test TakeAndBreak, Wythoff/Fibonacci, Zero-Sum Matrix Game
    {
        auto sg = compute_take_break_sg(
            8,
            [](int n) {
                std::vector<int> r;
                for (int i = 0; i < n; ++i) r.push_back(i);
                return r;
            },
            [](int n) {
                std::vector<std::pair<int, int>> s;
                for (int a = 1; a * 2 <= n; ++a) s.push_back({a, n - a});
                return s;
            });
        // Lasker's Nim: sg(3)=4, sg(4)=3
        assert(sg[3] == 4 && sg[4] == 3);
        assert(anti_icg_first_wins({1, 1}) == true);
        assert(anti_icg_first_wins({1, 2}) == true);
        assert(anti_icg_first_wins({2, 2}) == false);

        assert(is_wythoff_losing(1, 2) && is_wythoff_losing(3, 5));
        assert(!is_wythoff_losing(2, 3));
        assert(fibonacci_nim_winning_move(13) == 0);
        assert(fibonacci_nim_winning_move(12) == 1); // 12 = 8 + 3 + 1

        // Rock-Paper-Scissors value = 0
        double v = solve_zero_sum_matrix_game({{0, -1, 1}, {1, 0, -1}, {-1, 1, 0}});
        assert(std::abs(v) < 1e-7);
    }

    std::cout << "All C++20 game theory tests passed!\n";
    return 0;
}
