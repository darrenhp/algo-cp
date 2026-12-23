#pragma once
#include <vector>
#include <utility>
// 奇环证据与删除一条边后二分染色 · O(n+m)
// 无向图顶点和边号均从 0 开始，允许重边自环。removed 为 -1 表示原图二分，-2 表示无解。odd_cycle 按环序给点，不重复首点。
namespace cp {
struct BipartiteRepair {
    int removed;
    std::vector<int> color, odd_cycle;
};
inline BipartiteRepair almost_bipartite(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v] = edges[i];
        adj[u].push_back(i);
        adj[v].push_back(i);
    }
    std::vector<int> par(n, -1), pe(n), color(n, -1), bad(n), good(n), order, cycle, st;
    std::vector<bool> used(edges.size());
    int conflicts = 0, last = -1;
    for (int r = 0; r < n; r++)
        if (color[r] < 0) {
            st.push_back(r);
            order.push_back(r);
            color[r] = 0;
            while (!st.empty()) {
                int u = st.back();
                if (adj[u].empty()) {
                    st.pop_back();
                    continue;
                }
                int i = adj[u].back();
                adj[u].pop_back();
                if (used[i])
                    continue;
                used[i] = true;
                int v = edges[i].first ^ edges[i].second ^ u;
                if (color[v] < 0) {
                    par[v] = u;
                    pe[v] = i;
                    color[v] = color[u] ^ 1;
                    st.push_back(v);
                    order.push_back(v);
                    continue;
                }
                bool err = color[u] == color[v];
                auto &diff = err ? bad : good;
                ++diff[u];
                --diff[v];
                if (err) {
                    ++conflicts;
                    last = i;
                    if (cycle.empty()) {
                        for (int x = u; x != v; x = par[x])
                            cycle.push_back(x);
                        cycle.push_back(v);
                    }
                }
            }
        }
    if (conflicts > 1) {
        last = -2;
        for (int j = n - 1; j >= 0; --j) {
            int u = order[j], p = par[u];
            if (p < 0)
                continue;
            if (bad[u] == conflicts && !good[u])
                last = pe[u];
            bad[p] += bad[u];
            good[p] += good[u];
        }
        if (last < 0)
            color.clear();
        else
            for (int u : order)
                if (par[u] >= 0)
                    color[u] = color[par[u]] ^ (pe[u] != last);
    }
    return {last, std::move(color), std::move(cycle)};
}
} // namespace cp
