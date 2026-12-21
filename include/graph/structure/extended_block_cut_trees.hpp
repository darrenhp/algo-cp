#ifndef CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
#define CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/extended_block_cut_trees.hpp
#include "lowlink.hpp"
#include <cassert>
#include <utility>
#include <vector>

// 圆方树 · O(n + m)
// 用方点表示点双分量，将割点问题转成树上路径。
// 顶点从 0 开始编号。
namespace cp {
struct BlockCutTree {
    int N, B = 0;
    std::vector<std::vector<int>> to;
    std::vector<int> block_of;
    cp::Lowlink graph;
    explicit BlockCutTree(int n) : N(n), graph(n) {}
    BlockCutTree(int n, const std::vector<std::pair<int, int>> &edges)
        : BlockCutTree(n) {
        for (auto [u, v] : edges) add(u, v);
        work();
    }
    explicit BlockCutTree(cp::Lowlink g) : N(g.V), graph(std::move(g)) { work(); }
    void reset(int n) { *this = BlockCutTree(n); }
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
                if (b < 0) {
                    b = B++;
                    to.emplace_back();
                }
                block_of[id] = N + b;
                auto &vs = to[N + b];
                if (vs.empty() || vs.back() != u) add_edge(u, b);
            }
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
}
#endif
