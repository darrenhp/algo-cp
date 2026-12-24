#ifndef CP_DP_UNIMODAL_HPP
#define CP_DP_UNIMODAL_HPP
#include <cassert>
#include <cmath>
#include <concepts>
#include <numbers>
#include <utility>

// 离散单峰与相邻比较 · log n
// 整数函数严格下降后达到一段最低平台，再严格上升。
namespace cp {
// 整数闭区间 [from,to]，返回最左的最小值位置。
template <class F>
long long argmin_unimodal(long long from, long long to, F f) {
    assert(from <= to);
    while (from < to) {
        long long m = from + (__int128(to) - from) / 2;
        if (f(m + 1) < f(m)) from = m + 1;
        else to = m;
    }
    return from;
}

// 实数闭区间 [from,to] 上的单峰最小化，返回 {位置,函数值}。
// 参考并致谢 maspypy/library 的 golden_search。每轮复用一个旧采样，共调用 steps+2 次。
template <std::floating_point T, class F>
auto golden_search(T from, T to, F f, int steps = 64) {
    assert(from <= to && steps >= 0);
    constexpr T k = 1 / std::numbers::phi_v<T>;
    T l = std::lerp(from, to, 1 - k), r = std::lerp(from, to, k);
    auto a = f(l), b = f(r);
    for (int i = 0; i < steps; ++i) {
        if (b < a) {
            from = l;
            l = r;
            a = b;
            r = std::lerp(from, to, k);
            b = f(r);
        } else {
            to = r;
            r = l;
            b = a;
            l = std::lerp(from, to, 1 - k);
            a = f(l);
        }
    }
    return b < a ? std::pair{r, b} : std::pair{l, a};
}
}
#endif
