#pragma once
#include <algorithm>
#include <cassert>
#include <ranges>
#include <utility>
#include <vector>

// 树的先序、欧拉游走与二边路径分解 · O(n+m)
// 显式栈记录进入与返回事件。无向简单图沿生成树自底向上配对边，奇数条时借用父边。
// 顶点从 0 开始。先序子树范围 [in[v],out[v])，每个奇边连通块留下一个未配对边号。
namespace cp {
// 无向树顶点从 0 编号。preorder 中子树为 [in[v],out[v])，tour 在每次回到父亲时追加父亲。
struct TreeWalk {
    std::vector<int> in, out, parent, depth, preorder, tour, first;
    explicit TreeWalk(const std::vector<std::vector<int>> &g, int root = 0)
        : in(g.size(), -1), out(g.size()), parent(g.size(), -1), depth(g.size()), first(g.size()) {
        if (g.empty())
            return;
        std::vector<std::pair<int, int>> st{{root, 0}};
        while (!st.empty()) {
            auto &[v, i] = st.back();
            if (i == 0) {
                in[v] = preorder.size();
                preorder.push_back(v);
                first[v] = tour.size();
                tour.push_back(v);
            }
            if (i == int(g[v].size())) {
                out[v] = preorder.size();
                st.pop_back();
                if (!st.empty())
                    tour.push_back(st.back().first);
                continue;
            }
            int u = g[v][i++];
            if (u == parent[v])
                continue;
            assert(in[u] < 0);
            parent[u] = v;
            depth[u] = depth[v] + 1;
            st.emplace_back(u, 0);
        }
        assert(preorder.size() == g.size());
    }
};
// 无向简单图，顶点与边从 0 编号。按生成树逆序配对，每个奇边连通块剩一条边。
struct TwoEdgePaths {
    struct Path {
        int a, b, c, first, second;
    };
    std::vector<Path> paths;
    std::vector<int> unused;
    TwoEdgePaths(int n, const std::vector<std::pair<int, int>> &edges) {
        std::vector<std::vector<int>> g(n), pending(n);
        int m = edges.size();
        for (int i = 0; i < m; ++i) {
            auto [u, v] = edges[i];
            assert(u != v);
            g[u].push_back(i);
            g[v].push_back(i);
        }
        std::vector<int> par(n, -1), order;
        std::vector<bool> vis(n), used(m);
        auto other = [&](int i, int x) {
            auto [u, v] = edges[i];
            return x ^ u ^ v;
        };
        for (int root = 0; root < n; ++root)
            if (!vis[root]) {
                vis[root] = true;
                order.push_back(root);
                for (int k = order.size() - 1; k < int(order.size()); ++k) {
                    int u = order[k];
                    for (int i : g[u])
                        if (!used[i]) {
                            used[i] = true;
                            int v = other(i, u);
                            if (!vis[v]) {
                                vis[v] = true;
                                par[v] = i;
                                order.push_back(v);
                            } else
                                pending[u].push_back(i);
                        }
                }
            }
        for (int v : std::views::reverse(order)) {
            auto &a = pending[v];
            if (par[v] != -1) {
                if (a.size() % 2)
                    a.push_back(par[v]);
                else
                    pending[other(par[v], v)].push_back(par[v]);
            }
            if (a.size() % 2) {
                unused.push_back(a.back());
                a.pop_back();
            }
            for (int i = 0; i < int(a.size()); i += 2)
                paths.push_back({other(a[i], v), v, other(a[i + 1], v), a[i], a[i + 1]});
        }
    }
};
} // namespace cp
