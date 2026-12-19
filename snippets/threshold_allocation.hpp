#ifndef CP_DP_THRESHOLD_ALLOCATION_HPP
#define CP_DP_THRESHOLD_ALLOCATION_HPP
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// Select k units among sorted integer marginal costs delta(i,1..cap[i]).
// No access to delta(i,0). O(n log(max cap + 1) log(value range + 1)).
template <class Delta>
auto allocate_threshold(const std::vector<int> &cap, long long k, Delta &&delta) {
    using T = std::decay_t<decltype(delta(0,1))>;
    static_assert(std::is_integral_v<T> && std::is_signed_v<T>);
    int n = cap.size();
    std::vector<int> x(n);
    T lo{}, hi{};
    long long total = 0;
    for (int i = 0; i < n; ++i) if (cap[i]) {
        T a = delta(i,1), b = delta(i,cap[i]);
        if (!total || a < lo) lo = a;
        if (!total || b > hi) hi = b;
        total += cap[i];
    }
    assert(0 <= k && k <= total);
    auto count = [&](T p, bool equal) {
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            int l = 0, r = cap[i];
            while (l < r) {
                int m = r - (r-l)/2;
                T v = delta(i,m);
                if (v < p || (equal && v == p)) l = m;
                else r = m-1;
            }
            sum += x[i] = l;
        }
        return sum;
    };
    while (lo < hi) {
        T mid = T(lo + (__int128(hi)-lo)/2);
        if (count(mid,true) < k) lo = mid+1;
        else hi = mid;
    }
    k -= count(lo,false);
    auto ans = x;
    count(lo,true);
    for (int i = 0; i < n && k; ++i) {
        int add = k < x[i]-ans[i] ? int(k) : x[i]-ans[i];
        ans[i] += add;
        k -= add;
    }
    return ans;
}
} // namespace cp
#endif
