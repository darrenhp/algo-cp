#ifndef CPG_MST_LAYERS
#define CPG_MST_LAYERS
#include "kruskal.hpp"
// 先收缩更轻的边，再在当前权值层建立允许重边的局部图。
namespace cp::detail {
struct LayerEdge {
    int u, v, id;
};
template <class E, class F> bool mst_layers(int n, const std::vector<E> &edges, F visit) {
    auto order = weight_order(edges);
    GraphUnionFind uf(n);
    std::vector<int> local(n, -1), roots;
    std::vector<LayerEdge> layer;
    int components = n;
    auto index = [&](int u) {
        if (local[u] < 0) {
            local[u] = roots.size();
            roots.push_back(u);
        }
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
}
#endif
