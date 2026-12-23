#pragma once
#include <iterator>
#include "../segtree.hpp"
#include "../monoid.hpp"
#include <vector>
// 追加元素时的后缀最值与 MEX 变化 · 最值总计 O(n)，MEX 每次变化 O(log n)
// 每次 push(x,f) 对改变的 0 基左端点段调用 f(l,r,旧值,新值)，范围 [l,r)。空段 MEX 为 0，空段最值为单位元。构造 MEX 时给出最多追加次数。
namespace cp {
template <class M> class SuffixExtrema {
    using T = typename M::S;
    std::vector<std::pair<int, T>> s;
    int n = 0;

  public:
    template <class F> void push(T x, F change) {
        int r = n++;
        if (x != M::e())
            change(r, r + 1, M::e(), x);
        while (!s.empty() && M::op(s.back().second, x) == x) {
            auto [l, y] = s.back();
            s.pop_back();
            if (y != x)
                change(l, r, y, x);
            r = l;
        }
        s.emplace_back(r, x);
    }
    T get(int l) const {
        assert(0 <= l && l <= n);
        return l == n ? M::e()
                      : std::prev(std::upper_bound(s.begin(), s.end(), l, [](int i, const auto &p) {
                            return i < p.first;
                        }))->second;
    }
};
class SuffixMex {
    int n, i = 0;
    SegTree<MinMonoid<int>> last;

  public:
    explicit SuffixMex(int n) : n(n), last(std::vector<int>(n + 1, -1)) {}
    template <class F> void push(int x, F change) {
        assert(i < n);
        int end = ++i;
        if (x < 0 || x >= n)
            return;
        int start = last.get(x) + 1;
        if (x)
            end = last.prod(0, x) + 1;
        last.set(x, i - 1);
        while (start < end) {
            int y = last.max_right(0, [&](int v) { return v >= end - 1; });
            int l = std::max(start, last.get(y) + 1);
            change(l, end, x, y);
            end = l;
        }
    }
};
} // namespace cp
