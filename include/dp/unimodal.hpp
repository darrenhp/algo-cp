#ifndef CP_DP_UNIMODAL_HPP
#define CP_DP_UNIMODAL_HPP
#include <cassert>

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
}
#endif
