#ifndef CP_DP_ALIENS_HPP
#define CP_DP_ALIENS_HPP
#include <cassert>
#include <utility>

namespace cp {
// F is integer discrete convex on consecutive counts, k feasible.
// solve(p) = {min_x F(x)+p*x, smallest minimizing x}.
// [lo,hi] contains a supporting penalty at k and solve(hi).second <= k.
template <class Solve>
auto aliens_search(int k, long long lo, long long hi, Solve &&solve) {
    assert(lo <= hi);
    auto best = solve(hi);
    assert(best.second <= k);
    while (lo < hi) {
        long long mid = lo + (__int128(hi) - lo) / 2;
        auto cur = solve(mid);
        if (cur.second <= k) hi = mid, best = cur;
        else lo = mid + 1;
    }
    using T = decltype(best.first - lo * k);
    return std::make_pair(T(best.first - __int128(lo) * k), lo); // {F(k), supporting penalty}
}

template <class Solve>
long long aliens(int k, long long lo, long long hi, Solve &&solve) {
    return aliens_search(k, lo, hi, solve).first;
}
} // namespace cp
#endif
