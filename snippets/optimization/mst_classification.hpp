#ifndef CPG_MST_CLASSIFICATION
#define CPG_MST_CLASSIFICATION
#ifndef CPG_MST_LAYERS
#define CPG_MST_LAYERS
#ifndef CPG_KRUSKAL
#define CPG_KRUSKAL
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
#include <cassert>
#include <iostream>
#include <numeric>
namespace cp::detail {
template <class E> std::vector<int> weight_order(const std::vector<E> &edges) {
    std::vector<int> ids(edges.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        return edges[i].w != edges[j].w ? edges[i].w < edges[j].w : i < j;
    });
    return ids;
}
template <class E>
std::vector<int> kruskal(int n, const std::vector<E> &edges, const std::vector<int> &order) {
    UnionFind uf(n);
    std::vector<int> ids;
    for (int i : order) if (uf.unite(edges[i].u, edges[i].v)) ids.push_back(i);
    return ids;
}
struct MSTInput {
    using W = long long;
    struct Edge {
        int u, v;
        W w;
    };
    int n;
    std::vector<Edge> edges;
    explicit MSTInput(int n) : n(n) { assert(n > 0); }
    void reset(int vertices) {
        assert(vertices > 0);
        n = vertices;
        edges.clear();
    }
    void read_edges(int m, int base = 1, std::istream &in = std::cin) {
        for (int i = 0; i < m; i++) {
            int u, v;
            W w;
            if (!(in >> u >> v >> w)) return;
            add(u - base, v - base, w);
        }
    }
    int add(int u, int v, W w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
};
} // namespace cp::detail
#endif
namespace cp::detail {
// Contract strictly cheaper edges. Each layer is a multigraph with local vertex ids.
struct LayerEdge {
    int u, v, id;
};
template <class E, class F> bool mst_layers(int n, const std::vector<E> &edges, F visit) {
    auto order = weight_order(edges);
    UnionFind uf(n);
    std::vector<int> local(n, -1), roots;
    std::vector<LayerEdge> layer;
    int components = n;
    auto index = [&](int u) {
        if (local[u] < 0) local[u] = roots.size(), roots.push_back(u);
        return local[u];
    };
    for (int l = 0, r; l < (int)order.size(); l = r) {
        roots.clear();
        layer.clear();
        for (r = l; r < (int)order.size() && edges[order[r]].w == edges[order[l]].w; r++) {
            int i = order[r], u = uf.find(edges[i].u), v = uf.find(edges[i].v);
            if (u != v) layer.push_back({index(u), index(v), i});
        }
        if (!layer.empty()) visit((int)roots.size(), layer);
        for (int u : roots) local[u] = -1;
        for (auto [u, v, id] : layer) components -= uf.unite(roots[u], roots[v]);
        if (components == 1) break;
    }
    return components == 1;
}
} // namespace cp::detail
#endif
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
namespace cp {
struct MSTClassification : detail::MSTInput {
    using MSTInput::MSTInput;
    enum Role { Never, Optional, Required };
    // Also works for minimum spanning forests of disconnected graphs.
    template <class E> static std::vector<Role> solve(int n, const std::vector<E> &edges) {
        std::vector<Role> ans(edges.size(), Never);
        detail::mst_layers(n, edges, [&](int k, const auto &layer) {
            if (layer.size() == 1) {
                ans[layer[0].id] = Required;
                return;
            }
            Lowlink g(k);
            for (auto [u, v, id] : layer) g.add(u, v);
            g.work();
            for (int i = 0; i < (int)layer.size(); i++)
                ans[layer[i].id] = g.is_bridge[i] ? Required : Optional;
        });
        return ans;
    }
    auto work() const { return solve(n, edges); }
};
} // namespace cp
#endif
