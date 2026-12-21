#ifndef CP_DP_LCS_DISTRIBUTION_HPP
#define CP_DP_LCS_DISTRIBUTION_HPP
#include <array>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {
// Number of length-n strings for each LCS length against pattern.
// The alphabet must consist of distinct bytes. A row is encoded by first differences.
template <class T>
std::vector<T> lcs_distribution(std::string_view pattern, std::string_view alphabet, int n) {
    int m = pattern.size(), sigma = alphabet.size();
    assert(m < 31 && n >= 0);
    std::array<unsigned, 256> mask{};
    for (int j = 0; j < m; ++j) mask[(unsigned char)pattern[j]] |= 1u << j;
    int size = 1 << m;
    std::vector<std::vector<int>> next(sigma, std::vector<int>(size));
    for (int c = 0; c < sigma; ++c)
        for (unsigned s = 0; s < unsigned(size); ++s) {
            unsigned x = s | mask[(unsigned char)alphabet[c]];
            next[c][s] = x & ~(x - (2 * s + 1));
        }
    std::vector<T> f(size), g, ans(m + 1);
    f[0] = 1;
    for (int i = 0; i < n; ++i) {
        g.assign(size, T{});
        for (const auto &to : next)
            for (int s = 0; s < size; ++s) g[to[s]] += f[s];
        f.swap(g);
    }
    for (int s = 0; s < size; ++s) ans[__builtin_popcount(s)] += f[s];
    return ans;
}
} // namespace cp
#endif
