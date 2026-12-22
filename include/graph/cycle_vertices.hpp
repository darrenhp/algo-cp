#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
#include "structure/strongly_connected_components.hpp"

// 所有有向环的公共顶点 · O(n+m) 寻环，每个候选再做一次 O(n+m) 检查
// 顶点从 0 开始，返回升序编号。原图无环时返回空。支持自环与重边，适合首个环较短的图。
namespace cp {
inline std::vector<int> cycle_vertices(int n, const std::vector<std::pair<int, int>> &edges) {
    SCC g(n);
    for (auto [u, v] : edges)
        g.add_edge(u, v);
    auto cycle = g.detect_cycle();
    std::vector<int> ans;
    for (int x : cycle) {
        std::vector<int> deg(n), q;
        for (auto [u, v] : edges)
            if (u != x && v != x)
                ++deg[v];
        for (int i = 0; i < n; ++i)
            if (i != x && !deg[i])
                q.push_back(i);
        for (int i = 0; i < int(q.size()); ++i)
            for (int v : g.to[q[i]])
                if (v != x && !--deg[v])
                    q.push_back(v);
        if (int(q.size()) == n - 1)
            ans.push_back(x);
    }
    std::ranges::sort(ans);
    return ans;
}
} // namespace cp
