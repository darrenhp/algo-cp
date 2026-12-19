#ifndef CPG_FAILURE_CONNECTIVITY
#define CPG_FAILURE_CONNECTIVITY
#include "lowlink.hpp"
#include <algorithm>
#include <utility>
#include <vector>

namespace cp {
// Static undirected multigraph. Each query removes just one vertex or edge.
struct FailureConnectivity {
    Lowlink graph;
    std::vector<int> component, end;
    std::vector<std::vector<int>> cuts;
    explicit FailureConnectivity(int n) : graph(n) {}
    explicit FailureConnectivity(Lowlink g) : graph(std::move(g)) { work(); }
    int add(int u, int v) { return graph.add(u, v); }
    void reset(int n) { *this = FailureConnectivity(n); }
    void work() {
        graph.work();
        int n = graph.V;
        const auto &in = graph.order;
        std::vector<int> at(n), parent(n, -1);
        cuts.assign(n, {});
        component.resize(n);
        end.resize(n);
        for (int u = 0; u < n; u++) {
            at[in[u]] = u;
            end[u] = in[u] + 1;
        }
        for (int i = 0; i < graph.E; i++) if (graph.is_dfstree_edge[i]) {
            auto [u, v] = graph.edges[i];
            if (in[u] > in[v]) std::swap(u, v);
            parent[v] = u;
        }
        // Only children with no back edge above the parent split off after deletion.
        for (int v : at) {
            int p = parent[v];
            component[v] = p < 0 ? v : component[p];
            if (p >= 0 && graph.lowlink_[v] >= in[p]) cuts[p].push_back(v);
        }
        for (int i = n - 1; i >= 0; i--) {
            int v = at[i], p = parent[v];
            if (p >= 0) end[p] = std::max(end[p], end[v]);
        }
    }
    bool without_vertex(int u, int v, int x) const {
        return u != x && v != x && component[u] == component[v] && part(u, x) == part(v, x);
    }
    bool without_edge(int u, int v, int id) const {
        if (component[u] != component[v]) return false;
        if (!graph.is_bridge[id]) return true;
        auto [a, b] = graph.edges[id];
        int c = graph.order[a] > graph.order[b] ? a : b;
        return inside(u, c) == inside(v, c);
    }

  private:
    bool inside(int u, int root) const {
        return graph.order[root] <= graph.order[u] && graph.order[u] < end[root];
    }
    int part(int u, int x) const {
        const auto &a = cuts[x];
        auto it = std::upper_bound(a.begin(), a.end(), u,
                                   [&](int v, int w) { return graph.order[v] < graph.order[w]; });
        if (it == a.begin()) return -1;
        int c = *--it;
        return inside(u, c) ? c : -1;
    }
};
} // namespace cp
#endif
