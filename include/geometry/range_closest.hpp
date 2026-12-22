#pragma once
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>
#include "point2d.hpp"

// 区间最近点对 · 预处理 O(n²)，查询 O(log n)
// 位置从 0 开始，查询 [l,r)，返回 {距离平方,左下标,右下标}，不足两点时下标为 −1。允许重合点。历史最坏 O(n²)，适合中等 n、大量询问。
namespace geo {
class RangeClosest {
    using D = Wide<long long>;
    struct Record {
        int end, i, j;
        D dist;
    };
    std::vector<std::vector<Record>> history;

  public:
    explicit RangeClosest(const std::vector<IPoint> &p) : history(p.size()) {
        for (int j = 1; j < int(p.size()); ++j) {
            D best = -1;
            int at = -1;
            for (int l = j - 1; l >= 0; --l) {
                D d = (p[l] - p[j]).norm2();
                if (best < 0 || d < best)
                    best = d, at = l;
                auto &v = history[l];
                if (v.empty() || best < v.back().dist)
                    v.push_back({j + 1, at, j, best});
            }
        }
    }
    std::tuple<D, int, int> query(int l, int r) const {
        assert(0 <= l && l <= r && r <= int(history.size()));
        if (r - l < 2)
            return {0, -1, -1};
        auto &v = history[l];
        auto it =
            std::upper_bound(v.begin(), v.end(), r, [](int x, const Record &y) { return x < y.end; });
        --it;
        return {it->dist, it->i, it->j};
    }
};
} // namespace geo
