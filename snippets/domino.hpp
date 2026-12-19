#ifndef CP_DP_DOMINO_HPP
#define CP_DP_DOMINO_HPP
#include <cassert>
#include <string>
#include <vector>

namespace cp {
// '.' free, '#' blocked. Supply the narrow dimension as the width.
template <class T> T domino_tilings(const std::vector<std::string> &grid) {
    if (grid.empty()) return T(1);
    int h = grid.size(), w = grid[0].size();
    assert(0 < w && w < 31);
    std::vector<T> f(1 << w), g;
    f[0] = 1;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            g.assign(f.size(), T{});
            for (int s = 0; s < int(f.size()); ++s) {
                int t = s >> 1;
                if (grid[r][c] == '#') {
                    if (!(s & 1)) g[t] += f[s];
                } else if (s & 1)
                    g[t] += f[s];
                else {
                    if (c + 1 < w && !(s & 2)) g[t | 1] += f[s];
                    if (r + 1 < h) g[t | (1 << (w - 1))] += f[s];
                }
            }
            f.swap(g);
        }
    return f[0];
}
} // namespace cp
#endif
