#pragma once
#include <algorithm>
#include <numeric>
#include <tuple>
#include <vector>
#include <cassert>
// 整数矩形上的多尺度束搜索 · 每层 O(B log B) 加 O(B) 次求值
// 横纵坐标范围分别是 [l,r)、[b,t)，均非空。B 为正。返回 {函数值,x,y}，可能错过全局最优。得分需支持全序。
namespace cp {
template <class F> auto beam_2d(long long l, long long r, long long b, long long t, int width, F f) {
    using T = long long;
    using Box = std::tuple<decltype(f(l, b)), T, T, T, T, T, T>;
    assert(l < r && b < t && width > 0);
    auto box = [&](T a, T b, T c, T d) {
        T x = std::midpoint(a, b - 1), y = std::midpoint(c, d - 1);
        return Box{f(x, y), x, y, a, b, c, d};
    };
    std::vector<Box> v{box(l, r, b, t)};
    auto best = v.front();
    for (;;) {
        std::vector<Box> w;
        bool done = true;
        for (auto [val, x, y, a, b, c, d] : v) {
            if (a == b - 1 && c == d - 1) {
                w.emplace_back(val, x, y, a, b, c, d);
                continue;
            }
            done = false;
            w.push_back(box(a, x + 1, c, y + 1));
            if (x + 1 < b)
                w.push_back(box(x + 1, b, c, y + 1));
            if (y + 1 < d)
                w.push_back(box(a, x + 1, y + 1, d));
            if (x + 1 < b && y + 1 < d)
                w.push_back(box(x + 1, b, y + 1, d));
        }
        if (done)
            break;
        std::ranges::sort(w);
        if (int(w.size()) > width)
            w.erase(w.begin() + width, w.end());
        best = std::min(best, w.front());
        v.swap(w);
    }
    return std::tuple{std::get<0>(best), std::get<1>(best), std::get<2>(best)};
}
} // namespace cp
