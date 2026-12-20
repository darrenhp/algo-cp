#ifndef CP_DP_LIS_HPP
#define CP_DP_LIS_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Indices of one longest strictly increasing (or nondecreasing) subsequence.
template <class Key>
std::vector<int> lis_indices_by(int n, Key &&key, bool strict = true) {
    std::vector<int> tail, prev(n, -1);
    for (int i = 0; i < n; ++i) {
        auto it = std::partition_point(tail.begin(), tail.end(), [&](int j) {
            return strict ? key(j) < key(i) : !(key(i) < key(j));
        });
        if (it != tail.begin()) prev[i] = it[-1];
        if (it == tail.end()) tail.push_back(i);
        else *it = i;
    }
    std::vector<int> ans;
    for (int i = tail.empty() ? -1 : tail.back(); i >= 0; i = prev[i])
        ans.push_back(i);
    std::reverse(ans.begin(), ans.end());
    return ans;
}

template <class T>
std::vector<int> lis_indices(const std::vector<T> &a, bool strict = true) {
    return lis_indices_by(a.size(), [&](int i) -> decltype(auto) { return a[i]; }, strict);
}
} // namespace cp
#endif
