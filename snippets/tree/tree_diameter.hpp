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
