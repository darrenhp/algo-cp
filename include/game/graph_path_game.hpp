#pragma once
#include "../graph/flow/maxflow.hpp"
#include <cassert>
#include <vector>

namespace cp {
// 二分图路径博弈。题型参考并致谢 maspypy/library/game/graph_path_game.hpp
struct GraphPathGame {
    int n;
    std::vector<std::vector<int>> adj;
    // 建立有 size 个点的无向二分图，点编号从 0 开始。
    explicit GraphPathGame(int size) : n(size), adj(n) {}
    // 允许双方沿边 a—b 双向移动，所有边必须保持图可二染色。
    void add_edge(int a, int b) {
        adj.at(a).push_back(b);
        adj.at(b).push_back(a);
    }

    // 求先手必胜的起点编号，按升序返回。cap[i] 为点 i 的访问上限，起点也消耗一次访问。
    // 在所有最大容量匹配中都满载且容量为正的点恰为必胜起点。
    std::vector<int> winning_starts(const std::vector<int> &cap) const {
        assert(int(cap.size()) == n);
        int s = n, t = n+1;
        Dinic<> net(n+2);
        std::vector<int> side(n, -1), stack;
        for (int root = 0; root < n; ++root) {
            if (side[root] >= 0) continue;
            side[root] = 0;
            stack.push_back(root);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                assert(cap[u] >= 0);
                if (side[u]) net.arc(u,t,cap[u]);
                else net.arc(s,u,cap[u]);
                for (int v : adj[u]) {
                    if (side[v] < 0) {
                        side[v] = side[u]^1;
                        stack.push_back(v);
                    }
                    assert(side[u] != side[v]);
                    if (!side[u]) net.arc(u,v,cap[u]);
                }
            }
        }
        net.flow(s,t);
        // 从源正向、从汇反向遍历残量网络，标记可被换出匹配的点。
        auto left = net.min_cut(s);
        std::vector<bool> right(n+2);
        auto &g = net.residual();
        stack.push_back(t);
        right[t] = true;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            for (auto &e : g[u]) {
                if (right[e.to] || !g[e.to][e.rev].cap) continue;
                right[e.to] = true;
                stack.push_back(e.to);
            }
        }
        std::vector<int> ans;
        for (int i = 0; i < n; ++i)
            if (cap[i] && !(side[i] ? right[i] : left[i])) ans.push_back(i);
        return ans;
    }
};
}
