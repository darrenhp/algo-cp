#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_TREE_TREE_DIAMETER_HPP
#define CPG_EI_GRAPH_TREE_TREE_DIAMETER_HPP
// Adapted from ei1333/library/graph/tree/tree-diameter.hpp (Unlicense)
#include <algorithm>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Tree-Diameter(木の直径)
 *
 */
template <typename T = int> struct TreeDiameter : AdjGraph<T> {
  public:
    using AdjGraph<T>::AdjGraph;
    void reset(int vertices) { *this = TreeDiameter(vertices); }
    using AdjGraph<T>::g;
    std::vector<Edge<T>> path;

    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, this->size(), in, base);
    }
    auto work() { return build(); }
    T build() {
        path.clear();
        auto [unused, from] = farthest(0);
        auto [length, to] = farthest(from);
        // parent_edge[v] indexes the forward edge from its parent to v.
        for (int v = to; v != from;) {
            auto [u, i] = parent_edge[v];
            path.push_back(g[u][i]);
            v = u;
        }
        std::reverse(path.begin(), path.end());
        return length;
    }

    explicit TreeDiameter(const AdjGraph<T> &g) : AdjGraph<T>(g) {}

  private:
    std::vector<std::pair<int, int>> parent_edge;
    std::pair<T, int> farthest(int root) {
        parent_edge.assign(g.size(), {-1, -1});
        std::vector<std::pair<T, int>> stack{{T{}, root}};
        auto best = stack.back();
        while (!stack.empty()) {
            best = std::max(best, stack.back());
            auto [d, u] = stack.back();
            stack.pop_back();
            for (int i = 0; i < (int)g[u].size(); ++i) {
                const auto &e = g[u][i];
                if (e.to == parent_edge[u].first) continue;
                parent_edge[e.to] = {u, i};
                stack.emplace_back(d + e.cost, e.to);
            }
        }
        return best;
    }
};
} // namespace cp
#endif
