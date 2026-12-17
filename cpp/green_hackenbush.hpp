#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cpgame {

// Green Hackenbush on Rooted Trees (Colon Principle) and General Rooted Graphs (Fusion Principle).
// Ground is vertex 0 (or any set of grounded vertices merged into vertex 0).
struct GreenHackenbush {
    int n;
    struct RawEdge { int u, v; };
    std::vector<RawEdge> edges;

    explicit GreenHackenbush(int n_ = 0) : n(n_) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v});
    }

    // Computes SG value using Tarjan Edge-Biconnected Components (Fusion Principle):
    // 1. Contract every 2-edge-connected component (cycle block) into one vertex.
    // 2. Each contracted edge inside a component becomes a self-loop of SG value 1;
    //    thus odd edge-count in component contributes XOR 1, even contributes 0.
    // 3. The contracted graph is a forest rooted at comp[0] (ground).
    //    Apply Colon Principle: sg(u) = (self_loops[u] & 1) ^ XOR_{child v} (sg(v) + 1).
    int grundy(int ground = 0) const {
        int m = static_cast<int>(edges.size());
        std::vector<std::vector<std::pair<int, int>>> g(n);
        for (int i = 0; i < m; ++i) {
            g[edges[i].u].push_back({edges[i].v, i});
            g[edges[i].v].push_back({edges[i].u, i});
        }

        std::vector<int> tin(n, -1), low(n, -1), comp(n, -1), stk;
        int timer = 0, comp_cnt = 0;

        auto dfs = [&](auto &self, int u, int peid) -> void {
            tin[u] = low[u] = timer++;
            stk.push_back(u);
            for (auto [v, eid] : g[u]) {
                if (eid == peid) continue;
                if (tin[v] != -1) {
                    low[u] = std::min(low[u], tin[v]);
                } else {
                    self(self, v, eid);
                    low[u] = std::min(low[u], low[v]);
                }
            }
            if (low[u] == tin[u]) {
                while (true) {
                    int w = stk.back();
                    stk.pop_back();
                    comp[w] = comp_cnt;
                    if (w == u) break;
                }
                ++comp_cnt;
            }
        };

        dfs(dfs, ground, -1);

        std::vector<int> loop_parity(comp_cnt, 0);
        std::vector<std::vector<int>> tree(comp_cnt);
        for (const auto &e : edges) {
            int cu = comp[e.u], cv = comp[e.v];
            if (cu == -1 || cv == -1) continue; // disconnected from ground
            if (cu == cv) {
                loop_parity[cu] ^= 1;
            } else {
                tree[cu].push_back(cv);
                tree[cv].push_back(cu);
            }
        }

        auto calc = [&](auto &self, int u, int p) -> int {
            int res = loop_parity[u];
            for (int v : tree[u]) {
                if (v == p) continue;
                res ^= (self(self, v, u) + 1);
            }
            return res;
        };

        return calc(calc, comp[ground], -1);
    }
};

} // namespace cpgame
