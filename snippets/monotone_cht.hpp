#pragma once
#include <cassert>
#include <deque>
#include <limits>

// CUT begin
namespace cp {

// 单调斜率凸包 · 插入均摊 O(1) · CP DS
// 斜率非增，至少插入一条线再查。get 二分 O(log n)，pop_min 均摊 O(1) 并丢弃旧候选，之后两种查询都不得小于最近一次 pop_min 的横坐标。
// cp::MonotoneCHT h;
// h.add_line(3, 0);
// h.add_line(1, 4);
// assert(h.get(5) == 9 && h.pop_min(1) == 3 && h.pop_min(3) == 7);
class MonotoneCHT {
    using I = long long;
    using W = __int128;
    struct Line {
        I a, b;
        W at(I x) const { return W(a) * x + b; }
    };
    std::deque<Line> h;
    I last = std::numeric_limits<I>::lowest();
    static W end(Line l, Line r) {
        W n = W(r.b) - l.b, d = W(l.a) - r.a;
        return n / d - (n % d < 0);
    }

  public:
    void add_line(I a, I b) {
        assert(h.empty() || a <= h.back().a);
        if (!h.empty() && a == h.back().a) {
            if (h.back().b <= b) return;
            h.pop_back();
        }
        Line v{a, b};
        while (h.size() > 1 && end(h[h.size() - 2], h.back()) >= end(h.back(), v))
            h.pop_back();
        h.push_back(v);
    }
    W get(I x) const {
        assert(!h.empty() && x >= last);
        int l = 0, r = int(h.size()) - 1;
        while (l < r) {
            int m = (l + r) / 2;
            if (h[m].at(x) <= h[m + 1].at(x))
                r = m;
            else
                l = m + 1;
        }
        return h[l].at(x);
    }
    W pop_min(I x) {
        assert(!h.empty() && x >= last);
        last = x;
        while (h.size() > 1 && h[0].at(x) >= h[1].at(x))
            h.pop_front();
        return h.front().at(x);
    }
};

} // namespace cp
