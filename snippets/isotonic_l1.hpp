#ifndef CP_DP_ISOTONIC_L1_HPP
#define CP_DP_ISOTONIC_L1_HPP
#include <algorithm>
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
} // namespace cp
#endif
