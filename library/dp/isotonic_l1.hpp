#ifndef CP_DP_ISOTONIC_L1_HPP
#define CP_DP_ISOTONIC_L1_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <queue>
#include <vector>

namespace cp {
// A nondecreasing x minimizing the sum of absolute deviations from a.
template <class T>
std::vector<T> isotonic_l1(const std::vector<T> &a) {
    std::priority_queue<T> q;
    std::vector<T> x;
    for (const T &v : a) {
        q.push(v);
        q.push(v);
        q.pop();
        x.push_back(q.top());
    }
    for (int i = int(x.size()) - 2; i >= 0; --i) x[i] = std::min(x[i], x[i + 1]);
    return x;
}

// Nondecreasing fit minimizing sum below[i]*(a[i]-x[i])_+ + above[i]*(x[i]-a[i])_+.
// Positive integer rates. The heap stores breakpoint multiplicities, not individual units.
template <class T, class W>
std::vector<T> isotonic_asymmetric(const std::vector<T> &a, const std::vector<W> &below,
                                   const std::vector<W> &above) {
    assert(a.size() == below.size() && a.size() == above.size());
    std::priority_queue<std::pair<T, W>> heap;
    std::vector<T> x;
    x.reserve(a.size());
    for (int i = 0; i < int(a.size()); ++i) {
        assert(below[i] > 0 && above[i] > 0);
        W left = above[i];
        // Move at most above[i] units of larger breakpoints down to a[i].
        while (left && !heap.empty() && a[i] < heap.top().first) {
            auto p = heap.top();
            heap.pop();
            W take = std::min(left, p.second);
            left -= take;
            p.second -= take;
            if (p.second) heap.push(p);
        }
        // Keep the two masses separate so their sum need not fit W.
        if (left < above[i]) heap.emplace(a[i], above[i]-left);
        heap.emplace(a[i], below[i]);
        x.push_back(heap.top().first);
    }
    for (int i = int(x.size()) - 2; i >= 0; --i) x[i] = std::min(x[i], x[i + 1]);
    return x;
}

template <class T, class W>
std::vector<T> isotonic_l1(const std::vector<T> &a, const std::vector<W> &weight) {
    return isotonic_asymmetric(a, weight, weight);
}
} // namespace cp
#endif
