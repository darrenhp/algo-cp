#ifndef CPG_HOPCROFT_KARP
#define CPG_HOPCROFT_KARP
#include <algorithm>
#include <utility>
#include <vector>

// 从合法匹配出发，按层增广。结束后保留交错路的可达标记。
namespace cp::detail {
inline int hopcroft_karp(const std::vector<std::vector<int>> &g, std::vector<int> &left,
                         std::vector<int> &right, std::vector<int> &d,
                         const std::vector<int> &color = {}) {
    int n = g.size(), size = 0;
    std::vector<int> roots, q, next(n), path;
    for (int u = 0; u < n; u++) if (color.empty() || !color[u]) {
        roots.push_back(u);
        size += left[u] >= 0;
    }
    for (;;) {
        q.clear();
        d.assign(n, -1);
        for (int u : roots) if (left[u] < 0) {
            q.push_back(u);
            d[u] = 0;
        }
        int last = n;
        for (int i = 0; i < (int)q.size() && d[q[i]] <= last; i++) {
            int u = q[i];
            for (int v : g[u]) {
                int w = right[v];
                if (w < 0)
                    last = d[u];
                else if (d[w] < 0) {
                    d[w] = d[u] + 1;
                    q.push_back(w);
                }
            }
        }
        if (last == n) return size;
        std::ranges::fill(next, 0);
        for (int s : roots) if (left[s] < 0) {
            path = {s};
            while (!path.empty()) {
                int u = path.back();
                if (next[u] == (int)g[u].size()) {
                    d[u] = -1;
                    path.pop_back();
                    continue;
                }
                int v = g[u][next[u]++], w = right[v];
                if (w >= 0) {
                    if (d[u] < last && d[w] == d[u] + 1) path.push_back(w);
                    continue;
                }
                if (d[u] != last) continue;
                for (auto it = path.rbegin(); it != path.rend(); ++it) {
                    right[v] = *it;
                    std::swap(left[*it], v);
                    d[*it] = -1;
                }
                ++size;
                break;
            }
        }
    }
}
}
#endif
