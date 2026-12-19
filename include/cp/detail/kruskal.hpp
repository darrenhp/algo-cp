#ifndef CPG_KRUSKAL
#define CPG_KRUSKAL
#include "union_find.hpp"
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
