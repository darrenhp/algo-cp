#ifndef CP_DP_PERMANENT_HPP
#define CP_DP_PERMANENT_HPP
#include <cassert>
#include <cstdint>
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

// Ryser inclusion-exclusion in Gray order. O(n 2^n) time, O(n) extra space.
// T must support subtraction and hold all intermediate products and sums.
template <class T> T permanent_ryser(const std::vector<std::vector<T>> &a) {
    int n = a.size();
    assert(n < 64);
    for (const auto &row : a) assert(int(row.size()) == n);
    if (!n) return T(1);
    T result{};
    std::vector<T> row(n);
    for (std::uint64_t i = 1; i < (std::uint64_t(1) << n); ++i) {
        int j = __builtin_ctzll(i);
        bool add = ((i ^ (i >> 1)) >> j) & 1;
        T product = 1;
        for (int k = 0; k < n; ++k) {
            if (add)
                row[k] += a[k][j];
            else
                row[k] -= a[k][j];
            product *= row[k];
        }
        // The parity of the Gray mask flips on every step.
        if ((n ^ i) & 1)
            result -= product;
        else
            result += product;
    }
    return result;
}
} // namespace cp
#endif
