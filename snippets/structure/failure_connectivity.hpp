#ifndef CPG_FAILURE_CONNECTIVITY
#define CPG_FAILURE_CONNECTIVITY
#ifndef CPG_GRAPH_LOWLINK_HPP
#define CPG_GRAPH_LOWLINK_HPP
// hitonanode/cplib-cpp/graph/lowlink.hpp
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

struct lowlink {
    int V; // # of vertices
    int E; // # of edges
    int k;
    std::vector<std::vector<std::pair<int, int>>> to;
    std::vector<std::pair<int, int>> edges;
    std::vector<int> root_ids; // DFS forestの構築で根になった頂点

    std::vector<int> is_bridge;       // Whether edge i is bridge or not, size = E
    std::vector<int> is_articulation; // whether vertex i is articulation point or not, size = V

    // lowlink
    std::vector<int> order;           // visiting order of DFS tree, size = V
    std::vector<int> lowlink_;        // size = V
    std::vector<int> is_dfstree_edge; // size = E

    int tecc_num;             // 二重辺連結成分数
    std::vector<int> tecc_id; // 各頂点が何個目の二重辺連結成分か

    int tvcc_num;             // 二重頂点連結成分数
    std::vector<int> tvcc_id; // 各辺が何個目の二重頂点連結成分か

    lowlink(int V)
        : V(V), E(0), k(0), to(V), is_articulation(V, 0), order(V, -1), lowlink_(V, -1),
          tecc_num(0), tvcc_num(0) {}

    int add(int u, int v) {
        add_edge(u, v);
        return E - 1;
    }
    void add_edge(int v1, int v2) {
        assert(v1 >= 0 and v1 < V);
        assert(v2 >= 0 and v2 < V);
        to[v1].emplace_back(v2, E);
        to[v2].emplace_back(v1, E);
        edges.emplace_back(v1, v2);
        is_bridge.push_back(0);
        is_dfstree_edge.push_back(0);
        tvcc_id.push_back(-1);
        E++;
    }

    int built_edges = -1;
    void reset(int n) { *this = lowlink(n); }
    void work() { build(); }
    void build() {
        if (built_edges == E) return;
        k = tvcc_num = tecc_num = 0;
        root_ids.clear();
        tecc_id.clear();
        order.assign(V, -1);
        is_articulation.assign(V, 0);
        is_bridge.assign(E, 0);
        is_dfstree_edge.assign(E, 0);
        tvcc_id.assign(E, -1);
        // Skip the incoming edge by id. A parallel edge to the parent is a back edge.
        struct Frame {
            int u, parent_edge, next = 0, children = 0;
        };
        std::vector<Frame> stack;
        std::vector<int> pending;
        for (int root = 0; root < V; ++root) if (order[root] < 0) {
            root_ids.push_back(root);
            order[root] = lowlink_[root] = k++;
            stack.push_back({root, -1});
            while (!stack.empty()) {
                auto &cur = stack.back();
                int u = cur.u, pe = cur.parent_edge;
                if (cur.next < (int)to[u].size()) {
                    auto [v, id] = to[u][cur.next++];
                    if (id == pe) continue;
                    // Each loop forms its own edge block and is never a bridge.
                    if (u == v) {
                        if (tvcc_id[id] < 0) tvcc_id[id] = tvcc_num++;
                    } else if (order[v] < 0) {
                        ++cur.children;
                        is_dfstree_edge[id] = 1;
                        pending.push_back(id);
                        order[v] = lowlink_[v] = k++;
                        stack.push_back({v, id});
                    } else if (order[v] < order[u]) {
                        pending.push_back(id);
                        lowlink_[u] = std::min(lowlink_[u], order[v]);
                    }
                    continue;
                }
                if (pe < 0) is_articulation[u] = cur.children > 1;
                stack.pop_back();
                if (pe < 0) continue;
                int p = stack.back().u;
                lowlink_[p] = std::min(lowlink_[p], lowlink_[u]);
                is_bridge[pe] = lowlink_[u] > order[p];
                if (lowlink_[u] < order[p]) continue;
                if (stack.back().parent_edge >= 0) is_articulation[p] = 1;
                int id;
                do {
                    id = pending.back();
                    pending.pop_back();
                    tvcc_id[id] = tvcc_num;
                } while (id != pe);
                ++tvcc_num;
            }
        }
        built_edges = E;
    }

    // Find two-edge-connected components and classify all vertices
    // Complexity: O(V + E)
    void label_edge_components() {
        build();
        if ((int)tecc_id.size() == V) return;
        tecc_num = 0;
        tecc_id.assign(V, -1);

        std::vector<int> st;
        for (int i = 0; i < V; i++) {
            if (tecc_id[i] != -1) continue;
            tecc_id[i] = tecc_num;
            st.push_back(i);
            while (!st.empty()) {
                int now = st.back();
                st.pop_back();
                for (const auto &edge : to[now]) {
                    int nxt = edge.first;
                    if (tecc_id[nxt] >= 0 or is_bridge[edge.second]) continue;
                    tecc_id[nxt] = tecc_num;
                    st.push_back(nxt);
                }
            }
            ++tecc_num;
        }
    }

    struct Bridge {
        int u, v, id;
    };
    // Endpoints are compressed component numbers. id stays in input order.
    std::vector<Bridge> bridge_forest() {
        label_edge_components();
        std::vector<Bridge> ans;
        for (int i = 0; i < E; i++) if (is_bridge[i]) {
            auto [u, v] = edges[i];
            ans.push_back({tecc_id[u], tecc_id[v], i});
        }
        return ans;
    }
    std::vector<std::vector<int>> two_edge_connected_components() {
        label_edge_components();
        std::vector<std::vector<int>> ret(tecc_num);
        for (int i = 0; i < V; ++i) ret[tecc_id[i]].push_back(i);
        return ret;
    }

    // Find biconnected components and enumerate vertices for each component.
    // Scan vertices in order, so a block only needs its last vertex to deduplicate.
    std::vector<std::vector<int>> biconnected_components_by_vertices() {
        build();
        std::vector<std::vector<int>> ret(tvcc_num);
        for (int u = 0; u < V; u++) {
            for (auto [v, id] : to[u]) {
                auto &block = ret[tvcc_id[id]];
                if (block.empty() || block.back() != u) block.push_back(u);
            }
            if (to[u].empty()) ret.push_back({u});
        }
        return ret;
    }

    // Find biconnected components and classify all edges
    // Complexity: O(V + E)
    std::vector<std::vector<int>> biconnected_components_by_edges() {
        build();
        std::vector<std::vector<int>> ret(tvcc_num);
        for (int i = 0; i < E; ++i) ret[tvcc_id[i]].push_back(i);
        return ret;
    }
};
namespace cp {
using Lowlink = ::lowlink;
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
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
        for (int u = 0; u < n; u++) at[in[u]] = u, end[u] = in[u] + 1;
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
