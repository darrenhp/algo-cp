#include "../detail/adj_graph.hpp"
#include "../detail/union_find.hpp"
#include <cassert>
#ifndef CPG_EI_GRAPH_TREE_OFFLINE_LCA_HPP
#define CPG_EI_GRAPH_TREE_OFFLINE_LCA_HPP
// Adapted from ei1333/library/graph/tree/offline-lca.hpp (Unlicense)
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Offline LCA(オフライン最小共通祖先)
 **/
template <typename T>
std::vector<int> offline_lca(const AdjGraph<T> &g, std::vector<std::pair<int, int>> &qs,
                             int root = 0) {
    int n = (int)g.size();
    UnionFind uf(n);
    std::vector<int> st(n), mark(n), ptr(n), ans(qs.size(), -1);
    int top = 0;
    st[top] = root;
    for (auto &[l, r] : qs) {
        mark[l]++;
        mark[r]++;
    }
    std::vector<std::vector<std::pair<int, int>>> q(n);
    for (int i = 0; i < n; i++) {
        q[i].reserve(mark[i]);
        mark[i] = -1;
        ptr[i] = (int)g[i].size();
    }
    for (int i = 0; i < qs.size(); i++) {
        q[qs[i].first].emplace_back(qs[i].second, i);
        q[qs[i].second].emplace_back(qs[i].first, i);
    }
    auto run = [&](int u) -> bool {
        while (ptr[u]) {
            int v = g[u][--ptr[u]];
            if (mark[v] == -1) {
                st[++top] = v;
                return true;
            }
        }
        return false;
    };
    while (~top) {
        int u = st[top];
        if (mark[u] == -1) {
            mark[u] = u;
        } else {
            uf.unite(u, g[u][ptr[u]]);
            mark[uf.find(u)] = u;
        }
        if (not run(u)) {
            for (auto &[v, i] : q[u]) {
                if (~mark[v] and ans[i] == -1) {
                    ans[i] = mark[uf.find(v)];
                }
            }
            --top;
        }
    }
    return ans;
}
} // namespace cp
#endif
