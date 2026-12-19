#ifndef CP_DP_PERMANENT_HPP
#define CP_DP_PERMANENT_HPP
#include <cassert>
#include <vector>

namespace cp {
// Permanent of a square matrix. A 0/1 matrix counts perfect matchings.
template <class T> T permanent(const std::vector<std::vector<T>> &a) {
    int n = a.size();
    assert(n < 31);
    for (const auto &r : a) assert(int(r.size()) == n);
    std::vector<T> f(1 << n);
    f[0] = 1;
    for (int s = 1; s < (1 << n); ++s) {
        int i = __builtin_popcount(s) - 1;
        for (int t = s; t; t &= t - 1) {
            int j = __builtin_ctz(t);
            f[s] += f[s ^ (1 << j)] * a[i][j];
        }
    }
    return f.back();
}
} // namespace cp
#endif
