

#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 通用前缀树状数组 · O(log n) · CP DS
// op 须结合且可交换，e 为单位元。apply 是合并，prefix(r) 查 [0,r)。max_right 要求谓词先真后假。
// cp::MonoidBIT<M> 使用可交换幺半群的 S、op、e。
// cp::FenwickMonoid<int, [](int a, int b) { return (a > b ? a : b); },
//                   []() {
//                       return 0;
//                   }>
//     t(5);
// t.apply(1, 4);
// t.apply(1, 2);
// assert(t.prefix(3) == 4 && t.max_right([](int x) { return x < 4; }) == 1);
namespace detail {
// 统一用 0-based 块编号，r 是前缀长度。
template <class Visit> void fenwick_up(int i, int n, Visit visit) {
    for (; i < n; i |= i + 1)
        visit(i);
}
template <class Visit> void fenwick_down(int r, Visit visit) {
    for (; r; r &= r - 1)
        visit(r - 1);
}
} // namespace detail

template <class T, auto op, auto e> class FenwickMonoid {
  protected:
    int n;
    std::vector<T> bit;

  public:
    explicit FenwickMonoid(int n) : n(n), bit(n + 1, e()) {}
    explicit FenwickMonoid(const std::vector<T> &a) : FenwickMonoid(int(a.size())) {
        for (int i = 1; i <= n; ++i) {
            bit[i] = op(bit[i], a[i - 1]);
            int p = i + (i & -i);
            if (p <= n) bit[p] = op(bit[p], bit[i]);
        }
    }
    int size() const { return n; }
    void reset() { std::fill(bit.begin(), bit.end(), e()); }
    void apply(int i, T v) {
        assert(0 <= i && i < n);
        detail::fenwick_up(i, n, [&](int j) { bit[j + 1] = op(bit[j + 1], v); });
    }
    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T ans = e();
        detail::fenwick_down(r, [&](int j) { ans = op(ans, bit[j + 1]); });
        return ans;
    }
    template <class Pred> int max_right(Pred f) const {
        int p = 0;
        T x = e();
        assert(f(x));
        for (int d = std::bit_floor(unsigned(n)); d; d >>= 1) {
            if (p + d <= n) {
                T y = op(x, bit[p + d]);
                if (f(y)) {
                    x = y;
                    p += d;
                }
            }
        }
        return p;
    }
};

template <class M> using MonoidBIT = FenwickMonoid<typename M::S, M::op, M::e>;

// 树状数组与前缀二分 · O(log n) · CP DS
// 下标和 k 从 0 开始，sum(l,r) 查 [l,r)。kth 要求频数非负，越界返回 n。
// cp::Fenwick<long long> f(4);
// f.add(0, 2);
// f.add(3, 1);
// assert(f.sum(0) == 0 && f.sum(0, 1) == 2);
// assert(f.kth(0) == 0 && f.kth(2) == 3 && f.kth(3) == 4);
namespace detail {
template <class T> T fenwick_add(T a, const T &b) {
    a += b;
    return a;
}
template <class T> T fenwick_zero() {
    return T{};
}
} // namespace detail

template <class T>
struct Fenwick : FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>> {
    using Base = FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>>;
    using Base::Base;
    using Base::bit;
    using Base::n;
    void add(int i, T x) { this->apply(i, x); }
    T sum(int r) const { return this->prefix(r); }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
    int kth(T k) const {
        if (k < T{}) return n;
        return this->max_right([&](const T &x) { return x <= k; });
    }
};

template <class T> Fenwick(const std::vector<T> &) -> Fenwick<T>;

} // namespace cp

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
