#ifndef CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
#define CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
// hitonanode/cplib-cpp/graph/extended_block_cut_trees.hpp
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
#include <cassert>
#include <utility>
#include <vector>

// Construct block cut tree (or forest) from a given graph
// Complexity: O(N + M), N = |vertices|, M = |edges|
struct extended_block_cut_trees {
    int N, B = 0;
    // [0,N) original vertices, [N,N+B) blocks. Self-loops have block -1.
    std::vector<std::vector<int>> to;
    std::vector<int> block_of;
    cp::Lowlink graph;
    explicit extended_block_cut_trees(int n) : N(n), graph(n) {}
    extended_block_cut_trees(int n, const std::vector<std::pair<int, int>> &edges)
        : extended_block_cut_trees(n) {
        for (auto [u, v] : edges) add(u, v);
        work();
    }
    explicit extended_block_cut_trees(cp::Lowlink g) : N(g.V), graph(std::move(g)) { work(); }
    void reset(int n) { *this = extended_block_cut_trees(n); }
    int add(int u, int v) { return graph.add(u, v); }
    void work() {
        graph.work();
        to.clear();
        to.resize(N);
        B = 0;
        block_of.assign(graph.E, -1);
        std::vector<int> index(graph.tvcc_num, -1);
        for (int u = 0; u < N; u++) {
            for (auto [v, id] : graph.to[u]) if (u != v) {
                int &b = index[graph.tvcc_id[id]];
                if (b < 0) b = B++, to.emplace_back();
                block_of[id] = N + b;
                auto &vs = to[N + b];
                if (vs.empty() || vs.back() != u) add_edge(u, b);
            }
            // Preserve singleton components, including vertices incident only to loops.
            if (to[u].empty()) {
                to.emplace_back();
                add_edge(u, B++);
            }
        }
    }

    int size() const { return N + B; }

    bool is_articulation_point(int vertex) const {
        assert(0 <= vertex and vertex < N);
        return to[vertex].size() > 1;
    }

    int block_size(int block) const {
        assert(0 <= block and block < B);
        return to[N + block].size();
    }

    const std::vector<int> &block_vertices(int block) const {
        assert(0 <= block and block < B);
        return to[N + block];
    }

    std::vector<std::vector<int>> biconnected_components() const {
        return std::vector<std::vector<int>>(to.begin() + N, to.end());
    }

    // first < N (vertices), second >= N (blocks)
    std::vector<std::pair<int, int>> get_edges() const {
        std::vector<std::pair<int, int>> edges;
        for (int i = 0; i < N; ++i) {
            for (int j : to[i]) edges.emplace_back(i, j);
        }
        return edges;
    }

  private:
    void add_edge(int vertex, int block) {
        assert(0 <= vertex and vertex < N);
        assert(0 <= block and block < B);
        to[vertex].push_back(N + block);
        to[N + block].push_back(vertex);
    }
};
namespace cp {
using BlockCutTree = ::extended_block_cut_trees;
} // namespace cp
#endif
