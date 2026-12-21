#ifndef CP_DP_DIGIT_PERMUTATIONS_HPP
#define CP_DP_DIGIT_PERMUTATIONS_HPP
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

namespace cp {
// Count distinct permutations by remainder. Leading zero is forbidden.
template <class T> std::vector<T> digit_permutations(std::string s, int mod) {
    int n = s.size();
    assert(mod > 0 && n > 0 && n < 31);
    std::sort(s.begin(), s.end());
    std::vector<T> f(std::size_t(1 << n) * mod);
    f[0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        for (int j = 0; j < n; ++j) {
            if ((mask >> j) & 1) continue;
            if (!mask && s[j] == '0') continue;
            if (j && s[j] == s[j - 1] && !(mask & (1 << (j - 1)))) continue;
            auto p = std::size_t(mask) * mod;
            auto q = std::size_t(mask | (1 << j)) * mod;
            for (int r = 0; r < mod; ++r) f[q + (10LL * r + s[j] - '0') % mod] += f[p + r];
        }
    }
    return {f.end() - mod, f.end()};
}
} // namespace cp
#endif
