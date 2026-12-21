#pragma once
// 分治求平面最近点对，O(n log n) 时间、O(n) 辅助空间。少于两点返回空，允许重复点。
#include "point2d.hpp"
#include <optional>
namespace geo {
template <class T> std::optional<std::pair<Point2d<T>, Point2d<T>>> closest_pair(Polygon<T> p) {
    if (p.size() < 2)
        return {};
    std::sort(p.begin(), p.end());
    auto ans = std::make_pair(p[0], p[1]);
    auto best = (p[0] - p[1]).norm2();
    Polygon<T> buf(p.size());
    auto square = [](T x) { return Wide<T>(x) * x; };
    // 进入递归时区间按 x 排序，返回时按 y 排序。必须在递归前保存分割线横坐标。
    auto solve = [&](auto &&self, int l, int r) -> void {
        if (r - l <= 1)
            return;
        int m = (l + r) / 2;
        T x = p[m].x;
        self(self, l, m);
        self(self, m, r);
        std::merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, buf.begin(),
                   [](auto a, auto b) { return a.y < b.y; });
        std::copy_n(buf.begin(), r - l, p.begin() + l);
        // 复用归并缓冲区存放分割线附近的点。已按 y 有序，纵向距离过大时即可停止回看。
        int k = 0;
        for (int i = l; i < r; ++i) {
            if (square(p[i].x - x) >= best)
                continue;
            for (int j = k - 1; j >= 0 && square(p[i].y - buf[j].y) < best; --j) {
                auto d = (p[i] - buf[j]).norm2();
                if (d < best) {
                    best = d;
                    ans = {p[i], buf[j]};
                }
            }
            buf[k++] = p[i];
        }
    };
    solve(solve, 0, p.size());
    return ans;
}
} // namespace geo
