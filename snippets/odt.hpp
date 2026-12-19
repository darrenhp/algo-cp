#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <map>

// CUT begin
namespace cp {

// 珂朵莉树与区间赋值 · O(log n + s) · CP DS
// 构造长度为正，使用 [l,r)。s 为访问段数。visit 的回调中不可修改结构。
// cp::IntervalMap<int> t(5, 0);
// t.assign(1, 4, 3);
// int s = 0;
// t.visit(0, 5, [&](int l, int r, int v) { s += (r - l) * v; });
// assert(s == 9 && t.get(4) == 0);
template <class T> class IntervalMap {
    int n;
    std::map<int, T> runs;
    auto split(int p) {
        if (p == n) return runs.end();
        auto it = std::prev(runs.upper_bound(p));
        return runs.emplace(p, it->second).first;
    }
    void coalesce(int p) {
        auto it = runs.find(p);
        if (it != runs.end() && it != runs.begin() && it->second == std::prev(it)->second)
            runs.erase(it);
    }

  public:
    IntervalMap(int n, T value) : n(n), runs{{0, value}} { assert(n > 0); }
    void assign(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        auto end = split(r);
        runs.erase(runs.lower_bound(l), end);
        runs.emplace(l, x);
        coalesce(l);
        coalesce(r);
    }
    T get(int p) const {
        assert(0 <= p && p < n);
        return std::prev(runs.upper_bound(p))->second;
    }
    template <class F> void visit(int l, int r, F f) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        auto it = std::prev(runs.upper_bound(l));
        while (l < r) {
            auto next = std::next(it);
            int e = next == runs.end() ? r : std::min(r, next->first);
            f(l, e, it->second);
            l = e;
            it = next;
        }
    }
};

} // namespace cp
