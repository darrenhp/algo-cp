#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "incremental_rectangle_union.hpp"
#include "../rectangle_union.hpp"

namespace cp {
// 长方体 [xl,xr) × [yl,yr) × [zl,zr)。忽略零体积，坐标差、面积、体积均需在 T 范围内。
// 共用左下后角时 O(n log n)，一般情况 O(n² log n)。额外空间 O(n)。
template <class T = long long> class CuboidUnion {
    struct Box {
        T xl, xr, yl, yr, zl, zr;
    };
    std::vector<Box> boxes;
    bool common = true;

  public:
    void add(T xl, T xr, T yl, T yr, T zl, T zr) {
        assert(xl <= xr && yl <= yr && zl <= zr);
        if (xl == xr || yl == yr || zl == zr)
            return;
        if (!boxes.empty()) {
            const auto &b = boxes.front();
            common &= xl == b.xl && yl == b.yl && zl == b.zl;
        }
        boxes.push_back({xl, xr, yl, yr, zl, zr});
    }
    T solve() const {
        if (boxes.empty())
            return {};
        T volume{};
        if (common) {
            // 从上往下扫，截面中的矩形只增不删。
            auto a = boxes;
            std::ranges::sort(a, [](const Box &u, const Box &v) { return u.zr > v.zr; });
            IncrementalRectangleUnion<T> plane;
            T last = a.front().zr;
            for (auto b : a) {
                volume += (last - b.zr) * plane.area();
                plane.insert(b.xr - b.xl, b.yr - b.yl);
                last = b.zr;
            }
            return volume + (last - a.front().zl) * plane.area();
        }
        std::vector<T> z;
        for (auto b : boxes) {
            z.push_back(b.zl);
            z.push_back(b.zr);
        }
        std::ranges::sort(z);
        z.erase(std::unique(z.begin(), z.end()), z.end());
        for (int i = 1; i < int(z.size()); ++i) {
            AreaOfUnionOfRectangles<T> plane;
            for (auto b : boxes)
                if (b.zl <= z[i - 1] && z[i] <= b.zr)
                    plane.add_rectangle(b.xl, b.xr, b.yl, b.yr);
            volume += (z[i] - z[i - 1]) * plane.solve();
        }
        return volume;
    }
};
} // namespace cp
