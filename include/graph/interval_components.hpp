#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>
#include "../ds/unionfind.hpp"

// 区间相交图的连通分量 · O(n log n)
// 区间为 [l,r)，仅端点相接不算相交，空区间独立。返回并查集，按原输入顺序从 0 编号。
namespace cp {
template <class T> UnionFind interval_components(const std::vector<std::pair<T, T>> &a) {
    int n = a.size(), best = -1;
    UnionFind d(n);
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    std::ranges::sort(p, {}, [&](int i) { return a[i].first; });
    for (int i : p) {
        auto [l, r] = a[i];
        if (!(l < r))
            continue;
        if (best >= 0 && l < a[best].second)
            d.unite(i, best);
        if (best < 0 || a[best].second < r)
            best = i;
    }
    return d;
}
} // namespace cp
