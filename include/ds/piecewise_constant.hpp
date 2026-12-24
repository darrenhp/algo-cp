#pragma once
#include "treap.hpp"
#include <array>
#include <limits>
#include <tuple>

namespace cp {
// 参考并致谢 maspypy/library/ds/piecewise_constant。自定义作用必须严格保序，composition(f,g) 先 g 后 f。
template <class T> struct RunAdd {
    using F = T;
    static F id() { return {}; }
    static F composition(F f, F g) { return f + g; }
    static T mapping(F f, T x) { return x + f; }
};

// 有限整数定义域 [l,r)，允许负坐标。存 m 个极大常值段，查询期望 O(log m)。
// 修改若消去 k 段，期望 O((k+1) log(m+1))。坐标、长度及标记运算不能溢出。
template <class T = long long, class Action = RunAdd<T>> class PiecewiseConstant {
    using I = long long;
    using Tag = typename Action::F;
    static constexpr I inf = std::numeric_limits<I>::max();
    struct Rule {
        // 窗口向右展开时，各段长度按斜率 a（取小）或 b（取大）变化。
        // 记录四类会消失的段的最短长度，依次为内部峰、内部谷、端点峰、端点谷。
        struct S {
            I len = 0;
            int a = 0, b = 0;
            T lo{}, hi{};
            std::array<I, 4> shortest{inf, inf, inf, inf};
            bool empty = true;
        };
        struct F {
            I low = 0, high = 0;
            Tag tag = Action::id();
        };
        static F id() { return {}; }
        static S e() { return {}; }
        static S op(S x, const S &y) {
            if (x.empty)
                return y;
            if (y.empty)
                return x;
            x.len += y.len;
            x.a += y.a;
            x.b += y.b;
            x.lo = std::min(x.lo, y.lo);
            x.hi = std::max(x.hi, y.hi);
            for (int i = 0; i < 4; ++i)
                x.shortest[i] = std::min(x.shortest[i], y.shortest[i]);
            return x;
        }
        static F composition(F f, F g) {
            return {f.low + g.low, f.high + g.high, Action::composition(f.tag, g.tag)};
        }
        static S mapping(F f, S x) {
            if (x.empty)
                return x;
            x.len += x.a * f.low + x.b * f.high;
            x.lo = Action::mapping(f.tag, x.lo);
            x.hi = Action::mapping(f.tag, x.hi);
            auto &d = x.shortest;
            if (d[0] != inf)
                d[0] += f.high - f.low;
            if (d[1] != inf)
                d[1] += f.low - f.high;
            if (d[2] != inf)
                d[2] -= f.low;
            if (d[3] != inf)
                d[3] -= f.high;
            return x;
        }
    };
    using S = typename Rule::S;
    ImplicitTreap<Rule> tree;
    I left, right;
    static S run(I n, T x) {
        S s;
        s.empty = false;
        s.len = n;
        s.lo = s.hi = x;
        return s;
    }
    void refresh(int i) {
        if (i < 0 || i >= size())
            return;
        auto s = tree.get(i);
        s = run(s.len, s.lo);
        // 相邻段间的边界只在右段更优时向左移动。左端固定，右端始终收缩。
        if (i) {
            T x = tree.get(i - 1).lo;
            s.a += s.lo < x;
            s.b += x < s.lo;
        }
        if (i + 1 < size()) {
            T x = tree.get(i + 1).lo;
            s.a -= x < s.lo;
            s.b -= s.lo < x;
        } else
            --s.a, --s.b;
        if (s.a < 0 && s.b >= 0)
            s.shortest[s.b ? 0 : 2] = s.len;
        if (s.b < 0 && s.a >= 0)
            s.shortest[s.a ? 1 : 3] = s.len;
        tree.set(i, s);
    }
    void fix(int i) {
        if (i > 0 && i < size()) {
            auto a = tree.get(i - 1), b = tree.get(i);
            if (a.lo == b.lo) {
                tree.erase(i);
                tree.set(i - 1, run(a.len + b.len, a.lo));
            }
        }
        refresh(i - 1);
        refresh(i);
    }
    int locate(I x) const {
        return tree.max_prefix([&](const S &s) { return s.len <= x - left; });
    }
    int split(I x) {
        int i = locate(x);
        I n = x - left - tree.prod(0, i).len;
        if (!n)
            return i;
        auto s = tree.get(i);
        tree.set(i, run(n, s.lo));
        tree.insert(i + 1, run(s.len - n, s.lo));
        return i + 1;
    }
    void slide(I a, I b, bool high) {
        assert(a <= b && b - a < right - left);
        I remaining = b - a;
        left -= a;
        right -= b;
        auto limit = [&](const S &s) { return std::min(s.shortest[high], s.shortest[2 + high]); };
        for (;;) {
            I d = std::min(remaining, limit(tree.all_prod()));
            if (d) {
                tree.apply(0, size(), {high ? 0 : d, high ? d : 0, Action::id()});
                remaining -= d;
            }
            if (limit(tree.all_prod()) > 0)
                return;
            int i = tree.max_prefix([&](const S &s) { return limit(s) > 0; });
            tree.erase(i);
            fix(i);
        }
    }

  public:
    PiecewiseConstant(I l, I r, T value) : left(l), right(r) {
        assert(l < r);
        tree.insert(0, run(r - l, value));
        refresh(0);
    }
    int size() const { return tree.size(); }
    std::pair<I, I> domain() const { return {left, right}; }
    T get(I x) const {
        assert(left <= x && x < right);
        return tree.get(locate(x)).lo;
    }
    // 区间 [l,r) 非空，返回 {最小值,最大值}。
    std::pair<T, T> minmax(I l, I r) const {
        assert(left <= l && l < r && r <= right);
        auto s = tree.prod(locate(l), locate(r - 1) + 1);
        return {s.lo, s.hi};
    }
    // 对 [l,r) 施加严格保序作用，默认加法。整段覆盖用 assign。
    void apply(I l, I r, Tag tag) {
        assert(left <= l && l <= r && r <= right);
        if (l == r)
            return;
        int i = split(l), j = split(r);
        tree.apply(i, j, {0, 0, tag});
        fix(j);
        fix(i);
    }
    void assign(I l, I r, T value) {
        assert(left <= l && l <= r && r <= right);
        if (l == r)
            return;
        int i = split(l), j = split(r);
        tree.erase(i + 1, j);
        tree.set(i, run(r - l, value));
        fix(i + 1);
        fix(i);
    }
    void shift(I delta) {
        left += delta;
        right += delta;
    }
    void extend_left(I l, T value) {
        assert(l <= left);
        if (l == left)
            return;
        tree.insert(0, run(left - l, value));
        left = l;
        fix(1);
    }
    // g(x) 取 f 在闭窗口 [x+from,x+to] 的最值。仅保留完整窗口，结果定义域须非空。
    void slide_min(I from, I to) { slide(from, to, false); }
    void slide_max(I from, I to) { slide(from, to, true); }
    // O(m) 顺序导出所有 {左端,右端,值}，每段左闭右开。
    std::vector<std::tuple<I, I, T>> runs() const {
        std::vector<std::tuple<I, I, T>> out;
        I l = left;
        out.reserve(size());
        tree.for_each([&](const S &s) {
            out.emplace_back(l, l + s.len, s.lo);
            l += s.len;
        });
        return out;
    }
};
} // namespace cp
