#pragma once
#include "sequence_lemke_recursive.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <ranges>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

// 博弈树搜索与反事实遗憾最小化。按信息集维护动作权重。
namespace cp {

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

    // 为交替行动的胜负博弈设置证明数搜索的节点预算。只保存 g 的引用，搜索期间 g 必须有效。
    explicit ProofNumberSearch(const Game &g, uint64_t max_nodes_ = 2000000ULL)
        : game(g), max_nodes(max_nodes_) {}

    // 合并多条分支所需的证明数，超过上限或加法溢出时返回 INF_PN。
    static uint64_t clamped_add(uint64_t a, uint64_t b) noexcept {
        uint64_t s = a + b;
        return (s >= INF_PN || s < a) ? INF_PN : s;
    }

    // 查询当前行动方的证明数和反证数。终局直接判定，未搜索的非终局从 {1,1} 开始。
    TTEntry lookup(const State &s) {
        if (game.is_terminal(s)) {
            return game.current_player_won(s) ? TTEntry{0ULL, INF_PN} : TTEntry{INF_PN, 0ULL};
        }
        uint64_t h = game.hash(s);
        if (auto it = tt.find(h); it != tt.end()) return it->second;
        return TTEntry{1ULL, 1ULL};
    }

    // 缓存局面的证明数和反证数，要求 game.hash 能区分行动方和影响后续胜负的局面信息。
    void store(const State &s, TTEntry e) { tt[game.hash(s)] = e; }

    // 优先深入反证数最小的子局面，达到证明数、反证数阈值或耗尽预算时回传当前估计。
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
            // 轮到对手后，证明己方能胜只需反驳一个子局面，证明己方必败则要证明所有子局面。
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

