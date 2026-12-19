#pragma once
#include "fenwick_monoid.hpp"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 树套树与矩形点权和 · O(log² n) · hitonanode/cplib-cpp/segmenttree/rangetree_bit.hpp
// 先 add_point 登记所有更新坐标，再 build。sum(xl,xr,yl,yr) 两维均为左闭右开。
// cp::RangeTree<long long> t;
// t.add_point(1, 2);
// t.build();
// t.add(1, 2, 7);
// assert(t.sum(0, 2, 0, 3) == 7);
template <class S, void (*opadd)(S &, S), void (*opsub)(S &, S), S (*e)(), class Coordinate>
class rangetree_bit {
    using C = Coordinate;
    using Point = std::pair<C, C>;
    static S combine(S a, S b) {
        opadd(a, b);
        return a;
    }
    std::vector<Point> points;
    std::vector<C> xs;
    std::vector<std::vector<C>> ys;
    std::vector<FenwickMonoid<S, combine, e>> bits;
    bool ready = false;

    static int rank(const std::vector<C> &a, C x) {
        return std::lower_bound(a.begin(), a.end(), x) - a.begin();
    }
    S strip(C x, C yl, C yr) const {
        S res = e();
        detail::fenwick_down(rank(xs, x), [&](int i) {
            opadd(res, bits[i].prefix(rank(ys[i], yr)));
            opsub(res, bits[i].prefix(rank(ys[i], yl)));
        });
        return res;
    }

  public:
    rangetree_bit() = default;
    explicit rangetree_bit(const std::vector<Point> &input) : points(input) { build(); }
    void add_point(C x, C y) {
        points.emplace_back(x, y);
        ready = false;
    }
    // 重新建树只保留登记坐标，权值重置为单位元。
    void build() {
        std::sort(points.begin(), points.end());
        points.erase(std::unique(points.begin(), points.end()), points.end());
        xs.clear();
        for (auto [x, y] : points) {
            if (xs.empty() || xs.back() != x) xs.push_back(x);
        }
        ys.assign(xs.size(), {});
        // 按 y 递增分发，所有内层坐标表自动有序且去重。
        std::vector<std::pair<C, int>> order;
        order.reserve(points.size());
        for (auto [x, y] : points)
            order.emplace_back(y, rank(xs, x));
        std::sort(order.begin(), order.end());
        for (auto [y, p] : order)
            detail::fenwick_up(p, xs.size(), [&](int i) {
                if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
            });
        bits.clear();
        bits.reserve(xs.size());
        for (const auto &row : ys)
            bits.emplace_back(row.size());
        ready = true;
    }
    void add(C x, C y, S val) {
        assert(ready && std::binary_search(points.begin(), points.end(), Point{x, y}));
        detail::fenwick_up(rank(xs, x), xs.size(),
                           [&](int i) { bits[i].apply(rank(ys[i], y), val); });
    }
    S prefix(C x, C y) const {
        assert(ready);
        S result = e();
        detail::fenwick_down(rank(xs, x),
                             [&](int i) { opadd(result, bits[i].prefix(rank(ys[i], y))); });
        return result;
    }
    S sum(C xl, C xr, C yl, C yr) const {
        assert(ready && xl <= xr && yl <= yr);
        S result = strip(xr, yl, yr);
        opsub(result, strip(xl, yl, yr));
        return result;
    }
};

namespace detail {
template <class T> void range_add(T &a, T b) {
    a += b;
}
template <class T> void range_sub(T &a, T b) {
    a -= b;
}
template <class T> T range_zero() {
    return {};
}
} // namespace detail

template <class T = long long, class C = int>
using RangeTree =
    rangetree_bit<T, detail::range_add<T>, detail::range_sub<T>, detail::range_zero<T>, C>;
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

} // namespace cp
