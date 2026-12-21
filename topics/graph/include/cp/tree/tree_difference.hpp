#ifndef CPG_TREE_DIFFERENCE
#define CPG_TREE_DIFFERENCE
#include "../detail/heavy_light.hpp"

namespace cp {

// Batch path additions. Finish in O(n) without modifying the accumulated differences.
struct TreeDifference : HLD {
    using W = long long;
    std::vector<W> diff;
    bool edges;
    explicit TreeDifference(int n, bool edges = false) : HLD(n), diff(n), edges(edges) {}
    void reset(int vertices) { *this = TreeDifference(vertices, edges); }
    void work(int root = 0) {
        HLD::work(root);
        diff.assign(n, 0);
    }
    void apply_path(int u, int v, W x = 1) {
        int w = lca(u, v);
        diff[u] += x;
        diff[v] += x;
        diff[w] -= x;
        if (edges)
            diff[w] -= x;
        else if (par[w] >= 0)
            diff[par[w]] -= x;
    }
    std::vector<W> values() const {
        auto a = diff;
        for (int i = n - 1; i > 0; --i) {
            int v = rev[i];
            a[par[v]] += a[v];
        }
        return a;
    }
};
} // namespace cp
#endif