    // 判断根局面行动方能否必胜。solved 为假表示尚未判明，has_winning_move 为真时才可读取 winning_move。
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

struct CFRPlusSolver {
    // 用 CFR+ 近似求双人零和博弈的行为策略。root 为 0 基根编号，iters 至少为 1。
    // 返回双方各信息集上的加权平均策略及玩家一的期望收益，不填充序列实现权重。
    static SequenceFormSolution solve(const SequenceFormGame &game, int root = 0, int iters = 2000) {
        assert(iters >= 1);
        int H1 = static_cast<int>(game.p1_choices.size());
        int H2 = static_cast<int>(game.p2_choices.size());

        std::vector<std::vector<double>> reg1(H1), sum1(H1), sig1(H1), delta1(H1);
        std::vector<std::vector<double>> reg2(H2), sum2(H2), sig2(H2), delta2(H2);
        // 为每个信息集分配动作权重并从均匀策略开始。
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

        // 把累计遗憾截在非负范围，按正遗憾比例选动作，全部为零时均匀选择。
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
                    std::ranges::fill(sig[h], 1.0 / k);
                }
            }
        };

        // 遍历博弈树求玩家一期望收益，仅更新目标玩家的反事实遗憾和平均策略权重。
        auto cfr_pass = [&](auto &&self,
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
                // 遗憾按对手与机会的到达概率加权，平均策略则按自身到达概率和轮次加权。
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

        // 将各信息集的累计动作权重转为概率，未得到权重的信息集沿用均匀分布。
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

        // 固定双方平均策略后按概率递归求玩家一的期望收益。
        auto eval_ev = [&](auto &&self, int u) -> double {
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

template <class Game>
struct MCTSSearcher {
    using State = typename Game::State;
    using Move = typename Game::Move;

    struct Node {
        State state;
        int parent = -1;
        Move move_from_parent{};
        int visits = 0;
        double value_sum = 0.0;
        bool expanded = false;
        std::vector<Move> untried;
        std::vector<int> children;
    };

    const Game &game;
    double exploration_c = 1.41421356237;
    double score_scale = 1.0;
    int max_rollout_depth = 64;
    std::mt19937_64 rng;

    // 配置蒙特卡洛树搜索，c 控制探索强度，score_scale_ 为正的估值缩放因子。搜索期间须保持 g 有效。
    explicit MCTSSearcher(const Game &g,
                          double c = 1.41421356237,
                          double score_scale_ = 1.0,
                          uint64_t seed = 42ULL)
        : game(g), exploration_c(c), score_scale(score_scale_), rng(seed) {}

    // 从 s 随机模拟至终局或深度上限，按步数奇偶将当前行动方的估值换回出发方视角。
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
        return (ply & 1) ? -val : val;
    }

    // 对交替行动的零和博弈执行至少一轮搜索，推荐访问次数最多的根动作。根无合法动作时返回 {默认动作,false}。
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

            // 每个子节点累积的是走到此处的玩家所得收益，沿父链回传时逐层取反。
            double v_mover = rollout_from_mover(tree[cur].state);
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

struct RectSplitSG {
    int H = 0, W = 0;
    std::vector<int> dp;

    // 为 H×W 棋盘分配所有子矩形的 SG 记忆表。只适用于状态总数能用 int 表示且内存足够的小棋盘。
    RectSplitSG(int H_, int W_) : H(H_), W(W_), dp((H_ + 1) * (H_ + 1) * (W_ + 1) * (W_ + 1), -1) {}

    // 把 0 基子矩形 [r1,r2)×[c1,c2) 的四个端点映射到一维缓存下标。
    int idx(int r1, int r2, int c1, int c2) const noexcept {
        return (((r1 * (H + 1) + r2) * (W + 1) + c1) * (W + 1)) + c2;
    }

    // 求子矩形 [r1,r2)×[c1,c2) 的 SG 值，空矩形为 0。每次合法切割由 cut_fn 回调一次，给出独立子矩形列表。
    // 子局面必须严格缩小，同一实例的切割规则须固定。
    template <class CutFn>
    int eval(int r1, int r2, int c1, int c2, CutFn &&cut_fn) {
        if (r1 >= r2 || c1 >= c2) return 0;
        int id = idx(r1, r2, c1, c2);
        if (dp[id] != -1) return dp[id];
        std::vector<int> children;
        // 一次切割的后继值为各部分 SG 值的异或，再对所有可达值取 mex。
        cut_fn(r1, r2, c1, c2, [&](const std::vector<std::array<int, 4>> &parts) {
            int xr = 0;
            for (const auto &q : parts) xr ^= eval(q[0], q[1], q[2], q[3], cut_fn);
            children.push_back(xr);
        });
        std::ranges::sort(children);
        children.erase(std::ranges::unique(children).begin(), children.end());
        int mex = 0;
        for (int g : children) if (g == mex) ++mex; else break;
        return dp[id] = mex;
    }
};

// CF138D 判断斜线切割游戏的先手能否获胜。按格子颜色分成两个子游戏，旋转坐标后分别求矩形 SG 值。
inline bool cf138d_first_wins(const std::vector<std::string> &grid) {
    int n = static_cast<int>(grid.size());
    if (n == 0) return false;
    int m = static_cast<int>(grid[0].size());
    int total_xor = 0;
    for (int par = 0; par < 2; ++par) {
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
        // 枚举当前矩形内的有效格，L 切去一行、R 切去一列、X 同时切去行和列。
        int g = solver.eval(0, max_u, 0, max_v, [&](int u1, int u2, int v1, int v2, auto emit) {
            for (auto [u, v, ch] : pts) if (u1 <= u && u < u2 && v1 <= v && v < v2) {
                if (ch == 'L') {
                    emit({{u1, u, v1, v2}, {u + 1, u2, v1, v2}});
                } else if (ch == 'R') {
                    emit({{u1, u2, v1, v}, {u1, u2, v + 1, v2}});
                } else {
                    emit({{u1, u, v1, v}, {u1, u, v + 1, v2}, {u + 1, u2, v1, v}, {u + 1, u2, v + 1, v2}});
                }
            }
        });
        total_xor ^= g;
    }
    return total_xor != 0;
}

}
