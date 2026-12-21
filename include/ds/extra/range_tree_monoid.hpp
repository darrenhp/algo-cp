#pragma once
#include <algorithm>
#include <cassert>
#include <ranges>
#include <utility>
#include <vector>
#include "../segtree.hpp"
#include "../monoid.hpp"

// 二维范围树与交换幺半群 · 更新与查询 O(log² n)
// 外层按横坐标建树，内层把纵坐标与横坐标共同排序。修改同一点会覆盖旧值。
// 需要离线登记坐标。范围 [xl,xr) × [yl,yr)，传原始坐标。
namespace cp {
// 离线登记所有可能更新的点。查询 [xl,xr) × [yl,yr)，M 为交换幺半群。
// 外层按横坐标建树，每个节点的内层树按 (y,x) 排列，重复坐标视为同一点。
template <class M, class C = int> class RangeTreeMonoid {
    using S = typename M::S;
    using P = std::pair<C, C>;
    int n = 1;
    std::vector<C> xs;
    std::vector<std::vector<P>> ys;
    std::vector<SegTree<M>> t;
    int rank(C x) const { return std::ranges::lower_bound(xs, x) - xs.begin(); }

  public:
    explicit RangeTreeMonoid(const std::vector<P> &pts) {
        for (auto [x, y] : pts)
            xs.push_back(x);
        std::ranges::sort(xs);
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        while (n < int(xs.size()))
            n *= 2;
        ys.resize(n * 2);
        t.reserve(n * 2);
        for (auto [x, y] : pts)
            for (int k = n + rank(x); k; k /= 2)
                ys[k].emplace_back(y, x);
        for (auto &v : ys) {
            std::ranges::sort(v);
            v.erase(std::unique(v.begin(), v.end()), v.end());
            t.emplace_back(int(v.size()));
        }
    }
    // 只可修改预先登记的 (x,y)，重复赋值覆盖旧值。
    void set(C x, C y, S value) {
        int pos = rank(x);
        assert(pos < int(xs.size()) && xs[pos] == x);
        for (int i = n + pos; i; i /= 2) {
            auto it = std::ranges::lower_bound(ys[i], P{y, x});
            assert(it != ys[i].end() && *it == P(y, x));
            t[i].set(it - ys[i].begin(), value);
        }
    }
    // 原始坐标 [xl,xr) × [yl,yr)，边界无需登记，空矩形返回单位元。
    S prod(C xl, C xr, C yl, C yr) const {
        assert(xl <= xr && yl <= yr);
        S ans = M::e();
        auto take = [&](int i) {
            auto idx = [&](C y) {
                return std::ranges::lower_bound(ys[i], y, {}, &P::first) - ys[i].begin();
            };
            ans = M::op(ans, t[i].prod(idx(yl), idx(yr)));
        };
        for (int l = n + rank(xl), r = n + rank(xr); l < r; l /= 2, r /= 2) {
            if (l & 1)
                take(l++);
            if (r & 1)
                take(--r);
        }
        return ans;
    }
};
} // namespace cp
