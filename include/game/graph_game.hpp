#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <ranges>
#include <vector>

namespace cp {

// 有向图博弈。题型参考并致谢 maspypy/library/game/graph_game.hpp
struct GraphGame {
    enum class Outcome : int { Draw = 0, Win = 1, Lose = -1 };

    int n;
    std::vector<std::vector<int>> adj, radj;
    std::vector<Outcome> outcome;
    std::vector<int> end_turn;
    std::vector<int> best_strategy;

    // 创建编号为 [0,n) 的局面图，每个点表示轮到当前玩家行动的局面。
    explicit GraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}

    // 加入一步合法走法 u → v，到达 v 后换对方行动。
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].push_back(v);
        radj[v].push_back(u);
    }

    // 从当前行动方的视角判定每个局面的胜负与和局，同时记录终局步数和最优后继。
    // forced 的胜负项指定终局，Draw 表示待判定。无路可走则负，和局或终局的 best_strategy 为 −1。
    void solve(const std::vector<Outcome> &forced = {}) {
        assert(forced.empty() || int(forced.size()) == n);
        using enum Outcome;
        outcome.assign(n, Draw);
        end_turn.assign(n, std::numeric_limits<int>::max()/2);
        best_strategy.assign(n, -1);
        std::vector<int> pending(n), layer;
        // 确定局面 u 的结果，加入队列以便继续推断所有能走到 u 的局面。
        auto settle = [&](int u, Outcome value, int depth, int move) {
            outcome[u] = value;
            end_turn[u] = depth;
            best_strategy[u] = move;
            layer.push_back(u);
        };
        for (int u = 0; u < n; ++u) {
            pending[u] = adj[u].size();
            if (!forced.empty() && forced[u] != Draw) settle(u, forced[u], 0, -1);
            else if (!pending[u]) settle(u, Lose, 0, -1);
        }
        for (int i = 0; i < int(layer.size()); ++i) {
            int u = layer[i];
            for (int v : radj[u]) {
                if (outcome[v] != Draw) continue;
                // 最早遇到的败态给出最短获胜路线，最后排除的胜态能拖延最久。
                if (outcome[u] == Lose) settle(v, Win, end_turn[u]+1, u);
                else if (!--pending[v]) settle(v, Lose, end_turn[u]+1, u);
            }
        }
    }
};

// 判断洛谷 P1288 中先手能否取胜，任一方向开头连续正权边的数量为奇数即可。
inline bool p1288_first_wins(const std::vector<int> &w) {
    int n = static_cast<int>(w.size()), cw = 0, ccw = 0;
    while (cw < n && w[cw] > 0) ++cw;
    while (ccw < n && w[n - 1 - ccw] > 0) ++ccw;
    return (cw & 1) || (ccw & 1);
}

}
