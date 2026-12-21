#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <utility>

namespace cp {

// 斜率技巧 · O(log n) 加折点
// 参考并致谢 hitonanode/cplib-cpp/other_algorithms/slope_trick.hpp
// 初始函数恒为零。get_min 返回 min、lo、hi。位移和累计代价须留出足够数值范围。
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
    void pushR(const T &a) { R.push(a - displacement_r); }
    T topR() const { return R.empty() ? INF : R.top() + displacement_r; }
    T popR() {
        auto ret = topR();
        if (R.size()) R.pop();
        return ret;
    }
    void pushL(const T &a) { L.push(a + displacement_l); }
    T topL() const { return L.empty() ? -INF : L.top() - displacement_l; }
    T popL() {
        auto ret = topL();
        if (L.size()) L.pop();
        return ret;
    }

  public:
    // 复杂度 O(1)
    SlopeTrick() : min_f(0), displacement_l(0), displacement_r(0) {
        static_assert(INF > 0, "INF must be greater than 0");
    }
    inline int sizeL() const noexcept { return L.size(); }
    inline int sizeR() const noexcept { return R.size(); }

    // 复杂度 O(1)
    using Q = struct {
        T min, lo, hi;
    };
    Q get_min() const { return {min_f, topL(), topR()}; }

    // f(x) += b
    // 复杂度 O(1)
    SlopeTrick &add_const(const T &b) {
        min_f += b;
        return *this;
    }

    // 复杂度 O(log n)
    SlopeTrick &add_relu(const T &a) {
        min_f += std::max(T(0), topL() - a);
        pushL(a);
        pushR(popL());
        return *this;
    }

    // 复杂度 O(log n)
    SlopeTrick &add_irelu(const T &a) {
        min_f += std::max(T(0), a - topR());
        pushR(a);
        pushL(popR());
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

    // return f(x), f destructive
    T get_destructive(const T &x) {
        T ret = get_min().min;
        while (L.size())
            ret += std::max(T(0), popL() - x);
        while (R.size())
            ret += std::max(T(0), x - popR());
        return ret;
    }

    SlopeTrick &merge_destructive(SlopeTrick<T, INF> &g) {
        if (sizeL() + sizeR() > g.sizeL() + g.sizeR()) {
            std::swap(min_f, g.min_f);
            std::swap(displacement_l, g.displacement_l);
            std::swap(displacement_r, g.displacement_r);
            std::swap(L, g.L);
            std::swap(R, g.R);
        }
        min_f += g.get_min().min;
        while (g.L.size())
            add_irelu(g.popL());
        while (g.R.size())
            add_relu(g.popR());
        return *this;
    }
};

}
