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

    // 建立有 n 个顶点的绿色删边游戏，顶点编号从 0 开始。
    explicit GreenHackenbush(int n_ = 0) : n(n_) {}

    // 添加双方都能删除的无向边，允许自环和重边。
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v});
    }

    // 求多地面点局面的 SG 值。将 grounds 中各点视为同一根，忽略与地面不连通的边。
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

        // 从地面出发划分边双连通分量。按边号跳过父边，以保留通向父点的重边。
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

        // 在缩点后的桥树上求子树 SG 值，同一分量的内部边变成自环，只需保留数量的奇偶性。
        auto calc = [&](this auto &&self, int u, int p) -> int {
            return std::ranges::fold_left(
                // 只取子节点，避免沿桥回到父节点。
                tree[u] | std::views::filter([p](int v) { return v != p; })
                        // 每棵子树连到当前点的桥使其 SG 值加一。
                        | std::views::transform([&](int v) { return self(v, u) + 1; }),
                loop_parity[u],
                std::bit_xor<>{});
        };

        return calc(comp[root], -1);
    }

    // 求单个地面点下的 SG 值，默认为 0 号点。结果为零表示后手必胜。
    int grundy(int ground = 0) const {
        if (n == 0) return 0;
        return grundy(std::vector<int>{ground});
    }
};

}
