#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <utility>

namespace cp {

// 斜率技巧 · O(log n) 加折点
// 参考并致谢 hitonanode/cplib-cpp/other_algorithms/slope_trick.hpp
// 初始函数恒为零。get_min 返回最小值 min 和最优闭区间 [lo,hi]。merge_destructive(g) 合并后将 g 重置为零函数。位移和累计代价须留出足够数值范围。
// cp::SlopeTrick<long long> s;
// s.add_abs(2);
// s.add_abs(7);
// auto q = s.get_min();
// assert(q.min == 5 && q.lo == 2 && q.hi == 7);
// 参考 https://maspypy.com/slope-trick-1-%E8%A7%A3%E8%AA%AC%E7%B7%A8
// 参考并致谢 https://ei1333.github.io/library/structure/others/slope-trick.cpp
template <class T, T INF = std::numeric_limits<T>::max() / 2> class SlopeTrick {
    T min_f;
    T displacement_l, displacement_r;
    std::priority_queue<T, std::vector<T>, std::less<T>> L;
    std::priority_queue<T, std::vector<T>, std::greater<T>> R;
    void push_r(const T &a) { R.push(a - displacement_r); }
    T top_r() const { return R.empty() ? INF : R.top() + displacement_r; }
    T pop_r() {
        auto ret = top_r();
        if (R.size()) R.pop();
        return ret;
    }
    void push_l(const T &a) { L.push(a + displacement_l); }
    T top_l() const { return L.empty() ? -INF : L.top() - displacement_l; }
    T pop_l() {
        auto ret = top_l();
        if (L.size()) L.pop();
        return ret;
    }

  public:
    // 复杂度 O(1)
    SlopeTrick() : min_f(0), displacement_l(0), displacement_r(0) {
        static_assert(INF > 0, "INF must be greater than 0");
    }
    inline int size_l() const noexcept { return L.size(); }
    inline int size_r() const noexcept { return R.size(); }

    // 复杂度 O(1)
    struct Minimum {
        T min, lo, hi;
    };
    Minimum get_min() const { return {min_f, top_l(), top_r()}; }

    // f(x) += b
    // 复杂度 O(1)
    SlopeTrick &add_const(const T &b) {
        min_f += b;
        return *this;
    }

    // 复杂度 O(log n)
    SlopeTrick &add_relu(const T &a) {
        min_f += std::max(T(0), top_l() - a);
        push_l(a);
        push_r(pop_l());
        return *this;
    }

    // 复杂度 O(log n)
    SlopeTrick &add_irelu(const T &a) {
        min_f += std::max(T(0), a - top_r());
        push_r(a);
        push_l(pop_r());
        return *this;
    }

    // 复杂度 O(log n)
    SlopeTrick &add_abs(const T &a) { return add_relu(a).add_irelu(a); }

    // 复杂度 O(1)
    SlopeTrick &move_left_curve(const T &w) {
        assert(w >= 0);
        displacement_l += w;
        return *this;
    }

    // 复杂度 O(1)
    SlopeTrick &move_right_curve(const T &w) {
        assert(w >= 0);
        displacement_r += w;
        return *this;
    }

    // 复杂度 O(1)
    SlopeTrick &translate(const T &dx) {
        displacement_l -= dx;
        displacement_r += dx;
        return *this;
    }

    // 取前缀最小值或后缀最小值。
    void clear_right() { R = {}; }
    void clear_left() { L = {}; }

    // 替换为 min f(y)，其中 x-b ≤ y ≤ x-a。
    void shift(T a, T b) {
        assert(a <= b);
        displacement_l -= a;
        displacement_r += b;
    }

    // 保留折点，复制两堆后求值，O(n log n)。
    T get(T x) const { return SlopeTrick(*this).get_destructive(x); }

    // 返回 f(x) 并移除全部折点，原函数不再可用。
    T get_destructive(const T &x) {
        T ret = get_min().min;
        while (L.size())
            ret += std::max(T(0), pop_l() - x);
        while (R.size())
            ret += std::max(T(0), x - pop_r());
        return ret;
    }

    // 将折点较少的一侧逐个并入较大侧，结果留在当前对象中。g 必须是另一个对象。
    SlopeTrick &merge_destructive(SlopeTrick<T, INF> &g) {
        assert(this != &g);
        if (size_l() + size_r() < g.size_l() + g.size_r()) {
            std::swap(min_f, g.min_f);
            std::swap(displacement_l, g.displacement_l);
            std::swap(displacement_r, g.displacement_r);
            std::swap(L, g.L);
            std::swap(R, g.R);
        }
        min_f += g.get_min().min;
        while (g.L.size())
            add_irelu(g.pop_l());
        while (g.R.size())
            add_relu(g.pop_r());
        g = SlopeTrick{};
        return *this;
    }
};

}
