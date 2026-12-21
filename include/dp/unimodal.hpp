#ifndef CP_DP_UNIMODAL_HPP
#define CP_DP_UNIMODAL_HPP
#include <cassert>

// 离散单峰与相邻比较 · log n
// 整数函数严格下降后达到一段最低平台，再严格上升。
namespace cp {
template <class F>
long long argmin_unimodal(long long l, long long r, F f) {
    assert(l <= r);
    while (l < r) {
        long long m = l + (__int128(r) - l) / 2;
        if (f(m + 1) < f(m)) l = m + 1;
        else r = m;
    }
    return l;
}
}
#endif
