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
#include "sequence_lemke_recursive.hpp"
#include "loopy_partizan_tartan_hackenbush.hpp"
#include "cp_ultimate_ext.hpp"
#include "surreal_tree_duels_bargaining.hpp"
#include "cp_omnibus_algebra_search.hpp"
#include "cp_matrix_solutions.hpp"
#include "onag_ww_ferguson_epilogue.hpp"
#include "lp_simplex.hpp"
#include "advanced_search_cfr.hpp"

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <ranges>
#include <vector>

using namespace cp;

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
            for (int i = 0; i < (int)s.size(); ++i) if (s[i] != '.') {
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
        std::vector<std::vector<int>> g = {{2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}};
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

    // 枚举小型二分图和全部可行的边使用次数，对拍所有最优方案里必满载的点。
    for (int mask = 0; mask < 16; ++mask) {
        GraphPathGame game(4);
        for (int j = 0; j < 4; ++j)
            if (mask >> j & 1) game.add_edge(j/2, 2+j%2);
        for (int id = 0; id < 81; ++id) {
            std::vector<int> cap(4), used(4), need;
            for (int i=0, x=id; i<4; ++i, x/=3) cap[i]=x%3;
            int best = -1;
            for (int code=0; code<81; ++code) {
                std::fill(used.begin(),used.end(),0);
                int sum = 0;
                bool ok = true;
                for (int j=0,x=code; j<4; ++j,x/=3) {
                    int w=x%3;
                    if (w && !(mask>>j&1)) ok=false;
                    used[j/2]+=w;
                    used[2+j%2]+=w;
                    sum+=w;
                }
                for (int i=0;i<4;++i) if (used[i]>cap[i]) ok=false;
                if (!ok || sum<best) continue;
                if (sum>best) need={0,1,2,3};
                best=sum;
                std::erase_if(need,[&](int i){return !cap[i] || used[i]!=cap[i];});
            }
            assert(need == game.winning_starts(cap));
        }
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
                std::vector<int> r; for (int i = 0; i < n; ++i) r.push_back(i);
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

        assert(solve_linear_system({{1,1},{2,2}}, {3,6}).empty());
        // 有环随机博弈， p0 = 0.5 * 1 + 0.5 * p1, p1 = 0.5 * 0 + 0.5 * p0 -> p0 = 2/3, p1 = 1/3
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
            for (int k : {1, 2}) if (h >= k) {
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
        CoalitionalGame single(1);
        single.v[1] = 7;
        assert(single.shapley_value() == std::vector<double>{7});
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

    // 12. Test Sequence Form, Lemke-Howson, Matrix Special Cases, Everett Recursive, Continuous Poker
    {
        SequenceFormGame sf;
        std::vector<std::pair<double, int>> deals;
        for (int c1 = 0; c1 < 3; ++c1) {
            for (int c2 = 0; c2 < 3; ++c2) if (c1 != c2) {
                double win = (c1 > c2 ? 1.0 : -1.0);
                int t_cc = sf.add_terminal(win);
                int t_cbc = sf.add_terminal(win * 2.0);
                int t_cbf = sf.add_terminal(-1.0);
                int t_bf = sf.add_terminal(1.0);
                int t_bc = sf.add_terminal(win * 2.0);
                int p1_cb = sf.add_decision(true, 3 + c1, {t_cbf, t_cbc});
                int p2_chk = sf.add_decision(false, c2, {t_cc, p1_cb});
                int p2_bet = sf.add_decision(false, 3 + c2, {t_bf, t_bc});
                deals.push_back({1.0 / 6.0, sf.add_decision(true, c1, {p2_chk, p2_bet})});
            }
        }
        assert(std::abs(sf.solve(sf.add_chance(deals)).value + 1.0 / 18.0) < 1e-8);

        auto ne4 = lemke_howson_nash(
            {{2, 2, 0, 1}, {0, 3, 2, 0}, {1, 0, 4, 2}, {3, 1, 0, 3}},
            {{1, 0, 3, 2}, {2, 1, 0, 4}, {0, 3, 1, 1}, {2, 2, 2, 0}});
        assert(std::abs(std::ranges::fold_left(ne4.p, 0.0, std::plus<>{}) - 1.0) < 1e-7);

        assert(std::abs(solve_diagonal_matrix_game({1.0, 2.0, 3.0, 6.0}).value - 0.5) < 1e-9);
        assert(std::abs(solve_diagonal_matrix_game({-5.0, -2.0, -4.0}).value + 20.0 / 19.0) < 1e-9);
        assert(std::abs(solve_nonsingular_matrix_game({{0, 2, -1}, {-2, 0, 3}, {1, -3, 0}}).value) < 1e-8);
        assert(std::abs(solve_by_symmetry_orbits(
            {{3, 1, 0, 4}, {1, 3, 4, 0}, {2, 5, 1, 1}, {5, 2, 1, 1}},
            {{0, 1}, {2, 3}}, {{0, 1}, {2, 3}}).value -
            solve_matrix_game_full({{3, 1, 0, 4}, {1, 3, 4, 0}, {2, 5, 1, 1}, {5, 2, 1, 1}}).value) < 1e-8);

        EverettRecursiveGame eg(1);
        eg.set_state(0, {{2.0, 0.0}, {-1.0, 1.0}}, {{{0.0}, {0.0}}, {{0.0}, {1.0}}});
        assert(std::abs(eg.solve(1e-4).values[0] - (std::sqrt(3.0) - 1.0)) < 1e-6);

        auto lr = solve_uniform_poker_check_bet(2.0);
        auto cb = solve_uniform_poker_check_or_bet(2.0);
        assert(std::abs(lr.value + 0.25) < 1e-12 && std::abs(cb.value - 1.0 / 9.0) < 1e-12);
        auto res_crf = ContinuousPokerDiscretized(8, 2.0, ContinuousPokerDiscretized::Model::CHECK_RAISE_FOLD, 2.0).solve();
        assert(res_crf.max_exploitability < 1e-7);
    }

    // 13. Test Mixed Hackenbush, Overheat, Col/Snort, Tartan, Loopy Sidling, Sylver, Misere Welter, Epstein, Brussels, Hare & Hounds
    {
        PartizanArena A;
        assert(berlekamp_lr_string("LR") == Rational(1, 2));
        assert(berlekamp_lr_string("LLRRL") == Rational(11, 8));
        MixedHackenbush mh(4, {0});
        mh.add_edge(0, 1, 'G'); mh.add_edge(0, 2, 'L'); mh.add_edge(0, 3, 'R');
        assert(A.equiv(mh.to_game(A), A.STAR));

        int one = A.integer(1), two = A.integer(2);
        assert(A.equiv(overheat(A, A.dyadic(1, 1), one, two), A.add(one, A.STAR)));
        assert(A.equiv(build_col_game(3, {{0, 1}, {1, 2}}, A), A.ZERO));
        assert(A.equiv(build_snort_game(3, {{0, 1}, {1, 2}, {0, 2}}, A),
                       A.make_canonical({two}, {A.integer(-2)})));

        std::vector<std::vector<int>> tg = {{0, 1, 0, 1}, {1, 1, 1, 0}, {0, 0, 1, 0}, {1, 0, 0, 1}};
        auto tmv = turning_corners_winning_move(tg);
        assert(tmv.found);
        tg[tmv.r0][tmv.c0] ^= 1; tg[tmv.r0][tmv.c1] ^= 1;
        tg[tmv.r1][tmv.c0] ^= 1; tg[tmv.r1][tmv.c1] ^= 1;
        assert(turning_corners_sg(tg).val() == 0);

        auto sum_draw = LoopyPartizanSolver::solve_sum_draw_loopy(
            2, {{}, {1}}, {{}, {}}, 2, {{}, {}}, {{}, {1}});
        assert(sum_draw.left_to_move[3] == LoopyPartizanSolver::Outcome::DRAW);
        assert(!SylverCoinageSolver::solve_from_moves({2, 3}).first_wins);
        assert(SylverCoinageSolver::solve_from_moves({2, 7}).best_move == 3);

        auto [wm_ok, wm_mv] = welter_winning_move({1ULL, 4ULL, 9ULL, 16ULL, 25ULL}, false);
        assert(wm_ok && wm_mv.first == 16 && wm_mv.second == 13);
        auto [mm_ok, mm_mv] = welter_winning_move({0ULL, 3ULL}, true);
        assert(mm_ok && mm_mv.first == 3 && mm_mv.second == 2);

        auto ep = epstein_put_take_square(35, 100000);
        assert(ep[0] == EpsteinOutcome::PROVEN_P && ep[2] == EpsteinOutcome::DRAW_CLOSED &&
               ep[5] == EpsteinOutcome::PROVEN_P && ep[20] == EpsteinOutcome::PROVEN_P);
        assert(brussels_sprouts_first_wins(1, false) && !brussels_sprouts_first_wins(2, false));

        HareAndHoundsSolver hh;
        auto hst = HareAndHoundsSolver::initial_state();
        assert(hh.can_hounds_force_win(hst) && hh.moves_to_trap(hst) > 0);
    }

    // 14. Test DP of Games, Maker-Breaker, SegTreeNim, PassNim, AlphaBetaSearcher
    {
        auto c3 = dp_of_games_ab_dot(3);
        assert(c3.left_wins_first + c3.right_wins_first >= 20 && dp_of_games_ab_dot(1000000000ULL).left_wins_first > 0);

        MakerBreakerSolver mb(6, {{0, 1, 2, 3, 4}, {1, 2, 3, 4, 5}});
        assert(mb.breaker_guaranteed_by_erdos_selfridge(true));
        int bm = mb.choose_breaker_move(1ULL, 0ULL);
        assert(bm >= 1 && bm <= 4);

        SegTreeNim st({5, 9, 12, 3, 7, 15});
        st.range_xor(1, 5, 6);
        assert(st.range_xor_sum(0, 6) == (5 ^ 15 ^ 10 ^ 5 ^ 1 ^ 15));
        auto [sidx, snval] = st.find_winning_move(0, 6);
        assert(sidx >= 0 && snval < st.point_get(sidx));

        assert(!PassNimSolver::individual_pass_wins({3, 5, 6}, 1, 1));
        assert(PassNimSolver::individual_pass_wins({3, 5, 6}, 2, 1));
        assert(!PassNimSolver::shared_pass_wins({1, 2}, true));
        assert(PassNimSolver::shared_pass_wins({1, 2, 3}, true));

        struct TinySub {
            struct State { int rem = 0; };
            using Move = int;
            bool is_terminal(const State &s) const { return s.rem == 0; }
            int evaluate(const State &s) const { return s.rem == 0 ? -1 : 0; }
            std::vector<Move> legal_moves(const State &s) const {
                std::vector<Move> m; for (int k = 1; k <= 3 && k <= s.rem; ++k) m.push_back(k);
                return m;
            }
            State apply(const State &s, const Move &m) const { return {s.rem - m}; }
            uint64_t hash(const State &s) const { return static_cast<uint64_t>(s.rem) * 0x9e3779b97f4a7c15ULL; }
        } bash;
        AlphaBetaSearcher<TinySub> ab(bash, 10);
        auto ab5 = ab.search({5}, 10);
        assert(ab5.score == 1 && ab5.best_move == 1);
    }

    // 15. Test Surreal Trees, Ordinal Hackenbush, Cutcake, Duels, Blotto, CE, Bargaining, ESS, Voting, Matching, Richman, Penney, Soldiers
    {
        assert(cutcake_value(1, 2) == -1 && cutcake_value(2, 1) == 1 && cutcake_value(2, 4) == -1);
        SeatingCouplesSolver sc, sc_ww;
        sc.precompute(6, false);
        assert(sc.arena.equiv(sc.RnR[5], sc.arena.dyadic(1, 1)));
        assert(sc.arena.equiv(sc.LnR[3], sc.arena.STAR));
        sc_ww.precompute(8, true);
        assert(sc_ww.arena.equiv(sc_ww.LnR[2], sc_ww.arena.integer(1)));
        assert(sc_ww.arena.equiv(sc_ww.RnL[2], sc_ww.arena.integer(-1)));
        assert(sc_ww.arena.equiv(sc_ww.LnL[3], sc_ww.arena.STAR));
        assert(sc_ww.arena.equiv(sc_ww.LnR[5], sc_ww.arena.dyadic(1, 1)));
        assert(sc_ww.arena.equiv(sc_ww.RnL[5], sc_ww.arena.dyadic(-1, 1)));
        assert(sc_ww.arena.equiv(sc_ww.LnL[7], sc_ww.arena.ZERO));
        assert(sc_ww.arena.equiv(sc_ww.LnR[7], sc_ww.arena.ZERO));

        BlueRedTreeHackenbush bt(10000);
        for (int i = 1; i < 10000; ++i) bt.add_edge(i - 1, i, (i & 1) ? 'L' : 'R');
        auto bv = bt.evaluate(0);
        assert(bv.sign() == 1 && std::abs(bv.to_approx_double() - 2.0 / 3.0) < 1e-9);

        assert(OrdinalBracketHackenbush::solve_sum({"1(1)0", "0(0)1"}, '1', '0') == 0);
        assert(OrdinalBracketHackenbush::solve_sum({"LR(LLLL)L", "RL(RRRR)R"}) == 0);

        auto nd = ferguson_noisy_duel([](double t) { return t; }, [](double t) { return t * t; });
        assert(std::abs(nd.optimal_time - (-1.0 + std::sqrt(5.0)) * 0.5) < 1e-9);
        auto sd = ferguson_silent_duel_discretized(15, [](double t) { return t; }, [](double t) { return t; });
        assert(std::abs(sd.value) < 1e-3);
        assert(std::abs(colonel_blotto_solve(4, 4, {1.0, 2.0, 3.0}).value) < 1e-6);

        auto ce = solve_correlated_equilibrium({{6, 2}, {7, 0}}, {{6, 7}, {2, 0}}, 1.0, 1.0);
        assert(ce.payoff_p1 + ce.payoff_p2 > 10.49);
        auto nb = nash_bargaining_solution({{0, 4}, {4, 0}, {3, 3}}, {0, 0}, 0.5);
        assert(std::abs(nb.first - 3.0) < 1e-6 && std::abs(nb.second - 3.0) < 1e-6);
        assert(std::abs(rubinstein_bargaining(0.9, 0.8).first - 0.2 / (1.0 - 0.72)) < 1e-9);
        assert(is_evolutionary_stable({{-1.0, 2.0}, {0.0, 1.0}}, {0.5, 0.5}));
        assert(!is_evolutionary_stable({{0, -1, 1}, {1, 0, -1}, {-1, 1, 0}}, {1.0 / 3, 1.0 / 3, 1.0 / 3}));

        auto vp = weighted_voting_power_indices(51, {49, 49, 2});
        assert(std::abs(vp.shapley_shubik[0] - 1.0 / 3.0) < 1e-9 && std::abs(vp.banzhaf[2] - 1.0 / 3.0) < 1e-9);
        assert((top_trading_cycles({{1, 0, 2}, {2, 1, 0}, {0, 1, 2}}) == std::vector<int>{1, 2, 0}));
        assert((gale_shapley_stable_matching({{0, 1}, {1, 0}}, {{1, 0}, {0, 1}}) == std::vector<int>{0, 1}));

        RichmanBiddingGame rbg(3);
        rbg.set_terminal(0, true);
        rbg.set_terminal(2, false);
        rbg.add_edge_both(1, 0);
        rbg.add_edge_both(1, 2);
        assert(std::abs(rbg.solve()[1] - 0.5) < 1e-9);

        assert(std::abs(penney_win_prob("HT", "THH") - 0.25) < 1e-9);
        assert(penney_optimal_counter("HHT") == "THH");
        assert(conway_soldiers_potential({{0, 0}}, 5) < 0.1);
    }

    // 16. Test Omnibus CP Algebra & Search (Nimber LinAlg, Complement DAG, CF1149E, AGC017D, HDU6173, CF1527B2, Ulam Liar, k-Cops)
    {
        auto la = nimber_matrix_rank_det({{Nimber64(3), Nimber64(5)}, {Nimber64(7), Nimber64(11)}});
        assert(la.rank == 2 && la.det == (Nimber64(3) * Nimber64(11) + Nimber64(5) * Nimber64(7)));
        auto lsol = nimber_solve_linear({{Nimber64(3), Nimber64(5)}, {Nimber64(7), Nimber64(11)}},
                                        {Nimber64(1), Nimber64(2)});
        assert(lsol.has_value());

        auto csg = ComplementDAGSG::compute(5, {{1, 0}, {3, 2}});
        assert((csg == std::vector<int>{0, 0, 1, 1, 2}));
        assert(ComplementDAGSG::solve_ranges(5, {{1, 0}, {3, 2}}, {{0, 1}, {2, 4}}));

        auto lm = dag_layer_xor_invariant(4, {{1, 2}, {2, 3}, {3}, {}}, {5, 3, 2, 1});
        assert(lm.first_wins && !dag_layer_xor_invariant(4, {{1, 2}, {2, 3}, {3}, {}}, lm.new_h).first_wins);

        auto roots_sg = tree_hackenbush_all_roots(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}});
        assert(roots_sg[0] == 4 && roots_sg[4] == 4 && roots_sg[1] == 2 && roots_sg[3] == 2 && roots_sg[2] == 0);

        assert(boring_game_rectangle_xor({{1, 1000000000LL, 1, 1000000000LL}}));
        assert(palindrome_game_winner("010") == -1);
        assert(palindrome_game_winner("001") == 0);
        assert(palindrome_game_winner("1000") == 1);

        assert(UlamLiarSearcher::min_queries(3, 1) == 5);
        assert(UlamLiarSearcher::min_queries(1000000ULL, 1) == 25);

        GeneralCopsAndRobbers petersen(10, 2);
        for (int i = 0; i < 5; ++i) {
            petersen.add_edge(i, (i + 1) % 5);
            petersen.add_edge(i, i + 5);
            petersen.add_edge(i + 5, 5 + (i + 2) % 5);
        }
        assert(!petersen.solve().cops_can_guarantee);
    }

    // 17. Test All 22 Companion Matrix Problem Solvers (CF / AtCoder / Luogu / HDU / POJ)
    {
        assert((cf794e_choosing_carrot({2, 10, 3, 5}) == std::vector<long long>{10, 3, 10, 10}));
        assert(cf1451f_nullify_matrix({{1, 1}, {1, 1}}) && !cf1451f_nullify_matrix({{0, 1}, {1, 0}}));
        assert(cf1147c_thanos_nim({1, 2, 2, 3}) && !cf1147c_thanos_nim({1, 1, 1, 2}));
        assert(cf1537d_deleting_divisors(4) && !cf1537d_deleting_divisors(8) && cf1537d_deleting_divisors(6));
        assert(cf2006a_tree_game(4, {{0, 1}, {0, 2}, {0, 3}}, "?01?") == 1);
        assert(cf1383b_gamegame({1, 1, 1, 0}) == 1 && cf1383b_gamegame({1, 1, 1, 0, 0}) == -1);
        assert(agc010d_decrementing({2, 3}) && !agc010d_decrementing({3, 3}));
        assert(agc029d_grid_game(3, 3, {{1, 1}, {2, 0}}) == 2);
        assert(agc043c_giant_graph(2, {{0, 1}}, {{0, 1}}, {{0, 1}}) > 0);
        assert(!arc087e_prefix_free_game({"0", "1"}, 2));
        assert(arc168b_arbitrary_nim({3, 3, 5}) == -1 && arc168b_arbitrary_nim({5, 5}) == 0);
        assert(abc201d_momotetsu({"+-", "-+"}) == -1 && abc201d_momotetsu({"++", "+-"}) == 1);
        auto [w278, a278, b278] = abc278g_solve(6, 1, 3);
        assert(w278 && a278 == 2 && b278 == 2);
        assert(luogu_p1430_seq_dp({4, -10, 5}) == -1 && luogu_p1430_seq_dp({-10, 5}) == 5);
        assert(luogu_p2575_first_wins({{18}}) && !luogu_p2575_first_wins({{19}}));
        assert((luogu_p2734_two_ends({4, 7, 2, 9, 5, 2}) == std::pair<long long, long long>{18, 11}));
        assert(luogu_p3480_kam_pebbles({3, 5}) && !luogu_p3480_kam_pebbles({3, 3}));
        assert(luogu_p4096_tree_game_dp(5, {{0, 1}, {0, 2}, {1, 3}, {1, 4}}).first == 1);
        assert(hdu1729_sg(10, 3) > 0 && hdu1730_northcott({{1, 3}}) && hdu2509_misere_nim({1, 1}));
        assert(!poj1704_georgia_bob({1, 2, 3}) && poj1704_georgia_bob({1, 2, 4}));
    }

    // 18. Test Epilogue Header (ONAG Remoteness/Suspense/Tiny, WW3 Mock Turtles/Acrostic/Fox/Magic15/Lewthwaite, Ferguson Latin/TU/NTU/All-In)
    {
        CompoundGameEngine ce(7);
        ce.add_edge(0, 1);
        ce.add_edge(1, 2); // comp A at node 0: path len 2 -> R_N=2, R_M=2, S_N=2
        ce.add_edge(3, 4);
        ce.add_edge(3, 5);
        ce.add_edge(5, 6); // comp B at node 3: fork len 1 or 2 -> R_N=1, S_N=2? Wait leaf 4 gives R_N=0 so R_N[3]=1; S_N[3]=1+max_bad/good: even leaf -> 1+0=1? check R_M[3]=1+1=2!
        ce.build();
        assert(ce.rem_norm[0] == 2 && ce.rem_norm[3] == 1);
        assert(ce.rem_mis[0] == 2 && ce.rem_mis[3] == 2);
        assert(ce.conjunctive_normal_wins({0, 3}));
        assert(ce.conjunctive_misere_wins({0, 3}));
        assert(ce.continued_normal_wins({0, 3}) == ((std::max(ce.susp_norm[0], ce.susp_norm[3]) & 1) == 1));
        assert(ce.selective_normal_wins({0, 3}));

        PartizanArena tiny_ar;
        int th = make_tiny(tiny_ar, tiny_ar.dyadic(1, 1));
        int t1 = make_tiny(tiny_ar, tiny_ar.integer(1));
        int t2 = make_tiny(tiny_ar, tiny_ar.integer(2));
        assert(tiny_ar.outcome(tiny_ar.sub(t1, tiny_ar.add(t2, t2))) == PartizanArena::Outcome::L);
        assert(tiny_ar.outcome(tiny_ar.sub(th, tiny_ar.add(t1, t1))) == PartizanArena::Outcome::L);
        assert(tiny_miny_sum_outcome({{Rational(1), 1}, {Rational(2), -3}}) == +1);
        assert(tiny_miny_sum_outcome({{Rational(2), 1}, {Rational(1), -1}}) == -1);
        assert(tiny_miny_sum_outcome({{Rational(1, 2), 2}, {Rational(1, 2), -2}}) == 0);

        assert(mock_turtles_sg(0) == 1 && mock_turtles_sg(1) == 2 && mock_turtles_sg(2) == 4 && mock_turtles_sg(3) == 7);
        assert(mock_turtles_first_wins({0, 1}) && !mock_turtles_first_wins({0, 1, 2, 3})); // 1^2=3, 1^2^4^7=0!
        assert(acrostic_twins_sg(2, 3) == 1);

        FoxAndGeeseSolver fg6(6);
        assert(fg6.geese_win(5, 0, true));
        assert(magic_fifteen_eval(0, 0, true).first == 0);
        assert(!lewthwaite_first_wins(3, 1, 1) && lewthwaite_first_wins(3, 0, 1));

        assert(std::abs(latin_square_zero_sum_solve({{1, 2, 4}, {4, 1, 2}, {2, 4, 1}}).value - 7.0 / 3.0) < 1e-9);
        auto tu = tu_cooperative_nash_solution({{0, 6, -1}, {4, 3, 5}}, {{0, 2, 2}, {-1, 6, 5}});
        assert(std::abs(tu.phi.first - 4.55) < 1e-7 && std::abs(tu.phi.second - 5.45) < 1e-7);
        auto [u1, u2, lam] = ntu_lambda_transfer_solution({{-1, 1}, {0, 3}}, {{1, 3}, {0, -1}});
        assert(std::abs(lam - 2.0) < 1e-6 && std::abs(u1 - 1.25) < 1e-6 && std::abs(u2 - 2.5) < 1e-6);
        auto aie = ferguson_all_in_endgame(100.0, 10.0, 0.1);
        assert(std::abs(aie.ntu_p1_payoff - 65.0 / 6.0) < 1e-6 && std::abs(aie.ntu_p2_payoff - 535.0 / 6.0) < 1e-6);
    }

    // 19. Test 11 Omnibus Contest Problems (AGC016F, ARC105D, CF1110G, CF1194D, CF1363C, P1288, ARC091F, ABC255G, CF768E, CF812E, P2599)
    {
        // AGC016F vs brute-force on 3-node and 4-node DAGs
        assert(solve_agc016f(2, 1, {2, 0}) == 1);
        assert(solve_agc016f(3, 3, {6, 4, 0}) == 6);
        {
            std::vector<std::pair<int, int>> es = {{0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}};
            std::vector<int> out(4, 0);
            for (auto [u, v] : es) out[u] |= 1 << v;
            int bf = 0;
            for (int msk = 0; msk < (1 << es.size()); ++msk) {
                std::vector<int> sg(4, 0);
                for (int u = 3; u >= 0; --u) {
                    int seen = 0;
                    for (size_t i = 0; i < es.size(); ++i)
                        if (((msk >> i) & 1) && es[i].first == u) seen |= 1 << sg[es[i].second];
                    while ((seen >> sg[u]) & 1) ++sg[u];
                }
                if (sg[0] != sg[1]) ++bf;
            }
            assert(solve_agc016f(4, static_cast<int>(es.size()), out) == bf);
        }

        // ARC105D
        assert(arc105d_second_wins({1, 2, 3}));
        assert(!arc105d_second_wins({1, 2}));
        assert(arc105d_second_wins({5, 2, 5, 2}));

        // CF1110G
        assert(cf1110g_white_wins(3, {{0, 1}, {1, 2}}, "WNW"));
        assert(!cf1110g_white_wins(4, {{0, 1}, {1, 2}, {2, 3}}, "WNNW"));
        assert(cf1110g_white_wins(5, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, "NNNNN"));
        assert(!cf1110g_white_wins(4, {{0, 1}, {1, 2}, {1, 3}}, "NNNN"));

        // CF1194D vs DP
        for (int k : {3, 4, 6}) {
            std::vector<int> win(41, 0);
            for (int n = 1; n <= 40; ++n) {
                for (int step : {1, 2, k}) if (n >= step && !win[n - step]) win[n] = 1;
                assert(cf1194d_first_wins(n, k) == (win[n] == 1));
            }
        }

        // CF1363C & Luogu P1288
        assert(!cf1363c_first_wins(3, 2) && cf1363c_first_wins(3, 1) && cf1363c_first_wins(4, 3));
        assert(p1288_first_wins({2, 0, 3}) && !p1288_first_wins({2, 2, 0, 2, 2}) && p1288_first_wins({2, 2, 0, 1}));

        // ARC091F vs brute-force SG
        for (int k : {2, 3, 5}) {
            std::vector<long long> sg(61, 0);
            for (int a = 1; a <= 60; ++a) {
                std::vector<int> seen(65, 0);
                for (int take = 1; take <= a / k; ++take) seen[sg[a - take]] = 1;
                while (seen[sg[a]]) ++sg[a];
                assert(arc091f_sg(a, k) == sg[a]);
            }
        }

        // ABC255G vs brute-force SG
        assert(!abc255g_first_wins({2}, {{2, 0}}));
        assert(!abc255g_first_wins({3}, {{3, 0}, {3, 2}}));
        assert(!abc255g_first_wins({3}, {{3, 0}}));     // 3 -> {1, 2} => SG(3)=0
        assert(abc255g_first_wins({3, 2}, {{3, 0}}));   // SG(3)^SG(2) = 0^2 != 0
        assert(abc255g_first_wins({3, 2}, {{2, 0}, {3, 0}})); // SG(2)=0, SG(3)=2 => win
        {
            std::mt19937 rng255(255);
            for (int tc = 0; tc < 40; ++tc) {
                std::vector<std::pair<long long, long long>> forb;
                for (int x = 1; x <= 16; ++x)
                    for (int y = 0; y < x; ++y)
                        if (rng255() % 5 == 0) forb.push_back({x, y});
                std::vector<int> sg(17, 0);
                for (int x = 1; x <= 16; ++x) {
                    std::vector<int> seen(20, 0);
                    for (int y = 0; y < x; ++y) {
                        bool bad = false;
                        for (auto [fx, fy] : forb) if (fx == x && fy == y) { bad = true; break; }
                        if (!bad) seen[sg[y]] = 1;
                    }
                    while (seen[sg[x]]) ++sg[x];
                }
                for (int x = 0; x <= 16; ++x) {
                    assert(abc255g_first_wins({x}, forb) == (sg[x] != 0));
                    for (int y = x; y <= 16; ++y)
                        assert(abc255g_first_wins({x, y}, forb) == ((sg[x] ^ sg[y]) != 0));
                }
            }
        }

        // CF768E
        std::vector<int> exp768 = {0, 1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 5};
        for (int s = 0; s < static_cast<int>(exp768.size()); ++s) assert(cf768e_sg(s) == exp768[s]);

        // CF812E
        assert(cf812e_swaps(3, {1, 2, 3}, {{1, 2}, {}, {}}) == 0);
        assert(cf812e_swaps(3, {2, 2, 2}, {{1, 2}, {}, {}}) == 3);
        assert(cf812e_swaps(3, {3, 2, 3}, {{1, 2}, {}, {}}) == 1);

        // Luogu P2599
        assert(!p2599_first_wins({3, 3}) && p2599_first_wins({3, 5}));
        assert(!p2599_first_wins({1, 2, 1}) && !p2599_first_wins({3, 2, 3}) && p2599_first_wins({1, 2, 3}));
    }

    // 20. Test Refactored Core Upgrades & Advanced Search / CFR+ / 2D Rect Split SG
    {
        // Shared LinearProgram (lp_simplex.hpp)
        LinearProgram lp(2);
        lp.add_constraint({1.0, 1.0}, LinearProgram::Sense::LE, 4.0);
        lp.add_constraint({2.0, 1.0}, LinearProgram::Sense::LE, 6.0);
        auto lpr = lp.solve({3.0, 2.0}, /*maximize=*/true);
        assert(lpr.feasible && lpr.bounded && std::abs(lpr.objective - 10.0) < 1e-7);
        assert(std::abs(lpr.x[0] - 2.0) < 1e-7 && std::abs(lpr.x[1] - 2.0) < 1e-7);

        // Generic DyadicRational<int, uint32_t> & PartizanArena::from_dyadic / fast integer(200)
        using D32 = DyadicRational<int, uint32_t>;
        D32 d32 = D32::simplest(D32(0), D32::from_parts(0, D32::denom >> 1));
        assert(d32.to_string() == "1/4" && d32.left_child().to_string() == "1/8");
        PartizanArena arena2;
        int big_int = arena2.integer(200);
        assert((arena2.as_integer(big_int) == std::pair<bool, long long>{true, 200LL}));
        auto d64 = DyadicRational<long long>::simplest(0, 1);
        assert(arena2.equiv(arena2.from_dyadic(d64), arena2.dyadic(1, 1)));

        // High-precision 64-bit k-Wythoff (where 53-bit long double loses precision!)
        assert(is_k_wythoff_losing(130277563773199464LL, 430277563773199464LL, 3));
        assert(!is_k_wythoff_losing(130277563773199456LL, 430277563773199456LL, 3));
        assert(!is_k_wythoff_losing(130277563773199465LL, 430277563773199465LL, 3));

        // GreenHackenbush empty & multi-ground
        assert(GreenHackenbush(0).grundy() == 0);
        GreenHackenbush multi_gh(3);
        multi_gh.add_edge(0, 1);
        multi_gh.add_edge(1, 2);
        multi_gh.add_edge(2, 0);
        assert(multi_gh.grundy({0, 2}) == 1);

        // WeightedGraphGame accessors
        WeightedGraphGame wg2(2);
        wg2.add_edge(0, 1, 7);
        auto wg_dp = wg2.solve();
        assert(WeightedGraphGame::min_val(wg_dp, 0) == 7 && WeightedGraphGame::max_val(wg_dp, 1) == 0);

        // LoopyPartizanSolver O(V+E) draw-loopy BFS & MisereQuotientSolver congruence closure
        auto dr = LoopyPartizanSolver::solve_draw_loopy(
            3, {{1}, {}, {0}}, {{0}, {}, {1}});
        assert(dr.left_to_move[1] == LoopyPartizanSolver::Outcome::WIN_R);
        assert(dr.right_to_move[1] == LoopyPartizanSolver::Outcome::WIN_L);
        assert(dr.left_to_move[0] == LoopyPartizanSolver::Outcome::WIN_L); // 0 -> 1 where R has no move

        MisereQuotientSolver sub12(8, [](int h) {
            std::vector<std::vector<int>> r;
            if (h >= 1) r.push_back({h - 1});
            if (h >= 2) r.push_back({h - 2});
            return r;
        });
        auto qm = sub12.build_quotient_monoid(4, 32, 8);
        assert(qm.closed);
        for (int a = 0; a <= 4; ++a) {
            assert(qm.first_wins_sum({a}) == sub12.first_wins_misere({a}));
            for (int b = a; b <= 4; ++b) {
                assert(qm.first_wins_sum({a, b}) == sub12.first_wins_misere({a, b}));
                for (int c = b; c <= 4; ++c) {
                    assert(qm.first_wins_sum({a, b, c}) == sub12.first_wins_misere({a, b, c}));
                }
            }
        }

        // AlphaBetaSearcher<Game, long long>
        struct MiniNim {
            using State = int;
            using Move = int;
            bool is_terminal(int s) const { return s == 0; }
            long long evaluate(int s) const { return s == 0 ? -1000000000000LL : 0LL; }
            std::vector<int> legal_moves(int s) const {
                std::vector<int> m;
                for (int k = 1; k <= std::min(3, s); ++k) m.push_back(k);
                return m;
            }
            int apply(int s, int k) const { return s - k; }
            uint64_t hash(int s) const { return static_cast<uint64_t>(s); }
        } mini_nim;
        AlphaBetaSearcher<MiniNim, long long> ab64(mini_nim, 10);
        auto ab_res = ab64.search(5, 8);
        assert(ab_res.score == 1000000000000LL && ab_res.best_move == 1);

        // ProofNumberSearch (df-pn) on 3x4 Chomp (normal play: eating last safe cell wins; root is guaranteed First win)
        struct ChompGame {
            using State = uint32_t; // 3 rows x 4 cols bitmask of remaining cells (excluding poison (0,0))
            using Move = int;       // cell index r*4 + c eaten (clears all r'>=r, c'>=c)
            int R = 3, C = 4;
            bool is_terminal(State s) const { return s == 0; }
            bool current_player_won(State s) const { (void)s; return false; }
            std::vector<int> legal_moves(State s) const {
                std::vector<int> m;
                for (int i = 0; i < R * C; ++i) if ((s >> i) & 1U) m.push_back(i);
                return m;
            }
            State apply(State s, int mv) const {
                int r0 = mv / C, c0 = mv % C;
                for (int r = r0; r < R; ++r)
                    for (int c = c0; c < C; ++c) s &= ~(1U << (r * C + c));
                return s;
            }
            uint64_t hash(State s) const { return static_cast<uint64_t>(s); }
        } chomp;
        uint32_t chomp_root = ((1U << 12) - 1U) ^ 1U; // all except poison (0,0)
        ProofNumberSearch<ChompGame> dfpn(chomp);
        auto pns_res = dfpn.solve(chomp_root);
        assert(pns_res.solved && pns_res.first_player_wins && pns_res.has_winning_move);
        auto after_mv = dfpn.solve(chomp.apply(chomp_root, pns_res.winning_move));
        assert(after_mv.solved && !after_mv.first_player_wins);

        // CFRPlusSolver vs exact SequenceFormGame on ContinuousPokerDiscretized (6 buckets)
        ContinuousPokerDiscretized cpd(6, 2.0, ContinuousPokerDiscretized::Model::LA_RELANCE);
        int sf_root = -1;
        SequenceFormGame sfg = cpd.build_tree(sf_root);
        auto exact_sf = sfg.solve(sf_root);
        auto cfr_sf = CFRPlusSolver::solve(sfg, sf_root, 3000);
        assert(std::abs(cfr_sf.value - exact_sf.value) < 1e-3);

        // MCTSSearcher on MiniNim (from pile 5, winning move is 1 since 4 is losing for take 1..3)
        MCTSSearcher<MiniNim> mcts(mini_nim, 1.4, 1e12, 123ULL);
        auto [mcts_mv, mcts_ok] = mcts.search(5, 1500);
        assert(mcts_ok && mcts_mv == 1);

        // RectSplitSG & CF138D World of Darkraft
        assert(cf138d_first_wins({"L"}));
        assert(!cf138d_first_wins({"LL"}));
        assert(!cf138d_first_wins({"XX"}));
        assert(cf138d_first_wins({"LL", "LL"}));
        assert(!cf138d_first_wins({"LR", "RL"}));
        assert(cf138d_first_wins({"X.", ".."}));
    }

    // 31. C++23 ranges, views, fold_left, contains & deducing-this composability check
    {
        auto odd_nim_heaps = std::views::iota(1, 6)
                           | std::views::filter([](int x) { return x % 2 == 1; })
                           | std::ranges::to<std::vector>();
        assert(odd_nim_heaps == (std::vector<int>{1, 3, 5}));
        assert(anti_icg_first_wins(odd_nim_heaps));
        assert(std::ranges::contains(odd_nim_heaps, 3));
        auto sum_xor = std::ranges::fold_left(odd_nim_heaps, 0, std::bit_xor<>{});
        assert(sum_xor == (1 ^ 3 ^ 5));
        int zip_dot = 0;
        for (auto [x, y] : std::views::zip(odd_nim_heaps, odd_nim_heaps)) zip_dot += x * y;
        assert(zip_dot == 35);
    }

    std::cout << "All 30 C++23 game theory header tests passed!\n";
    return 0;
}
