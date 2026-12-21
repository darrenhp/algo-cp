#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 绿色删边博弈。断开根的部分随边一起移除。
namespace cp {

struct GreenHackenbush {
    int n;
    struct RawEdge { int u, v; };
    std::vector<RawEdge> edges;

    explicit GreenHackenbush(int n_ = 0) : n(n_) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v});
    }

    // 连通块内收缩的每条边都变为 SG 值为 1 的自环。
    int grundy(const std::vector<int> &grounds) const {
        if (n == 0 || grounds.empty()) return 0;
        auto remap = std::views::iota(0, n) | std::ranges::to<std::vector>();
        int root = grounds[0];
        assert(0 <= root && root < n);
        for (int g : grounds) {
            assert(0 <= g && g < n);
            remap[g] = root;
        }

        int m = static_cast<int>(edges.size());
        std::vector<std::vector<std::pair<int, int>>> g(n);
        for (int i = 0; i < m; ++i) {
            int u = remap[edges[i].u], v = remap[edges[i].v];
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }

        std::vector<int> tin(n, -1), low(n, -1), comp(n, -1), stk;
        int timer = 0, comp_cnt = 0;

        auto dfs = [&](this auto &&self, int u, int peid) -> void {
            tin[u] = low[u] = timer++;
            stk.push_back(u);
            for (auto [v, eid] : g[u]) if (eid != peid) {
                if (tin[v] != -1) {
                    low[u] = std::min(low[u], tin[v]);
                } else {
                    self(v, eid);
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

        dfs(root, -1);

        std::vector<int> loop_parity(comp_cnt, 0);
        std::vector<std::vector<int>> tree(comp_cnt);
        for (const auto &e : edges) {
            int cu = comp[remap[e.u]], cv = comp[remap[e.v]];
            if (cu == -1 || cv == -1) continue;
            if (cu == cv) {
                loop_parity[cu] ^= 1;
            } else {
                tree[cu].push_back(cv);
                tree[cv].push_back(cu);
            }
        }

        auto calc = [&](this auto &&self, int u, int p) -> int {
            return std::ranges::fold_left(
                tree[u] | std::views::filter([p](int v) { return v != p; })
                        | std::views::transform([&](int v) { return self(v, u) + 1; }),
                loop_parity[u],
                std::bit_xor<>{});
        };

        return calc(comp[root], -1);
    }

    int grundy(int ground = 0) const {
        if (n == 0) return 0;
        return grundy(std::vector<int>{ground});
    }
};

}
