#include "../detail/adj_graph.hpp"
#include "../detail/tree_input.hpp"
#include <cassert>
#ifndef CPG_EI_GRAPH_TREE_TREE_DIAMETER_HPP
#define CPG_EI_GRAPH_TREE_TREE_DIAMETER_HPP
// Adapted from ei1333/library/graph/tree/tree-diameter.hpp (Unlicense)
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
    using AdjGraph<T>::g;
    std::vector<Edge<T>> path;

    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, this->size(), in, base);
    }
    auto work() { return build(); }
    T build() {
        path.clear();
        to.assign(g.size(), -1);
        auto p = dfs(0, -1);
        auto q = dfs(p.second, -1);

        int now = p.second;
        while (now != q.second) {
            for (auto &e : g[now]) {
                if (to[now] == e.to) {
                    path.emplace_back(e);
                }
            }
            now = to[now];
        }
        return q.first;
    }

    explicit TreeDiameter(const AdjGraph<T> &g) : AdjGraph<T>(g) {}

  private:
    std::vector<int> to;

    std::pair<T, int> dfs(int idx, int par) {
        std::pair<T, int> ret(0, idx);
        for (auto &e : g[idx]) {
            if (e.to == par) continue;
            auto cost = dfs(e.to, idx);
            cost.first += e.cost;
            if (ret < cost) {
                ret = cost;
                to[idx] = e.to;
            }
        }
        return ret;
    }
};
} // namespace cp
#endif
