#pragma once
#include <map>
#include <vector>
#include <utility>
#include <cassert>
// 双端串并联图分解 · O((n+m) log n)
// 顶点、边号、分解树节点均为 0 基。允许重边，禁止自环和孤立点。root 为 −1 表示失败。叶子 id 为原边号。子节点的两个端点方向可能与父节点相反。
namespace cp {
struct SeriesParallel {
    enum Type { Edge, Series, Parallel };
    struct Node {
        int s, t;
        Type type;
        int left = -1, right = -1;
    };
    std::vector<Node> tree;
    int root = -1;
    SeriesParallel(int n, int s, int t, const std::vector<std::pair<int, int>> &edges) {
        assert(0 <= s && s < n && 0 <= t && t < n && s != t);
        std::vector<std::map<int, int>> g(n);
        std::vector<int> q;
        auto join = [&](int a, int b, int id) {
            if (g[a].contains(b)) {
                tree.push_back({a, b, Parallel, g[a].at(b), id});
                id = int(tree.size()) - 1;
            }
            g[a][b] = g[b][a] = id;
            for (int v : {a, b})
                if (v != s && v != t && g[v].size() == 2)
                    q.push_back(v);
        };
        for (auto [a, b] : edges) {
            if (a == b)
                return;
            tree.push_back({a, b, Edge});
        }
        for (int i = 0; i < int(edges.size()); i++)
            join(edges[i].first, edges[i].second, i);
        int live = n;
        while (!q.empty()) {
            int v = q.back();
            q.pop_back();
            if (g[v].size() != 2)
                continue;
            auto [a, i] = *g[v].begin();
            auto [b, j] = *g[v].rbegin();
            g[a].erase(v);
            g[b].erase(v);
            g[v].clear();
            --live;
            tree.push_back({a, b, Series, i, j});
            join(a, b, int(tree.size()) - 1);
        }
        if (live == 2 && g[s].contains(t))
            root = g[s].at(t);
    }
};
} // namespace cp
