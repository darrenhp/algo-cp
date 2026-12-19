#ifndef CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
#define CPG_GRAPH_EXTENDED_BLOCK_CUT_TREES_HPP
// hitonanode/cplib-cpp/graph/extended_block_cut_trees.hpp
#include "lowlink.hpp"
#include <cassert>
#include <utility>
#include <vector>

// Construct block cut tree (or forest) from a given graph
// Complexity: O(N + M), N = |vertices|, M = |edges|
namespace cp {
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
                if (b < 0) {
                    b = B++;
                    to.emplace_back();
                }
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
using BlockCutTree = extended_block_cut_trees;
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
