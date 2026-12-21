#ifndef CP_DP_ALIENS_HPP
#define CP_DP_ALIENS_HPP
#include <cassert>
#include <utility>

// WQS 二分 · Aliens trick · T log P
// 恰好选 k 次引入了一维过大的计数。
// 整数罚值在闭区间 [lo,hi] 内搜索。
namespace cp {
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
    return std::make_pair(T(best.first - __int128(lo) * k), lo);
}

template <class Solve>
long long aliens(int k, long long lo, long long hi, Solve &&solve) {
    return aliens_search(k, lo, hi, solve).first;
}
}
#endif
