#ifndef CP_DP_CONVEX_CONVOLUTION_HPP
#define CP_DP_CONVEX_CONVOLUTION_HPP
#include <vector>

namespace cp {
// Finite discrete convex sequences, indexed from zero.
template <class T>
std::vector<T> convex_minplus(const std::vector<T> &a, const std::vector<T> &b) {
    if (a.empty() || b.empty()) return {};
    std::vector<T> c{a[0] + b[0]};
    int i = 0, j = 0, n = a.size(), m = b.size();
    while (i + 1 < n || j + 1 < m) {
        if (j + 1 == m || (i + 1 < n && a[i + 1] - a[i] <= b[j + 1] - b[j])) ++i;
        else ++j;
        c.push_back(a[i] + b[j]);
    }
    return c;
}
} // namespace cp
#endif
