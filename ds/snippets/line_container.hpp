#pragma once
#include <cassert>
#include <functional>
#include <iterator>
#include <set>

// CUT begin
namespace cp {

// 动态直线凸包 · 均摊 O(log n) · CP DS
// 先加线再查询。系数和横坐标为 long long，返回 __int128。支持任意顺序插入，不支持删除。
// cp::LineContainer h;
// h.add_line(1, 4);
// h.add_line(3, 0);
// h.add_line(1, 2);
// assert(h.get(-1) == -3 && h.get(4) == 6);
class LineContainer {
    using I = long long;
    using W = __int128;
    struct Line {
        I a, b;
        mutable W end;
        bool operator<(const Line &v) const { return a > v.a; }
        bool operator<(I x) const { return end < x; }
        friend bool operator<(I x, const Line &v) { return x < v.end; }
    };
    std::set<Line, std::less<>> h;
    using It = decltype(h)::iterator;
    // 斜率严格递减，返回左线不劣于右线的最后一个整数横坐标。
    static W cross(const Line &l, const Line &r) {
        W n = W(r.b) - l.b, d = W(l.a) - r.a;
        return n / d - (n % d < 0);
    }
    bool redundant(It it) const {
        auto r = std::next(it);
        if (it == h.begin() || r == h.end()) return false;
        return cross(*std::prev(it), *it) >= cross(*it, *r);
    }
    void refresh(It it) {
        auto r = std::next(it);
        it->end = r == h.end() ? W(1) << 100 : cross(*it, *r);
    }

  public:
    void add_line(I a, I b) {
        auto it = h.lower_bound(Line{a, b, 0});
        if (it != h.end() && it->a == a) {
            if (it->b <= b) return;
            h.erase(it);
        }
        it = h.insert({a, b, 0}).first;
        if (redundant(it)) {
            h.erase(it);
            return;
        }
        while (it != h.begin() && redundant(std::prev(it)))
            h.erase(std::prev(it));
        while (std::next(it) != h.end() && redundant(std::next(it)))
            h.erase(std::next(it));
        refresh(it);
        if (it != h.begin()) refresh(std::prev(it));
    }
    W get(I x) const {
        assert(!h.empty());
        auto it = h.lower_bound(x);
        return W(it->a) * x + it->b;
    }
};

} // namespace cp
