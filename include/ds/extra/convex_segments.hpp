#pragma once
#include <vector>
#include <utility>
#include <algorithm>
#include <cassert>
// 有限定义域凸函数与最小加卷积 · 两函数运算 O(段数之和)
// 整数定义域为闭区间 [from,to]。构造时给左端点及其函数值，再按非降斜率 append(长度,斜率)。裁剪及加法的结果域须非空。中间乘加不能溢出。
namespace cp {
template <class T = long long> class ConvexSegments {
    using X = long long;
    struct Run {
        X len;
        T slope;
    };
    X l, r;
    T start;
    std::vector<Run> runs;

  public:
    ConvexSegments(X from, T value) : l(from), r(from), start(value) {}
    auto domain() const { return std::pair{l, r}; }
    void append(X length, T slope) {
        assert(length >= 0);
        if (!length)
            return;
        assert(runs.empty() || runs.back().slope <= slope);
        if (!runs.empty() && runs.back().slope == slope)
            runs.back().len += length;
        else
            runs.push_back({length, slope});
        r += length;
    }
    T operator()(X x) const {
        assert(l <= x && x <= r);
        T ans = start;
        X left = x - l;
        for (auto [n, k] : runs) {
            X d = std::min(n, left);
            ans += k * d;
            left -= d;
            if (!left)
                break;
        }
        return ans;
    }
    void shift(X dx, T dy) {
        l += dx;
        r += dx;
        start += dy;
    }
    void add_linear(T a, T b) {
        start += a * l + b;
        for (auto &u : runs)
            u.slope += a;
    }
    ConvexSegments clip(X from, X to) const {
        assert(l <= from && from <= to && to <= r);
        ConvexSegments f(from, (*this)(from));
        X x = l;
        for (auto [n, k] : runs) {
            f.append(std::max<X>(0, std::min(to, x + n) - std::max(from, x)), k);
            x += n;
        }
        return f;
    }
    ConvexSegments convolve(const ConvexSegments &g) const {
        ConvexSegments f(l + g.l, start + g.start);
        auto i = runs.begin(), j = g.runs.begin();
        while (i != runs.end() || j != g.runs.end()) {
            auto u = j == g.runs.end() || (i != runs.end() && i->slope < j->slope) ? *i++ : *j++;
            f.append(u.len, u.slope);
        }
        return f;
    }
    ConvexSegments operator+(const ConvexSegments &g) const {
        X x = std::max(l, g.l), y = std::min(r, g.r);
        auto a = clip(x, y), b = g.clip(x, y);
        ConvexSegments f(x, a.start + b.start);
        int i = 0, j = 0;
        while (f.r < y) {
            auto &u = a.runs[i];
            auto &v = b.runs[j];
            X d = std::min(u.len, v.len);
            f.append(d, u.slope + v.slope);
            if (!(u.len -= d))
                i++;
            if (!(v.len -= d))
                j++;
        }
        return f;
    }
    // 前缀或后缀最小值，定义域不变。
    void clear_right() {
        for (auto &u : runs)
            u.slope = std::min(u.slope, T{});
    }
    void clear_left() {
        for (auto &u : runs)
            if (u.slope < T{}) {
                start += u.slope * u.len;
                u.slope = T{};
            }
    }
    void add_abs(X x, T weight = 1) {
        assert(weight >= 0);
        ConvexSegments g(l, weight * (x < l ? l - x : x - l));
        X m = std::clamp(x, l, r);
        g.append(m - l, -weight);
        g.append(r - m, weight);
        *this = *this + g;
    }
};
} // namespace cp
