#pragma once
#include <vector>
#include <utility>

// 逐点统计短简单路径与三四元环 · O(n + m√m) 时间，O(n+m) 空间
// 无向简单图邻接表，顶点从 0 开始。路径按起点和顺序计数，环在每个经过的点只计一次。中间结果须在 long long 内。
namespace cp {
struct ShortPathCounts {
    long long p3 = 0, p4 = 0, p5 = 0, c3 = 0, c4 = 0;
};
inline std::vector<ShortPathCounts> short_paths_count(const std::vector<std::vector<int>> &g) {
    int n = g.size();
    std::vector<ShortPathCounts> ans(n);
    std::vector<int> mark(n, -1), cnt(n);
    auto deg = [&](int v) -> long long { return g[v].size(); };
    auto less = [&](int a, int b) { return std::pair{deg(a), a} < std::pair{deg(b), b}; };
    for (int a = 0; a < n; ++a) {
        for (int u : g[a]) {
            mark[u] = a;
            ans[a].p3 += deg(u) - 1;
        }
        auto scan = [&](auto visit) {
            for (int u : g[a])
                if (less(u, a))
                    for (int w : g[u])
                        if (less(w, a))
                            visit(u, w);
        };
        scan([&](int u, int w) {
            if (mark[w] == a && u < w) {
                ++ans[a].c3;
                ++ans[u].c3;
                ++ans[w].c3;
            }
            ans[a].c4 += cnt[w];
            ans[w].c4 += cnt[w]++;
        });
        scan([&](int u, int w) { ans[u].c4 += cnt[w] - 1; });
        scan([&](int, int w) { cnt[w] = 0; });
    }
    for (int i = 0; i < n; ++i) {
        auto &v = ans[i];
        for (int u : g[i])
            v.p4 += ans[u].p3 - (deg(i) - 1);
        v.p4 -= 2 * v.c3;
    }
    for (int i = 0; i < n; ++i) {
        auto &v = ans[i];
        for (int u : g[i])
            v.p5 += ans[u].p4;
        // 重复出现在第 3、4、5 个顶点的路径分别扣除。
        v.p5 -= v.p3 * (deg(i) - 1) - 2 * v.c3;
        v.p5 -= 2 * v.c3 * (deg(i) - 2) + 2 * v.c4;
    }
    return ans;
}
} // namespace cp
