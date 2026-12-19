#ifndef CPG_EXCHANGE_FOREST
#define CPG_EXCHANGE_FOREST
#include "../dynamic/link_cut.hpp"
namespace cp::detail {
// Keep the preferred forest. The path aggregate is its least preferred edge.
// Break ties by earlier input id. Vertex values never win against a real edge.
template <bool Maximize> struct ExchangeForest {
    using W = long long;
    struct Key {
        W w;
        int id;
    };
    struct Worst {
        using S = Key;
        static S identity() { return {0, -1}; }
        static S merge(S a, S b) {
            if (a.id < 0) return b;
            if (b.id < 0) return a;
            if (a.w == b.w) return a.id > b.id ? a : b;
            return (Maximize ? a.w < b.w : a.w > b.w) ? a : b;
        }
    };
    struct Edge {
        int u, v;
        W w;
        int node = -1;
    };
    mutable PathLinkCut<Worst> tree;
    std::vector<Edge> edges;
    std::vector<int> free_nodes;
    int components;
    __int128 total = 0;
    explicit ExchangeForest(int n) : tree(2 * n), components(n) {
        for (int u = n; u < 2 * n; u++) free_nodes.push_back(u);
    }
    bool same(int u, int v) const { return tree.same(u, v); }
    int worst(int u, int v) const {
        if (u == v || !same(u, v)) return -1;
        return tree.prod_path(u, v).id;
    }
    bool contains(int id) const { return edges[id].node >= 0; }
    // Only safe when the removed edge cannot have a surviving replacement.
    void detach(int id) {
        auto &e = edges[id];
        if (e.node < 0) return;
        tree.cut(e.u, e.node);
        tree.cut(e.v, e.node);
        free_nodes.push_back(e.node);
        e.node = -1;
        total -= e.w;
        ++components;
    }
    int insert(int u, int v, W w) {
        int id = edges.size();
        edges.push_back({u, v, w});
        if (u == v) return id;
        int j = worst(u, v);
        if (j >= 0) {
            if (Worst::merge({w, id}, {edges[j].w, j}).id == id) return id;
            detach(j);
        }
        int x = free_nodes.back();
        free_nodes.pop_back();
        edges[id].node = x;
        tree.set(x, {w, id});
        tree.link(u, x);
        tree.link(x, v);
        total += w;
        --components;
        return id;
    }
};
} // namespace cp::detail
#endif
