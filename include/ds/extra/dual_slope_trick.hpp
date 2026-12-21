#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include "../slope_trick.hpp"

// 对偶 Slope Trick · 常数查询，平移 O((1+绝对位移) log n)
// 在凸共轭函数上执行斜率和位置的变换。原函数在 0 处取 0，其他位置为正无穷。
// slide_min(a,b) 的平移量取闭区间 [a,b]。哨兵与累计值要留足数值空间。
// 参考并致谢 hitonanode/cplib-cpp/other_algorithms/dual_slope_trick.hpp
namespace cp {
template <class T, T INF = std::numeric_limits<T>::max() / 2>
class DualSlopeTrick : private SlopeTrick<T, INF> {
  public:
    using Base = SlopeTrick<T, INF>;

    DualSlopeTrick() : Base() {}

    T get_at_zero() const { return -Base::get_min().min; }

    DualSlopeTrick &shift(int d) {
        while (d > 0)
            --d, Base::add_relu(-INF).add_const(-INF);
        while (d < 0)
            ++d, Base::add_irelu(INF).add_const(-INF);
        return *this;
    }

    DualSlopeTrick &add_linear(T a, T b) { return Base::translate(a).add_const(-b), *this; }

    DualSlopeTrick &add_linear_or_zero(T c, int a) {
        shift(-a);
        if (c > T())
            Base::move_right_curve(c);
        if (c < T())
            Base::move_left_curve(-c);
        return shift(a);
    }

    DualSlopeTrick &slide_min(int a, int b) {
        assert(a <= b);
        shift(a);
        for (int t = 0; t < b - a; ++t)
            Base::add_relu(T());
        return *this;
    }
};
} // namespace cp
