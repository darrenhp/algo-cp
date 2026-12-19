#ifndef CPG_DAG_PATH_COVER
#define CPG_DAG_PATH_COVER
#ifndef CPG_HOPCROFT_KARP
#define CPG_HOPCROFT_KARP
#include <algorithm>
#include <utility>
#include <vector>

namespace cp::detail {
// left and right can alias when the partitions use disjoint vertex numbers.
// Keep a valid initial matching. On exit d marks alternating reachability.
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
        std::fill(next.begin(), next.end(), 0);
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
                // The previous match of each left vertex leads back to its parent.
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
} // namespace cp::detail
#endif
#include <cassert>

namespace cp {

// Vertex-disjoint path cover of a DAG, including singleton paths.
struct DAGPathCover {
    int n;
    std::vector<std::pair<int, int>> edges;
    void reset(int vertices) { *this = DAGPathCover(vertices); }
    explicit DAGPathCover(int n) : n(n) {}
    void arc(int u, int v) { edges.emplace_back(u, v); }
    std::vector<std::vector<int>> work() const {
        std::vector<std::vector<int>> g(n);
        std::vector<int> pred(n, -1), succ(n, -1), d;
        for (auto [u, v] : edges) g[u].push_back(v);
        detail::hopcroft_karp(g, succ, pred, d);
        std::vector<std::vector<int>> paths;
        int count = 0;
        for (int s = 0; s < n; s++) if (pred[s] == -1) {
            paths.emplace_back();
            for (int u = s; u != -1; u = succ[u]) {
                paths.back().push_back(u);
                ++count;
            }
        }
        assert(count == n);
        return paths;
    }
};
} // namespace cp
#endif
