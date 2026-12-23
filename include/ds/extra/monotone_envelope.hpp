#pragma once
#include <algorithm>
#include <cassert>
#include <deque>
#include <numeric>
#include <functional>
// 单交点函数的双端下包络 · 插入均摊 O(log U)，查询 O(log n)
// 定义域 [l,r) 非空。新函数在右侧严格更优的部分为后缀时用 push_back，为前缀时用 push_front。要求该条件对每条已有函数成立，查询前至少插入一次。
namespace cp {
template <class F> class MonotoneEnvelope {
    using T = long long;
    struct Part {
        T l, r;
        F f;
    };
    std::deque<Part> d;
    T l, r;

  public:
    MonotoneEnvelope(T l, T r) : l(l), r(r) { assert(l < r); }
    void push_back(F f) {
        while (!d.empty() && f(d.back().l) < d.back().f(d.back().l))
            d.pop_back();
        T a = d.empty() ? l : d.back().l, b = d.empty() ? l : d.back().r;
        while (a < b) {
            T m = std::midpoint(a, b);
            if (f(m) < d.back().f(m))
                b = m;
            else
                a = m + 1;
        }
        if (!d.empty())
            d.back().r = a;
        if (a < r)
            d.push_back({a, r, std::move(f)});
    }
    void push_front(F f) {
        while (!d.empty() && f(d.front().r - 1) < d.front().f(d.front().r - 1))
            d.pop_front();
        T a = d.empty() ? r : d.front().l, b = d.empty() ? r : d.front().r;
        while (a < b) {
            T m = std::midpoint(a, b);
            if (f(m) < d.front().f(m))
                a = m + 1;
            else
                b = m;
        }
        if (!d.empty())
            d.front().l = a;
        if (l < a)
            d.push_front({l, a, std::move(f)});
    }
    auto query(T x) const {
        assert(l <= x && x < r && !d.empty());
        return std::ranges::lower_bound(d, x + 1, {}, &Part::r)->f(x);
    }
};
} // namespace cp
