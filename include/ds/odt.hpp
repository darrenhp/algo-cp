#pragma once
#include <algorithm>
#include <cassert>
#include <concepts>
#include <iterator>
#include <map>
#include <utility>
#include <type_traits>

namespace cp {
// 珂朵莉树与区间集合。只记录值变化的左端点，赋值 O(log m + s)，s 为访问段数。
// IntervalMap<int> a(n,0) 维护 [0,n)。IntervalSet s 默认覆盖为空，可用负坐标。
template <class T> class IntervalMap {
    using I = long long;
    static constexpr bool binary = std::same_as<T, bool>;
    std::map<I, T> runs;
    I n;
    T background;
    struct Empty {};
    [[no_unique_address]] std::conditional_t<binary, I, Empty> covered{};
    auto split(I x) {
        auto it = runs.lower_bound(x);
        if (it != runs.end() && it->first == x)
            return it;
        return runs.emplace_hint(it, x, it == runs.begin() ? background : std::prev(it)->second);
    }
    void coalesce(auto it) {
        if (it->second == (it == runs.begin() ? background : std::prev(it)->second))
            runs.erase(it);
    }

  public:
    IntervalMap()
        requires binary
        : n(-1), background(false) {}
    IntervalMap(I length, T value) : n(length), background(value) {
        assert(n >= 0);
        if constexpr (binary) {
            background = false;
            if (value)
                insert(0, n);
        }
    }
    T get(I x) const {
        assert(n < 0 || (0 <= x && x < n));
        auto it = runs.upper_bound(x);
        return it == runs.begin() ? background : std::prev(it)->second;
    }
    // 将 [l,r) 赋成 value，自动合并两端相邻的同值段。
    void assign(I l, I r, T value) {
        assert(l <= r && (n < 0 || (0 <= l && r <= n)));
        if (l == r)
            return;
        auto end = split(r), begin = split(l);
        if constexpr (binary) {
            for (auto i = begin; i != end; ++i)
                if (i->second)
                    covered -= std::next(i)->first - i->first;
            if (value)
                covered += r - l;
        }
        runs.erase(std::next(begin), end);
        begin->second = value;
        coalesce(end);
        coalesce(begin);
    }
    // 从左到右访问 [l,r) 内的各段，回调 f(左端,右端,值)，遍历中不可修改结构。
    void visit(I l, I r, auto f) const {
        assert(l <= r && (n < 0 || (0 <= l && r <= n)));
        auto i = runs.upper_bound(l);
        while (l < r) {
            I end = i == runs.end() ? r : std::min(r, i->first);
            f(l, end, i == runs.begin() ? background : std::prev(i)->second);
            l = end;
            if (i != runs.end())
                ++i;
        }
    }
    // 以下仅供布尔集合。坐标、单段长度和覆盖总长度均须能用 long long 表示。
    void insert(I l, I r)
        requires binary
    {
        assign(l, r, true);
    }
    void erase(I l, I r)
        requires binary
    {
        assign(l, r, false);
    }
    I size() const
        requires binary
    {
        return covered;
    }
    bool contains(I x) const
        requires binary
    {
        return (n < 0 || (0 <= x && x < n)) && get(x);
    }
    // 包含 x 的极大覆盖段 [l,r)，未覆盖时返回 [x,x)。
    std::pair<I, I> interval(I x) const
        requires binary
    {
        auto i = runs.upper_bound(x);
        if (i == runs.begin() || !std::prev(i)->second)
            return {x, x};
        return {std::prev(i)->first, i->first};
    }
    I next_missing(I x = 0) const
        requires binary
    {
        return interval(x).second;
    }
    // 第一个不小于 x 的已覆盖整数，不存在时返回 {false,0}。
    std::pair<bool, I> next_present(I x) const
        requires binary
    {
        auto i = runs.upper_bound(x);
        if (i != runs.begin() && std::prev(i)->second)
            return {true, x};
        if (i == runs.end())
            return {false, 0};
        return {true, i->first};
    }
};
using IntervalSet = IntervalMap<bool>;
} // namespace cp
