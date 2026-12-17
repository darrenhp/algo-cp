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
#include "nimber_log.hpp"
#include "moore_nim.hpp"
#include "game_counting.hpp"
#include "stochastic_game.hpp"
#include "partizan_thermograph.hpp"
#include "misere_loopy_octal.hpp"
#include "zero_sum_complete.hpp"
#include "general_sum_coalitional.hpp"
#include "puzzles_solitaire.hpp"
#include "cp_advanced_games.hpp"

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

    // 8. Test NimberLog (GF(2^64)^x discrete log), Moore's Nim_k, Welter, FWT, Stochastic
    {
        Nimber64 g(NimberLog::ROOT_64);
        unsigned long long e = 123456789012345ULL;
        Nimber64 y = g.pow(e);
        assert(NimberLog::discrete_log(g, y) == e);
        assert(NimberLog::discrete_log(Nimber64(3), Nimber64(3).pow(2)) == 2);
        Nimber64 base(42), target = base.pow(777);
        unsigned long long dlog = NimberLog::discrete_log(base, target);
        assert(base.pow(dlog) == target);

        // Moore's Nim_2: three equal piles (5, 5, 5) -> bit counts are 3 or 0, divisible by 2+1=3 -> losing!
        assert(is_moore_nim_k_losing({5, 5, 5}, 2) == true);
        assert(is_moore_nim_k_losing({5, 5, 4}, 2) == false);

        // Welter's Game: (0,1)->0, (1,2)->2, (2,3)->0, (1,3,5)->mex check
        assert(welter_grundy({0, 1}) == 0);
        assert(welter_grundy({1, 2}) == 2);
        assert(welter_grundy({2, 3}) == 0);
        // Silver Dollar (no jumping): (1, 2) -> 0
        assert(silver_dollar_grundy({1, 2}) == 0);
        assert(silver_dollar_grundy({0, 2}) == 1);

        // FWT XOR convolution: [1, 1, 0, 0] * [1, 0, 1, 0] -> [1, 1, 1, 1]
        std::vector<long long> A = {1, 1, 0, 0}, B = {1, 0, 1, 0};
        fwt_xor(A, false);
        fwt_xor(B, false);
        for (int i = 0; i < 4; ++i) A[i] = A[i] * B[i] % 998244353LL;
        fwt_xor(A, true);
        assert((A == std::vector<long long>{1, 1, 1, 1}));

        // SG Period detection on Dawson's Kayles / Subtraction {1, 3, 4} (period 7: 0,1,0,1,2,3,2)
        std::vector<int> sub(60, 0);
        for (int i = 1; i < 60; ++i) {
            bool vis[5] = {};
            for (int d : {1, 3, 4}) if (i >= d) vis[sub[i - d]] = true;
            while (vis[sub[i]]) ++sub[i];
        }
        auto [mu, lam] = detect_sg_period(sub);
        assert(lam == 7 && mu == 0);

        // Stochastic cyclic game: p0 = 0.5 * 1 + 0.5 * p1, p1 = 0.5 * 0 + 0.5 * p0 -> p0 = 2/3, p1 = 1/3
        auto sol = solve_linear_system({{1.0, -0.5}, {-0.5, 1.0}}, {0.5, 0.0});
        assert(std::abs(sol[0] - 2.0 / 3.0) < 1e-9 && std::abs(sol[1] - 1.0 / 3.0) < 1e-9);
    }

    // 9. Test PartizanArena, Thermograph, Cooling/Heating, Atomic Weight (Winning Ways I-II)
    {
        PartizanArena A;
        int one = A.integer(1), two = A.integer(2), half = A.dyadic(1, 1);
        assert(A.equiv(A.make_canonical({A.ZERO}, {A.make_canonical({one}, {A.ZERO})}), one));
        assert(A.equiv(A.make_canonical({A.ZERO}, {A.make_canonical({half}, {A.integer(-1)})}), half));
        assert(A.as_number(A.make_canonical({A.dyadic(1, 3)}, {A.dyadic(3, 2)})).second == Rational(1, 2)); // {1/8 | 3/4} = 1/2
        assert(A.outcome(A.UP) == PartizanArena::Outcome::L);
        assert(A.outcome(A.add(A.UP, A.STAR)) == PartizanArena::Outcome::N);
        assert(A.outcome(A.add(A.add(A.UP, A.UP), A.STAR)) == PartizanArena::Outcome::L);

        int pm1 = A.make_canonical({one}, {A.integer(-1)});
        int g2pm1 = A.make_canonical({two}, {pm1});
        auto tg2pm = A.thermograph(g2pm1);
        assert(tg2pm.mean == Rational(1) && tg2pm.temperature == Rational(1));

        int sw = A.make_canonical({two}, {A.integer(-1)});
        assert(A.equiv(A.cool(sw, Rational(3, 2)), A.add(half, A.STAR)));
        assert(A.equiv(A.cool(sw, Rational(2)), half));
        assert(A.equiv(A.add(half, A.heat(A.STAR, Rational(3, 2))), sw));

        assert(A.as_integer(A.atomic_weight(A.STAR)).second == 0);
        assert(A.as_integer(A.atomic_weight(A.UP)).second == 1);
        assert(A.as_integer(A.atomic_weight(A.DOWN)).second == -1);
        int down2 = A.make_canonical({A.add(A.DOWN, A.STAR)}, {A.ZERO});
        assert(A.as_integer(A.atomic_weight(down2)).second == -2);

        auto td23 = A.thermograph(A.domineering(2, 3));
        assert(td23.mean == Rational(3, 4) && td23.temperature == Rational(5, 4));
        auto [cidx, nxt] = A.thermostrat_move({pm1, sw}, true);
        assert(cidx == 1 && A.equiv(nxt, two));
    }

    // 10. Test Octal Arithmetic Period, Smith Loopy SG, Misere Quotient, Nimstring
    {
        auto kayles = OctalGameSolver::compute_sg("0.77", 140);
        assert(OctalGameSolver::detect_arithmetic_period(kayles).period == 12);
        auto dawson = OctalGameSolver::compute_sg("0.137", 140);
        assert(OctalGameSolver::detect_arithmetic_period(dawson).period == 34);

        SmithLoopySG sm(4);
        sm.add_edge(0, 1); sm.add_edge(1, 0);
        sm.add_edge(0, 2); sm.add_edge(1, 2);
        sm.add_edge(3, 2);
        sm.solve();
        assert(sm.sg[2] == 0 && sm.sg[3] == 1 && sm.sg[0] == -1);
        assert(sm.outcome_single(0) == 1 && sm.outcome_sum({0, 3}) == 0);

        MisereQuotientSolver mq(8, [](int h) {
            std::vector<std::vector<int>> res;
            for (int k : {1, 2}) {
                if (h < k) continue;
                int rem = h - k;
                if (rem == 0) res.push_back({});
                else {
                    res.push_back({rem});
                    for (int a = 1; a * 2 <= rem; ++a) res.push_back({a, rem - a});
                }
            }
            return res;
        });
        assert(mq.first_wins_misere({1}) == false && mq.first_wins_misere({2}) == true);

        NimstringSolver ns1(1);
        for (int i = 0; i < 4; ++i) ns1.add_string(0, -1);
        auto [d1, s1] = ns1.solve_exact_dp();
        assert(d1 == -1 && s1 == 0);
    }

    // 11. Test Ferguson II-IV, Puzzles, and CP Contest Advanced Games
    {
        std::vector<std::vector<double>> A = {{3, 0, 1}, {1, 4, 2}, {2, 2, 3}};
        auto msol = solve_matrix_game_full(A);
        for (int j = 0; j < 3; ++j) {
            double colv = 0;
            for (int i = 0; i < 3; ++i) colv += msol.p[i] * A[i][j];
            assert(colv >= msol.value - 1e-6);
        }
        assert(std::abs(solve_2xn_envelope({3, -1, 2, 0}, {-2, 4, 1, 5}).value -
                        solve_matrix_game_full({{3, -1, 2, 0}, {-2, 4, 1, 5}}).value) < 1e-6);
        assert(std::abs(fictitious_play({{0, -1, 1}, {1, 0, -1}, {-1, 1, 0}}, 5000).value) < 0.05);

        ShapleyStochasticGame shg(2);
        shg.set_state(0, {{1, -1}, {-1, 1}}, {{{0.5, 0.0}, {0.2, 0.3}}, {{0.1, 0.4}, {0.3, 0.2}}});
        shg.set_state(1, {{2, 0}, {1, 3}}, {{{0.3, 0.2}, {0.4, 0.1}}, {{0.2, 0.3}, {0.1, 0.4}}});
        auto [sv, spols] = shg.solve();
        assert(sv[1] > sv[0]);
        (void)spols;

        auto eqs = bimatrix_mixed_nash({{2, 0}, {0, 1}}, {{1, 0}, {0, 2}});
        assert(eqs.size() == 3);
        CoalitionalGame cg(3);
        cg.v[0b011] = cg.v[0b101] = cg.v[0b111] = 1.0;
        assert(std::abs(cg.shapley_value()[0] - 2.0 / 3.0) < 1e-9);
        assert(std::abs(cg.nucleolus(80)[0] - 1.0) < 1e-4);

        ShannonSwitchingGame sh_k4(4);
        for (int u = 0; u < 4; ++u) for (int v = u + 1; v < 4; ++v) sh_k4.add_edge(u, v);
        assert(sh_k4.short_wins_second(0, 3));

        PegSolitaireSolver peg({{0, 0}, {0, 1}, {0, 2}, {0, 3}});
        assert(peg.solve((1ULL << 0) | (1ULL << 1), (1ULL << 2)).size() == 1);
        ExactCoverDLX dlx(4);
        dlx.add_row(0, {0, 1}); dlx.add_row(1, {2}); dlx.add_row(2, {3});
        assert(dlx.search());
        GameOfLifeGrid gol(5, 5, false);
        gol.set(2, 1); gol.set(2, 2); gol.set(2, 3);
        assert(gol.detect_cycle(20) == std::make_pair(0, 2));

        XorTrieSG<4> trie;
        int rt = -1;
        rt = trie.insert(rt, 0); rt = trie.insert(rt, 1); rt = trie.insert(rt, 3);
        assert(trie.global_mex(rt) == 2);
        trie.apply_xor(rt, 2);
        assert(trie.global_mex(rt) == 0);

        assert(!pocky_game_first_wins({2, 2}) && pocky_game_first_wins({3, 2}));
        assert(solve_deque_peaks_diff({10, 2, 0}) == -8);
        assert(euclid_game_first_wins(25, 7));
        assert(xor_basis_zero_wins({3ULL, 3ULL}, {1, 0}));
        assert(candy_piles_first_wins({2}) && !candy_piles_first_wins({1}));
        assert(tree_tag_alice_wins({{1}, {0, 2}, {1, 3}, {2}}, 0, 3, 1, 2));
        assert(tree_has_perfect_matching({{1}, {0}}));
        assert(mousetrap_min_ops({{1}, {0, 2, 3}, {1}, {1}}, 0, 3) == 1);
        assert(contour_minimax_dp({{5, 1}}, {{1, 3}}) == 2);
        assert(count_moore_nim_p_states(4, 2, 1) == 3);
    }

    std::cout << "All C++20 game theory tests passed!\n";
    return 0;
}
