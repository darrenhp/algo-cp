#ifndef CPG_FUNCTIONAL_GRAPH
#define CPG_FUNCTIONAL_GRAPH
#include <bits/stdc++.h>
#include <cassert>
namespace cp {
// Directed graph with exactly one outgoing edge per vertex.
struct FunctionalGraph {
    int n;
    std::vector<int> id, entry, depth, pos;
    std::vector<std::vector<int>> cycles, up;
    explicit FunctionalGraph(const std::vector<int> &next)
        : n(next.size()), id(n, -1), entry(n), depth(n), pos(n), up{next} {
        std::vector<int> deg(n), q;
        for (int v : next) {
            assert(0 <= v && v < n);
            ++deg[v];
        }
        for (int i = 0; i < n; i++)
            if (!deg[i])
                q.push_back(i);
        for (int i = 0; i < (int)q.size(); i++)
            if (!--deg[next[q[i]]])
                q.push_back(next[q[i]]);
        for (int i = 0; i < n; i++)
            if (deg[i] && id[i] < 0) {
                cycles.emplace_back();
                for (int u = i; id[u] < 0; u = next[u]) {
                    id[u] = (int)cycles.size() - 1;
                    entry[u] = u;
                    pos[u] = cycles.back().size();
                    cycles.back().push_back(u);
                }
            }
        for (auto it = q.rbegin(); it != q.rend(); ++it) {
            int u = *it, v = next[u];
            id[u] = id[v];
            entry[u] = entry[v];
            depth[u] = depth[v] + 1;
        }
        for (int j = 1; (1LL << j) < n; j++) {
            up.emplace_back(n);
            for (int u = 0; u < n; u++)
                up[j][u] = up[j - 1][up[j - 1][u]];
        }
    }
    int jump(int u, unsigned long long k) const {
        if (k >= (unsigned)depth[u]) {
            const auto &c = cycles[id[u]];
            return c[(pos[entry[u]] + (k - depth[u]) % c.size()) % c.size()];
        }
        for (int j = 0; k; k >>= 1, j++)
            if (k & 1)
                u = up[j][u];
        return u;
    }
    // Minimum number of steps from u to v, or -1.
    int distance(int u, int v) const {
        if (id[u] != id[v] || depth[u] < depth[v])
            return -1;
        if (depth[v]) {
            int k = depth[u] - depth[v];
            return jump(u, k) == v ? k : -1;
        }
        int len = cycles[id[u]].size();
        return depth[u] + (pos[v] - pos[entry[u]] + len) % len;
    }
};
} // namespace cp
#endif
