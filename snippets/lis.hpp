#ifndef CP_DP_LIS_HPP
#define CP_DP_LIS_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Indices of one longest strictly increasing (or nondecreasing) subsequence.
template <class T>
std::vector<int> lis_indices(const std::vector<T> &a, bool strict = true) {
    std::vector<int> tail, prev(a.size(), -1);
    for (int i = 0; i < int(a.size()); ++i) {
        auto it = std::partition_point(tail.begin(), tail.end(), [&](int j) {
            return strict ? a[j] < a[i] : !(a[i] < a[j]);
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
} // namespace cp
#endif
