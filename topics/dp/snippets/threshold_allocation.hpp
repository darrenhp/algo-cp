#ifndef CP_DP_THRESHOLD_ALLOCATION_HPP
#define CP_DP_THRESHOLD_ALLOCATION_HPP
#include <algorithm>
#include <cassert>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
template <class Pred> int allocation_prefix(int cap, Pred take) {
    int l = 0, r = cap;
    while (l < r) {
        int m = r - (r - l) / 2;
        if (take(m))
            l = m;
        else
            r = m - 1;
    }
    return l;
}

// Select k units among sorted integer marginal costs delta(i,1..cap[i]).
// No access to delta(i,0). O(n log(max cap + 1) log(value range + 1)).
template <class Delta> auto allocate_threshold(const std::vector<int> &cap, long long k, Delta &&delta) {
    using T = std::decay_t<decltype(delta(0, 1))>;
    static_assert(std::is_integral_v<T> && std::is_signed_v<T>);
    int n = cap.size();
    std::vector<int> x(n);
    T lo{}, hi{};
    long long total = 0;
    for (int i = 0; i < n; ++i)
        if (cap[i]) {
            T a = delta(i, 1), b = delta(i, cap[i]);
            if (!total || a < lo) lo = a;
            if (!total || b > hi) hi = b;
            total += cap[i];
        }
    assert(0 <= k && k <= total);
    auto count = [&](T p, bool equal) {
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += x[i] = allocation_prefix(cap[i], [&](int m) {
                T v = delta(i, m);
                return v < p || (equal && v == p);
            });
        }
        return sum;
    };
    while (lo < hi) {
        T mid = T(lo + (__int128(hi) - lo) / 2);
        if (count(mid, true) < k)
            lo = mid + 1;
        else
            hi = mid;
    }
    k -= count(lo, false);
    auto ans = x;
    count(lo, true);
    for (int i = 0; i < n && k; ++i) {
        int add = k < x[i] - ans[i] ? int(k) : x[i] - ans[i];
        ans[i] += add;
        k -= add;
    }
    return ans;
}

// Minimum units reaching target, or nullopt. gain(i,t) is cumulative, starts
// at zero, and has nonnegative, nonincreasing integer differences. The common
// type must hold each individual gain and target, but not their sum.
template <class Target, class Gain>
std::optional<std::vector<int>> allocate_at_least(const std::vector<int> &cap, Target goal, Gain &&gain) {
    using T = std::common_type_t<Target, decltype(gain(0, 0))>;
    T target = goal;
    static_assert(std::is_integral_v<T> && std::is_signed_v<T>);
    int n = cap.size();
    std::vector<int> x(n);
    if (target <= 0) return x;
    T lo = 0, hi = 0;
    for (int i = 0; i < n; ++i)
        if (cap[i]) hi = std::max<T>(hi, gain(i, 1));

    auto count = [&](int i, T price, bool equal) {
        return allocation_prefix(cap[i], [&](int t) {
            T v = gain(i, t) - gain(i, t - 1);
            return v > price || (equal && v == price);
        });
    };
    auto enough = [&](T price) {
        T need = target;
        for (int i = 0; i < n; ++i) {
            need -= gain(i, count(i, price, true));
            if (need <= 0) return true;
        }
        return false;
    };
    // The last feasible price is the value of the final unit selected.
    while (lo < hi) {
        T mid = hi - (hi - lo) / 2;
        if (enough(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    if (!lo) return std::nullopt;
    for (int i = 0; i < n; ++i) {
        x[i] = count(i, lo, false);
        target -= gain(i, x[i]);
    }
    T left = 1 + (target - 1) / lo;
    for (int i = 0; i < n && left; ++i) {
        int add = std::min<long long>(left, count(i, lo, true) - x[i]);
        x[i] += add;
        left -= add;
    }
    return x;
}
} // namespace cp
#endif
