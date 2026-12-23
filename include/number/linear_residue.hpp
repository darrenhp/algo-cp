#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
#include "floor_sum.hpp"

// 线性模函数的最值与首次命中 · 单次 O(log² m)
// m 为正 int。first(l,r) 把整数区间 [l,r) 映射到模环，无解返回 −1。min、max 在非空横坐标 [l,r) 返回最早的 {x,值}，允许负坐标。
namespace cp {
class LinearResidue {
    using I = long long;
    using Wide = __int128;
    int m;
    I a, b;
    I norm(Wide x) const { return (x % m + m) % m; }
    I count(I n, I shift, I width) const {
        return I(floor_sum(n, m, a, shift) - floor_sum(n, m, a, shift - width));
    }
    std::pair<I, int> extreme(I l, I r, bool high) const {
        assert(l < r);
        I n = std::min<Wide>(Wide(r) - l, m);
        I offset = norm(Wide(a) * l + b);
        LinearResidue g(high ? -a : a, high ? m - 1 - offset : offset, m);
        I lo = 0, hi = m - 1;
        while (lo < hi) {
            I mid = (lo + hi) / 2;
            if (g.count(n, g.b, mid + 1))
                hi = mid;
            else
                lo = mid + 1;
        }
        return {l + g.first(lo, lo + 1), int(high ? m - 1 - lo : lo)};
    }

  public:
    LinearResidue(I a, I b, int mod) : m(mod) {
        assert(m > 0);
        this->a = norm(a);
        this->b = norm(b);
    }
    int first(I l, I r) const {
        if (l >= r)
            return -1;
        if (Wide(r) - l >= m)
            return 0;
        I shift = norm(Wide(b) - l), lo = 0, hi = m;
        while (lo < hi) {
            I mid = (lo + hi) / 2;
            if (count(mid + 1, shift, r - l))
                hi = mid;
            else
                lo = mid + 1;
        }
        return lo == m ? -1 : int(lo);
    }
    std::pair<I, int> min(I l, I r) const { return extreme(l, r, false); }
    std::pair<I, int> max(I l, I r) const { return extreme(l, r, true); }
    // 严格刷新前缀最值的下标等差段。每段生成 first+i*step，0≤i<count，含 x=0。
    struct Run { int first, step, count; };
    std::vector<Run> records(bool maximum = false) const {
        LinearResidue delta(maximum ? -a : a, 0, m);
        I y = maximum ? m - 1 - b : b, x = 0;
        std::vector<Run> out{{0, 1, 1}};
        while (y) {
            // 从当前余数 y 首次下降 d，所有同样的跳跃可重复到余数不足 d。
            int step = delta.first(-y, 0);
            if (step < 0) break;
            I d = m - norm(delta.a * step), times = y / d;
            out.push_back({int(x + step), step, int(times)});
            x += step * times;
            y %= d;
        }
        return out;
    }
};
} // namespace cp
