#ifndef CP_DP_PALINDROME_PATHS_HPP
#define CP_DP_PALINDROME_PATHS_HPP
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

namespace cp {
// Count palindromic paths from top-left to bottom-right, moving down/right.
// All cells are characters. O((h+w)*h*h) time, O(h*h) space.
template <class T> T palindrome_paths(const std::vector<std::string> &a) {
    if (a.empty() || a[0].empty()) return T{};
    int h = a.size(), w = a[0].size(), d = h + w - 2;
    if (a[0][0] != a.back().back()) return T{};
    using Row = std::vector<T>;
    std::vector<Row> f(h, Row(h)), g;
    f[0][h - 1] = 1;
    for (int t = 1; t <= d / 2; ++t) {
        g.assign(h, Row(h));
        for (int i = std::max(0, t - w + 1); i <= std::min(h - 1, t); ++i)
            for (int j = std::max(i, d - t - w + 1); j <= std::min(h - 1, d - t); ++j) {
                if (a[i][t - i] != a[j][d - t - j]) continue;
                for (int p = i; p >= std::max(0, i - 1); --p)
                    for (int q = j; q <= std::min(h - 1, j + 1); ++q) g[i][j] += f[p][q];
            }
        f.swap(g);
    }
    T ans{};
    for (int i = 0; i < h; ++i) {
        ans += f[i][i];
        if (d % 2 && i + 1 < h) ans += f[i][i + 1];
    }
    return ans;
}
} // namespace cp
#endif
