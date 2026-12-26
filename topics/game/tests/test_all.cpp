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

// 模板按编译参数决定是否启用断言。即使传入 -DNDEBUG，下面测试本身的断言仍须执行。
#undef NDEBUG
#include <cassert>
#include <climits>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <ranges>
#include <vector>

using namespace cp;

// 穷举小石堆的全部合法走法，独立核对威佐夫和斐波那契取石的公式。
void check_stone_games() {
    constexpr int N = 28;
    for (int k = 1; k <= 6; ++k) {
        bool lose[N + 1][N + 1]{};
        for (int a = 0; a <= N; ++a) for (int b = 0; b <= N; ++b) {
            bool win = false;
            for (int x = 0; x <= a; ++x) for (int y = 0; y <= b; ++y) {
                if (x + y == 0 || (x && y && std::abs(x - y) >= k)) continue;
                win |= lose[a - x][b - y];
            }
            lose[a][b] = !win;
            assert(is_k_wythoff_losing(a, b, k) == !win);
            if (k == 1) assert(is_wythoff_losing(a, b) == !win);
        }
    }
    assert(!is_wythoff_losing(LLONG_MAX, 0));
    assert(!is_wythoff_losing(LLONG_MAX, LLONG_MAX));
    assert(is_k_wythoff_losing(LLONG_MAX, 1, LLONG_MAX - 1));
    int move[N + 1][N + 1]{};
    for (int n = 1; n <= N; ++n) {
        for (int limit = 1; limit <= n; ++limit) {
            for (int take = 1; take <= limit; ++take) {
                if (!move[n - take][std::min(n - take, 2 * take)]) {
                    move[n][limit] = take;
                    break;
                }
            }
        }
        assert(fibonacci_nim_winning_move(n) == move[n][n - 1]);
    }
    assert(fibonacci_nim_winning_move(7540113804746346429LL) == 0);
    assert(fibonacci_nim_winning_move(LLONG_MAX) == 2);
}

// 用短串的整数重合权值直接枚举胜率，并遍历同长度的全部候选反制串。
void check_penney() {
    // 逐个检查后缀和前缀，长度至多为 8，不会发生整数溢出。
    auto corr = [](const std::string &x, const std::string &y) {
        int sum = 0;
        for (int m = 1; m <= int(std::min(x.size(), y.size())); ++m)
            if (!x.compare(x.size() - m, m, y, 0, m)) sum += 1 << m;
        return sum;
    };
    std::vector<std::string> words;
    for (int n = 1; n <= 8; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'H');
            for (int i = 0; i < n; ++i) if (mask >> i & 1) s[i] = 'T';
            words.push_back(s);
        }
    }
    for (const auto &a : words) {
        double best = 0;
        for (const auto &b : words) if (a != b) {
            double p;
            if (a.contains(b)) p = 1;
            else if (b.contains(a)) p = 0;
            else {
                int u = corr(a, a) - corr(a, b), v = corr(b, b) - corr(b, a);
                p = double(u) / (u + v);
            }
            assert(std::abs(penney_win_prob(a, b) - p) < 1e-12);
            if (a.size() == b.size()) best = std::max(best, p);
        }
        if (a.size() >= 3) {
            auto counter = penney_optimal_counter(a);
            assert(counter != a && a.size() == counter.size());
            assert(std::abs(penney_win_prob(a, counter) - best) < 1e-12);
        }
    }
    assert(penney_optimal_counter("HHTH") == "HHHT");
    assert(penney_win_prob(std::string(5000, 'H'), std::string(5000, 'T')) == 0.5);
    assert(penney_win_prob("T" + std::string(59, 'H'), std::string(60, 'H')) == std::ldexp(1., -60));
}

