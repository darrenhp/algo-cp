#pragma once
#include <array>
#include <vector>

// 无向图的非传递三元组 · O(n+m)
// 无向简单图邻接表，顶点从 0 开始。返回顺序为两个端点夹中心点，无解返回三个 −1。
namespace cp {
inline std::array<int, 3> induced_path3(const std::vector<std::vector<int>> &g) {
    int n = g.size();
    std::vector<int> seen(n), mark(n, -1);
    for (int i = 0; i < n; ++i)
        if (!seen[i]) {
            std::vector<int> q{i};
            seen[i] = 1;
            int a = i;
            for (int j = 0; j < int(q.size()); ++j) {
                int u = q[j];
                if (g[u].size() < g[a].size())
                    a = u;
                for (int v : g[u])
                    if (!seen[v]) {
                        seen[v] = 1;
                        q.push_back(v);
                    }
            }
            if (g[a].size() + 1 == q.size())
                continue;
            mark[a] = a;
            for (int v : g[a])
                mark[v] = a;
            for (int b : g[a])
                for (int c : g[b])
                    if (mark[c] != a)
                        return {a, b, c};
        }
    return {-1, -1, -1};
}
} // namespace cp
