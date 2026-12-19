#ifndef CPG_COLOR_FOREST
#define CPG_COLOR_FOREST
#include "matroid_intersection.hpp"
#include <climits>
namespace cp {
// Maximum cardinality first, then minimum cost subject to per-color upper bounds.
struct ColorForest {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> ids;
        int components;
    };
    explicit ColorForest(int n, int colors) : n(n), groups(colors), limit(colors, 1) {}
    void reset(int n, int colors) { *this = ColorForest(n, colors); }
    void set_limit(int color, int k) {
        assert(k >= 0);
        limit.at(color) = k;
    }
    int add(int u, int v, int color, W cost = 0) {
        int id = edges.size();
        groups.at(color).push_back(id);
        edges.emplace_back(u, v);
        weights.push_back(cost);
        return id;
    }
    Result work() const {
        int m = edges.size();
        GraphicMatroid forest(n, edges);
        PartitionMatroid quota(m, groups, limit);
        std::vector<bool> take(m);
        while (matroid_intersection_augment(forest, quota, take, weights)) {
        }
        __int128 total = 0;
        Result r{0, {}, n};
        for (int i = 0; i < m; i++) if (take[i]) {
            r.ids.push_back(i);
            total += weights[i];
            --r.components;
        }
        assert(LLONG_MIN <= total && total <= LLONG_MAX);
        r.cost = W(total);
        return r;
    }

  private:
    int n;
    std::vector<std::vector<int>> groups;
    std::vector<int> limit;
    std::vector<std::pair<int, int>> edges;
    std::vector<__int128> weights;
};
} // namespace cp
#endif
