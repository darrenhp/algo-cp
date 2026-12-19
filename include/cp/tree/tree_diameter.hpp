#include "../detail/adj_graph.hpp"
#include "../detail/tree_input.hpp"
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