// 运行博弈模板的固定样例、小规模穷举和交叉验证。
int main() {
    check_stone_games();
    check_penney();
    // 1. 检查尼姆数的域运算。
    {
        Nimber64 a(3), b(5);
        assert((a * b).val() == 15);
        assert((a * Nimber64(6)).val() == 13);
        assert((Nimber64(2) * Nimber64(3)).val() == 1);
        assert((Nimber64(256) * Nimber64(256)).val() == 384); // 用幂次边界检查乘积。
        Nimber64 x(0x123456789abcdef0ULL);
        assert((x * x.inv()).val() == 1);
        assert((x.sqrt() * x.sqrt()) == x);
        auto roots = Nimber64::solve_quadratic_monic(x * x + x);
        assert(roots.size() == 2);
        assert(roots[0] == x || roots[1] == x);
        assert((roots[0] * roots[0] + roots[0]) == (x * x + x));
    }

    // 2. 检查二进有理数和数值加星号的表示。
    {
        using D = DyadicRational<long long>;
        assert(D::simplest(D(0), D(1)) == D::from_parts(0, D::denom >> 1));
        assert(D::simplest(D(-1), D(1)) == D(0));
        assert(D::simplest(D(1), D(3)) == D(2));

        // 用 maspypy/library 的推子游戏样例检查非公平博弈求值。
        std::vector<std::string> states = {"LR", ".RL", ".R", "RRL"};
        // 分别生成左右两方将棋子向左推一步后可达的所有局面。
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

    // 3. 检查猫鼠博弈，力扣 913 的经典样例应为平局。
    {
        std::vector<std::vector<int>> g = {{2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}};
        CatAndMouseGame cm(6, g);
        assert(cm.result(1, 2, 0) == 0);

        // 路径 0—1—2 上，鼠先从 1 走到洞口 0 即胜。
        std::vector<std::vector<int>> line = {{1}, {0, 2}, {1}};
        CatAndMouseGame cm2(3, line);
        assert(cm2.result(1, 2, 0) == 1);
        assert(cm2.turns_to_end(1, 2, 0) == 1);
    }

    // 4. 检查二分图路径博弈，路径上每个点的容量都为 1。
    {
        GraphPathGame gp(3);
        gp.add_edge(0, 1);
        gp.add_edge(1, 2);
        auto wins = gp.winning_starts({1, 1, 1});
        // 两种最大匹配分别选中一条边，只有中点 1 一定被匹配。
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
                // 排除零容量点和在当前最优解中未用满容量的点。
                std::erase_if(need,[&](int i){return !cap[i] || used[i]!=cap[i];});
            }
            assert(need == game.winning_starts(cap));
        }
    }

    // 5. 检查绿色砍枝游戏的融合原理，奇环等效于一条边，偶环等效于空图。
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

    // 6. 检查带环的最小化与最大化交替选边博弈。
    {
        WeightedGraphGame wg(3);
        wg.add_edge(0, 1, 5);
        wg.add_edge(0, 2, 10);
        wg.add_edge(1, 0, 1); // 与边 0 → 1 形成环。
        auto dp = wg.solve();
        // 从 0 直接走到 2 花费 10，经 1 绕回 0 会多花 6。
        // 最小化方应直接走到终点。
        assert(dp[0] == 10);
        // 从 1 出发只能先回 0，再由最小化方直达终点，总代价为 11。
        assert(dp[(1 << 1) | 1] == 11);
        // 最大化方能反复选择 0 → 1 → 0，即使存在通向终点的边，最优值仍为 INF。
        assert(WeightedGraphGame::max_val(dp, 0) == WeightedGraphGame::INF);
        assert(WeightedGraphGame::min_val(dp, 1) == WeightedGraphGame::INF);
        WeightedGraphGame heavy(3);
        heavy.add_edge(0, 1, LLONG_MAX);
        heavy.add_edge(1, 2, 9);
        auto costs = heavy.solve();
        assert(costs[0] == WeightedGraphGame::INF && costs[1] == WeightedGraphGame::INF);
    }

    // 7. 检查取石、拆堆、威佐夫、斐波那契取石和零和矩阵博弈。
    {
        auto sg = compute_take_break_sg(
            8,
            // 枚举从一堆取走正数颗石子后的剩余数量。
            [](int n) {
                std::vector<int> r; for (int i = 0; i < n; ++i) r.push_back(i);
                return r;
            },
            // 枚举把一堆拆成两个非空堆的无序方案。
            [](int n) {
                std::vector<std::pair<int, int>> s;
                for (int a = 1; a * 2 <= n; ++a) s.push_back({a, n - a});
                return s;
            });
        // 检查拉斯克尼姆游戏中相邻两项的 SG 值交换。
        assert(sg[3] == 4 && sg[4] == 3);
        assert(anti_icg_first_wins({1, 1}) == true);
        assert(anti_icg_first_wins({1, 2}) == true);
        assert(anti_icg_first_wins({2, 2}) == false);

        assert(is_wythoff_losing(1, 2) && is_wythoff_losing(3, 5));
        assert(!is_wythoff_losing(2, 3));
        assert(fibonacci_nim_winning_move(13) == 0);
        assert(fibonacci_nim_winning_move(12) == 1); // 最小的斐波那契分量为 1，12 = 8 + 3 + 1。

        // 石头剪刀布的博弈值为零。
        double v = solve_zero_sum_matrix_game({{0, -1, 1}, {1, 0, -1}, {-1, 1, 0}});
        assert(std::abs(v) < 1e-7);
    }

    // 8. 检查尼姆数运算、多堆取石、棋子移动、异或卷积和随机博弈。
    {
        Nimber64 g(NimberLog::ROOT_64);
        unsigned long long e = 123456789012345ULL;
        Nimber64 y = g.pow(e);
        assert(NimberLog::discrete_log(g, y) == e);
        assert(NimberLog::discrete_log(Nimber64(3), Nimber64(3).pow(2)) == 2);
        Nimber64 base(42), target = base.pow(777);
        unsigned long long dlog = NimberLog::discrete_log(base, target);
        assert(base.pow(dlog) == target);

        // 每次最多动两堆，三堆均为 5 时各二进制位的计数均为 3 的倍数。
        assert(is_moore_nim_k_losing({5, 5, 5}, 2) == true);
        assert(is_moore_nim_k_losing({5, 5, 4}, 2) == false);

        // 检查威尔特游戏中不同起始位置的 SG 值。
        assert(welter_grundy({0, 1}) == 0);
        assert(welter_grundy({1, 2}) == 2);
        assert(welter_grundy({2, 3}) == 0);
        // 检查不能跳过棋子的银元游戏。
        assert(silver_dollar_grundy({1, 2}) == 0);
        assert(silver_dollar_grundy({0, 2}) == 1);

        // 核对长度为 4 的异或卷积。
        std::vector<long long> A = {1, 1, 0, 0}, B = {1, 0, 1, 0};
        fwt_xor(A, false);
        fwt_xor(B, false);
        for (int i = 0; i < 4; ++i) A[i] = A[i] * B[i] % 998244353LL;
        fwt_xor(A, true);
        assert((A == std::vector<long long>{1, 1, 1, 1}));

        // 检查取数集合 {1,3,4} 的减法游戏是否出现长度为 7 的周期。
        std::vector<int> sub(60, 0);
        for (int i = 1; i < 60; ++i) {
            bool vis[5] = {};
            for (int d : {1, 3, 4}) if (i >= d) vis[sub[i - d]] = true;
            while (vis[sub[i]]) ++sub[i];
        }
        auto [mu, lam] = detect_sg_period(sub);
        assert(lam == 7 && mu == 0);

        assert(solve_linear_system({{1,1},{2,2}}, {3,6}).empty());
        // 解两状态随机博弈的递推方程，起点胜率应分别为 2/3 和 1/3。
        auto sol = solve_linear_system({{1.0, -0.5}, {-0.5, 1.0}}, {0.5, 0.0});
        assert(std::abs(sol[0] - 2.0 / 3.0) < 1e-9 && std::abs(sol[1] - 1.0 / 3.0) < 1e-9);
    }

    // 9. 检查非公平博弈的规范形、温度图、加热与冷却、原子权重。
    {
        PartizanArena A;
        int one = A.integer(1), two = A.integer(2), half = A.dyadic(1, 1);
        assert(A.equiv(A.make_canonical({A.ZERO}, {A.make_canonical({one}, {A.ZERO})}), one));
        assert(A.equiv(A.make_canonical({A.ZERO}, {A.make_canonical({half}, {A.integer(-1)})}), half));
        assert(A.as_number(A.make_canonical({A.dyadic(1, 3)}, {A.dyadic(3, 2)})).second == Rational(1, 2)); // 介于 1/8 和 3/4 之间的最简二进有理数是 1/2。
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

    // 10. 检查八进制游戏的算术周期、有环 SG、反常商和连点成框。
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

        // 枚举取一至两颗后保留一堆或拆成两堆的所有后继。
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

    // 11. 检查有限博弈、单人谜题和竞赛中的组合博弈模型。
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
        CoalitionalGame infeasible(2);
        infeasible.v = {0, 1, 1, 1};
        assert(infeasible.nucleolus().empty());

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

    // 12. 检查序列式博弈、Lemke–Howson、特殊矩阵、递归博弈和连续扑克。
    {
        // 关闭断言后，两个单纯形阶段仍须选出收益 7 的第二个分支。
        SequenceFormGame choice;
        int left = choice.add_terminal(3), right = choice.add_terminal(7);
        auto opt = choice.solve(choice.add_decision(true, 0, {left, right}));
        assert(std::abs(opt.value - 7) < 1e-9 && opt.behavioral_p1[0][1] > 1 - 1e-9);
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

    // 13. 检查混色砍枝、过热、染色、有环博弈、数字游戏和追逐游戏。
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

    // 14. 检查博弈动态规划、占位游戏、区间尼姆、跳过回合与剪枝搜索。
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
            // 判断石堆是否已取空。
            bool is_terminal(const State &s) const { return s.rem == 0; }
            // 从当前行动方视角给终局记负分，非终局暂记零分。
            int evaluate(const State &s) const { return s.rem == 0 ? -1 : 0; }
            // 枚举不超过剩余数量的合法取法，每步可取一至三颗。
            std::vector<Move> legal_moves(const State &s) const {
                std::vector<Move> m; for (int k = 1; k <= 3 && k <= s.rem; ++k) m.push_back(k);
                return m;
            }
            // 求取走 m 颗后的新局面。
            State apply(const State &s, const Move &m) const { return {s.rem - m}; }
            // 将剩余数量映射到置换表的键。
            uint64_t hash(const State &s) const { return static_cast<uint64_t>(s.rem) * 0x9e3779b97f4a7c15ULL; }
        } bash;
        AlphaBetaSearcher<TinySub> ab(bash, 10);
        auto ab5 = ab.search({5}, 10);
        assert(ab5.score == 1 && ab5.best_move == 1);
    }

    // 15. 检查超现实数、切蛋糕、决斗、议价、演化稳定性、投票与模式竞争。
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

        // 令双方命中率都等于出手时刻，检查有声决斗的对称性。
        auto nd = ferguson_noisy_duel([](double t) { return t; }, [](double t) { return t * t; });
        assert(std::abs(nd.optimal_time - (-1.0 + std::sqrt(5.0)) * 0.5) < 1e-9);
        // 用相同命中率曲线检查离散化的无声决斗。
        auto sd = ferguson_silent_duel_discretized(15, [](double t) { return t; }, [](double t) { return t; });
        assert(std::abs(sd.value) < 1e-3);
        assert(std::abs(colonel_blotto_solve(4, 4, {1.0, 2.0, 3.0}).value) < 1e-6);

        auto ce = solve_correlated_equilibrium({{6, 2}, {7, 0}}, {{6, 7}, {2, 0}}, 1.0, 1.0);
        assert(ce.payoff_p1 + ce.payoff_p2 > 10.49);
        // 两端点都不可接受，只有边中间的一小段可行。
        auto [u, v] = nash_bargaining_solution({{0, 1}, {1, 0}}, {0.8, 0.01});
        assert(std::abs(u - 0.895) < 1e-12 && std::abs(v - 0.105) < 1e-12);
        auto [x, y] = nash_bargaining_solution({{0, 2}, {0, 10}, {1, 0}}, {0, 0}, 0.25);
        assert(std::abs(x - 0.25) < 1e-12 && std::abs(y - 7.5) < 1e-12);
        auto [p, q] = nash_bargaining_solution({{0, 1}, {1, 0}}, {0.8, 0.01}, 1);
        assert(std::abs(p - 0.99) < 1e-12 && std::abs(q - 0.01) < 1e-12);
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

    // 16. 检查尼姆数线性代数、补图、树上博弈、说谎者游戏和多警察追捕。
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

    // 17. 检查竞赛矩阵博弈题的专用求解器。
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

    // 18. 检查复合游戏的胜负距离、棋盘翻转和多人合作博弈。
    {
        CompoundGameEngine ce(7);
        ce.add_edge(0, 1);
        ce.add_edge(1, 2); // 从 0 出发恰好走两步，正常和反常规则的距离都为 2。
        ce.add_edge(3, 4);
        ce.add_edge(3, 5);
        ce.add_edge(5, 6); // 从 3 出发可走一步或两步，两种规则的距离分别为 1、2。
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
        assert(mock_turtles_first_wins({0, 1}) && !mock_turtles_first_wins({0, 1, 2, 3})); // 检查两组棋子对应值的异或和是否为零。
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

    // 19. 检查 11 道竞赛博弈题的实现，部分小规模用例用穷举对拍。
    {
        // 在三点和四点有向无环图上穷举核对 AGC016F。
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

        // 检查 ARC105D 的胜负判定。
        assert(arc105d_second_wins({1, 2, 3}));
        assert(!arc105d_second_wins({1, 2}));
        assert(arc105d_second_wins({5, 2, 5, 2}));

        // 检查 CF1110G 的树上策略。
        assert(cf1110g_white_wins(3, {{0, 1}, {1, 2}}, "WNW"));
        assert(!cf1110g_white_wins(4, {{0, 1}, {1, 2}, {2, 3}}, "WNNW"));
        assert(cf1110g_white_wins(5, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, "NNNNN"));
        assert(!cf1110g_white_wins(4, {{0, 1}, {1, 2}, {1, 3}}, "NNNN"));

        // 用朴素动态规划核对 CF1194D。
        for (int k : {3, 4, 6}) {
            std::vector<int> win(41, 0);
            for (int n = 1; n <= 40; ++n) {
                for (int step : {1, 2, k}) if (n >= step && !win[n - step]) win[n] = 1;
                assert(cf1194d_first_wins(n, k) == (win[n] == 1));
            }
        }

        // 检查 CF1363C 与洛谷 P1288 的边界局面。
        assert(!cf1363c_first_wins(3, 2) && cf1363c_first_wins(3, 1) && cf1363c_first_wins(4, 3));
        assert(p1288_first_wins({2, 0, 3}) && !p1288_first_wins({2, 2, 0, 2, 2}) && p1288_first_wins({2, 2, 0, 1}));

        // 用朴素 SG 递推核对 ARC091F。
        for (int k : {2, 3, 5}) {
            std::vector<long long> sg(61, 0);
            for (int a = 1; a <= 60; ++a) {
                std::vector<int> seen(65, 0);
                for (int take = 1; take <= a / k; ++take) seen[sg[a - take]] = 1;
                while (seen[sg[a]]) ++sg[a];
                assert(arc091f_sg(a, k) == sg[a]);
            }
        }

        // 用朴素 SG 递推核对 ABC255G。
        assert(!abc255g_first_wins({2}, {{2, 0}}));
        assert(!abc255g_first_wins({3}, {{3, 0}, {3, 2}}));
        assert(!abc255g_first_wins({3}, {{3, 0}}));     // 禁止从 3 取空后，只能到 1 或 2，SG 值为 0。
        assert(abc255g_first_wins({3, 2}, {{3, 0}}));   // 两堆的 SG 值异或为 2，先手胜。
        assert(abc255g_first_wins({3, 2}, {{2, 0}, {3, 0}})); // 两堆的 SG 值分别为 2、0，先手胜。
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

        // 检查 CF768E 的多堆取石。
        std::vector<int> exp768 = {0, 1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 5};
        for (int s = 0; s < static_cast<int>(exp768.size()); ++s) assert(cf768e_sg(s) == exp768[s]);

        // 检查 CF812E 的树上游戏。
        assert(cf812e_swaps(3, {1, 2, 3}, {{1, 2}, {}, {}}) == 0);
        assert(cf812e_swaps(3, {2, 2, 2}, {{1, 2}, {}, {}}) == 3);
        assert(cf812e_swaps(3, {3, 2, 3}, {{1, 2}, {}, {}}) == 1);

        // 检查洛谷 P2599 的博弈计数。
        assert(!p2599_first_wins({3, 3}) && p2599_first_wins({3, 5}));
        assert(!p2599_first_wins({1, 2, 1}) && !p2599_first_wins({3, 2, 3}) && p2599_first_wins({1, 2, 3}));
    }

    // 20. 检查通用接口、进阶搜索、CFR+ 与矩形切分游戏。
    {
        // 检查共用线性规划器的可行解与最优值。
        LinearProgram lp(2);
        lp.add_constraint({1.0, 1.0}, LinearProgram::Sense::LE, 4.0);
        lp.add_constraint({2.0, 1.0}, LinearProgram::Sense::LE, 6.0);
        auto lpr = lp.solve({3.0, 2.0}, /*maximize=*/true);
        assert(lpr.feasible && lpr.bounded && std::abs(lpr.objective - 10.0) < 1e-7);
        assert(std::abs(lpr.x[0] - 2.0) < 1e-7 && std::abs(lpr.x[1] - 2.0) < 1e-7);

        // 检查二进有理数的类型参数、局面转换和较大整数的构造。
        using D32 = DyadicRational<int, uint32_t>;
        D32 d32 = D32::simplest(D32(0), D32::from_parts(0, D32::denom >> 1));
        assert(d32.to_string() == "1/4" && d32.left_child().to_string() == "1/8");
        PartizanArena arena2;
        int big_int = arena2.integer(200);
        assert((arena2.as_integer(big_int) == std::pair<bool, long long>{true, 200LL}));
        auto d64 = DyadicRational<long long>::simplest(0, 1);
        assert(arena2.equiv(arena2.from_dyadic(d64), arena2.dyadic(1, 1)));

        // 用超过 53 位有效精度的样例检查 K 阶威佐夫判定。
        assert(is_k_wythoff_losing(130277563773199464LL, 430277563773199464LL, 3));
        assert(!is_k_wythoff_losing(130277563773199456LL, 430277563773199456LL, 3));
        assert(!is_k_wythoff_losing(130277563773199465LL, 430277563773199465LL, 3));

        // 检查绿色砍枝游戏的空图和多个地面点。
        assert(GreenHackenbush(0).grundy() == 0);
        GreenHackenbush multi_gh(3);
        multi_gh.add_edge(0, 1);
        multi_gh.add_edge(1, 2);
        multi_gh.add_edge(2, 0);
        assert(multi_gh.grundy({0, 2}) == 1);

        // 检查带权图博弈中双方先走时的取值接口。
        WeightedGraphGame wg2(2);
        wg2.add_edge(0, 1, 7);
        auto wg_dp = wg2.solve();
        assert(WeightedGraphGame::min_val(wg_dp, 0) == 7 && WeightedGraphGame::max_val(wg_dp, 1) == 0);

        // 检查有环博弈的平局判定和反常商的闭包。
        auto dr = LoopyPartizanSolver::solve_draw_loopy(
            3, {{1}, {}, {0}}, {{0}, {}, {1}});
        assert(dr.left_to_move[1] == LoopyPartizanSolver::Outcome::WIN_R);
        assert(dr.right_to_move[1] == LoopyPartizanSolver::Outcome::WIN_L);
        assert(dr.left_to_move[0] == LoopyPartizanSolver::Outcome::WIN_L); // 左方走到 1 后右方无路可走。

        // 枚举每次取一至两颗时的后继，供反常商和直接递推对拍。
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

        // 检查使用 64 位评分的 Alpha–Beta 搜索。
        struct MiniNim {
            using State = int;
            using Move = int;
            // 判断当前石堆是否已空。
            bool is_terminal(int s) const { return s == 0; }
            // 给当前行动方的必败终局赋足够小的 64 位分值。
            long long evaluate(int s) const { return s == 0 ? -1000000000000LL : 0LL; }
            // 列出一至三颗中不超过剩余数量的取法。
            std::vector<int> legal_moves(int s) const {
                std::vector<int> m;
                for (int k = 1; k <= std::min(3, s); ++k) m.push_back(k);
                return m;
            }
            // 计算取走 k 颗后剩余的数量。
            int apply(int s, int k) const { return s - k; }
            // 用剩余数量作为置换表的键。
            uint64_t hash(int s) const { return static_cast<uint64_t>(s); }
        } mini_nim;
        AlphaBetaSearcher<MiniNim, long long> ab64(mini_nim, 10);
        auto ab_res = ab64.search(5, 8);
        assert(ab_res.score == 1000000000000LL && ab_res.best_move == 1);

        // 在 3×4 的巧克力棋盘上检查深度优先证明数搜索。
        struct ChompGame {
            using State = uint32_t; // 用位掩码表示 3 行 4 列的剩余安全格，毒格 (0,0) 除外。
            using Move = int;       // 用 r*4+c 表示吃下的格子，连同它右下方的矩形一起清除。
            int R = 3, C = 4;
            // 判断棋盘上是否已无安全格。
            bool is_terminal(State s) const { return s == 0; }
            // 终局的当前行动方只能吃到毒格，判负。
            bool current_player_won(State s) const { (void)s; return false; }
            // 列出所有仍可选择的安全格。
            std::vector<int> legal_moves(State s) const {
                std::vector<int> m;
                for (int i = 0; i < R * C; ++i) if ((s >> i) & 1U) m.push_back(i);
                return m;
            }
            // 清除所选格及其右下方的矩形，返回新棋盘。
            State apply(State s, int mv) const {
                int r0 = mv / C, c0 = mv % C;
                for (int r = r0; r < R; ++r)
                    for (int c = c0; c < C; ++c) s &= ~(1U << (r * C + c));
                return s;
            }
            // 直接以棋盘位掩码作为局面标识。
            uint64_t hash(State s) const { return static_cast<uint64_t>(s); }
        } chomp;
        uint32_t chomp_root = ((1U << 12) - 1U) ^ 1U; // 初始状态保留毒格 (0,0) 以外的所有格子。
        ProofNumberSearch<ChompGame> dfpn(chomp);
        auto pns_res = dfpn.solve(chomp_root);
        assert(pns_res.solved && pns_res.first_player_wins && pns_res.has_winning_move);
        auto after_mv = dfpn.solve(chomp.apply(chomp_root, pns_res.winning_move));
        assert(after_mv.solved && !after_mv.first_player_wins);

        // 将牌力离散为六档，比较 CFR+ 与序列式线性规划的结果。
        ContinuousPokerDiscretized cpd(6, 2.0, ContinuousPokerDiscretized::Model::LA_RELANCE);
        int sf_root = -1;
        SequenceFormGame sfg = cpd.build_tree(sf_root);
        auto exact_sf = sfg.solve(sf_root);
        auto cfr_sf = CFRPlusSolver::solve(sfg, sf_root, 3000);
        assert(std::abs(cfr_sf.value - exact_sf.value) < 1e-3);

        // 检查蒙特卡洛树搜索能否从五颗中取一颗，给对手留下必败局面。
        MCTSSearcher<MiniNim> mcts(mini_nim, 1.4, 1e12, 123ULL);
        auto [mcts_mv, mcts_ok] = mcts.search(5, 1500);
        assert(mcts_ok && mcts_mv == 1);

        // 检查矩形切分的 SG 递推和 CF138D 的胜负判定。
        assert(cf138d_first_wins({"L"}));
        assert(!cf138d_first_wins({"LL"}));
        assert(!cf138d_first_wins({"XX"}));
        assert(cf138d_first_wins({"LL", "LL"}));
        assert(!cf138d_first_wins({"LR", "RL"}));
        assert(cf138d_first_wins({"X.", ".."}));
    }

    // 21. 检查 C++23 视图、折叠和成员查询与博弈接口的组合。
    {
        auto odd_nim_heaps = std::views::iota(1, 6)
                           // 只保留大小为奇数的石堆。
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
