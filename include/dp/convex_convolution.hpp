#ifndef CP_DP_CONVEX_CONVOLUTION_HPP
#define CP_DP_CONVEX_CONVOLUTION_HPP
#include <vector>

// 凸序列 min-plus 卷积 · n+m
// 两份按用量计费的表均有非降差分。
namespace cp {
template <class T>
std::vector<T> convex_minplus(const std::vector<T> &a, const std::vector<T> &b,
                              std::vector<int> *arg = nullptr) {
    if (arg) arg->clear();
    if (a.empty() || b.empty()) return {};
    std::vector<T> c{a[0] + b[0]};
    if (arg) arg->push_back(0);
    int i = 0, j = 0, n = a.size(), m = b.size();
    while (i + 1 < n || j + 1 < m) {
        if (j + 1 == m || (i + 1 < n && a[i + 1] - a[i] < b[j + 1] - b[j]))
            ++i;
        else
            ++j;
        if (arg) arg->push_back(i);
        c.push_back(a[i] + b[j]);
    }
    return c;
}
}
#endif
