#pragma once
#include <vector>
#include <utility>
// 线图的最大匹配 · O(n+m)
// 顶点和边号均从 0 开始，返回互不重复的边号对。支持重边和自环，无需显式建线图。
namespace cp {
inline std::vector<std::pair<int, int>>
line_graph_matching(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> a(n), pending(n);
    for (int i = 0; i < int(edges.size()); i++) {
        auto [u, v] = edges[i];
        a[u].push_back(i);
        a[v].push_back(i);
    }
    std::vector<int> order, parent(n, -1), pe(n);
    std::vector<bool> used(edges.size());
    for (int r = 0; r < n; r++)
        if (parent[r] == -1) {
            int start = order.size();
            parent[r] = r;
            order.push_back(r);
            for (int j = start; j < int(order.size()); j++) {
                int u = order[j];
                for (int i : a[u])
                    if (!used[i]) {
                        used[i] = true;
                        int v = edges[i].first ^ edges[i].second ^ u;
                        if (parent[v] < 0) {
                            parent[v] = u;
                            pe[v] = i;
                            order.push_back(v);
                        } else
                            pending[u].push_back(i);
                    }
            }
        }
    std::vector<std::pair<int, int>> ans;
    for (int j = n - 1; j >= 0; j--) {
        int u = order[j];
        auto &v = pending[u];
        if (parent[u] != u)
            pending[v.size() % 2 ? u : parent[u]].push_back(pe[u]);
        for (int i = 1; i < int(v.size()); i += 2)
            ans.emplace_back(v[i - 1], v[i]);
    }
    return ans;
}
} // namespace cp
