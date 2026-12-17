#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace cpgame {

// Multi-visit Bipartite Graph Path Game (maspypy/library game/graph_path_game.hpp in ACL style).
// Vertex v can be visited at most cap[v] times (for classic bipartite game, cap[v] = 1).
// Returns the list of winning starting vertices (vertices NOT avoided by any maximum matching / flow).
struct GraphPathGame {
    int n;
    std::vector<std::vector<int>> adj;

    explicit GraphPathGame(int n_ = 0) : n(n_), adj(n_) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    std::vector<int> winning_starts(const std::vector<int> &cap) const {
        // 2-color the bipartite graph
        std::vector<int> color(n, -1);
        for (int s = 0; s < n; ++s) {
            if (color[s] != -1) continue;
            std::queue<int> q;
            color[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else {
                        assert(color[v] != color[u]); // Must be bipartite
                    }
                }
            }
        }

        // Dinic MaxFlow
        struct Edge { int to, rev, cap; };
        const int src = n, snk = n + 1;
        std::vector<std::vector<Edge>> flow_g(n + 2);
        auto add_flow_edge = [&](int u, int v, int c) {
            flow_g[u].push_back({v, static_cast<int>(flow_g[v].size()), c});
            flow_g[v].push_back({u, static_cast<int>(flow_g[u].size()) - 1, 0});
        };

        constexpr int INF = std::numeric_limits<int>::max() / 4;
        for (int v = 0; v < n; ++v) {
            if (color[v] == 0) add_flow_edge(src, v, cap[v]);
            else add_flow_edge(v, snk, cap[v]);
            if (color[v] == 0) {
                for (int to : adj[v]) add_flow_edge(v, to, INF);
            }
        }

        std::vector<int> level(n + 2), ptr(n + 2);
        auto dinic_bfs = [&]() {
            std::fill(level.begin(), level.end(), -1);
            std::queue<int> q;
            level[src] = 0;
            q.push(src);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto &e : flow_g[u]) {
                    if (e.cap > 0 && level[e.to] == -1) {
                        level[e.to] = level[u] + 1;
                        q.push(e.to);
                    }
                }
            }
            return level[snk] != -1;
        };
        auto dinic_dfs = [&](auto &self, int u, int pushed) -> int {
            if (pushed == 0 || u == snk) return pushed;
            for (int &cid = ptr[u]; cid < static_cast<int>(flow_g[u].size()); ++cid) {
                auto &e = flow_g[u][cid];
                if (level[e.to] != level[u] + 1 || e.cap == 0) continue;
                int tr = self(self, e.to, std::min(pushed, e.cap));
                if (tr == 0) continue;
                e.cap -= tr;
                flow_g[e.to][e.rev].cap += tr;
                return tr;
            }
            return 0;
        };
        while (dinic_bfs()) {
            std::fill(ptr.begin(), ptr.end(), 0);
            while (dinic_dfs(dinic_dfs, src, INF) > 0) {}
        }

        // Residual reachability:
        // Left vertices reachable from src via residual edges (cap > 0) can be avoided -> LOSING.
        // Right vertices that can reach snk via residual edges (cap > 0) can be avoided -> LOSING.
        std::vector<bool> vis_l(n + 2, false);
        {
            std::queue<int> q;
            vis_l[src] = true;
            q.push(src);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto &e : flow_g[u]) {
                    if (e.cap > 0 && !vis_l[e.to]) {
                        vis_l[e.to] = true;
                        q.push(e.to);
                    }
                }
            }
        }
        std::vector<bool> vis_r(n + 2, false);
        {
            std::queue<int> q;
            vis_r[snk] = true;
            q.push(snk);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto &e : flow_g[u]) {
                    // Reverse edge in residual graph: edge (e.to -> u) has residual cap > 0
                    if (flow_g[e.to][e.rev].cap > 0 && !vis_r[e.to]) {
                        vis_r[e.to] = true;
                        q.push(e.to);
                    }
                }
            }
        }

        std::vector<int> ans;
        for (int v = 0; v < n; ++v) {
            if (cap[v] == 0) continue;
            bool losing = (color[v] == 0 ? vis_l[v] : vis_r[v]);
            if (!losing) ans.push_back(v);
        }
        return ans;
    }
};

} // namespace cpgame
