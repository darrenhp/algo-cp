#ifndef CPG_GRAPH_LOWLINK_HPP
#define CPG_GRAPH_LOWLINK_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/lowlink.hpp
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

// 割点、桥与双连通分量 · O(n + m)
// 一次 DFS 分析删点或删边后的连通性。
// 顶点从 0 开始编号。
namespace cp {
struct Lowlink {
    int V;
    int E;
    int k;
    std::vector<std::vector<std::pair<int, int>>> to;
    std::vector<std::pair<int, int>> edges;
    std::vector<int> root_ids;

    std::vector<int> is_bridge;
    std::vector<int> is_articulation;

    std::vector<int> order;
    std::vector<int> lowlink_;
    std::vector<int> is_dfstree_edge;

    int tecc_num;             // 二重辺連結成分数
    std::vector<int> tecc_id;

    int tvcc_num;             // 二重頂点連結成分数
    std::vector<int> tvcc_id;

    Lowlink(int V)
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
    void reset(int n) { *this = Lowlink(n); }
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

    // 复杂度 O(V + E)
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

    // 复杂度 O(V + E)
    std::vector<std::vector<int>> biconnected_components_by_edges() {
        build();
        std::vector<std::vector<int>> ret(tvcc_num);
        for (int i = 0; i < E; ++i) ret[tvcc_id[i]].push_back(i);
        return ret;
    }
};
}
#endif
