#ifndef CP_DP_UNIMODAL_HPP
#define CP_DP_UNIMODAL_HPP
#include <cassert>

namespace cp {
// Integer interval [l,r], strictly decreasing then flat then strictly increasing.
// Returns the leftmost minimizer.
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
} // namespace cp
#endif
