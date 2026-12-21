#ifndef CP_DP_DOMINO_HPP
#define CP_DP_DOMINO_HPP
#include <cassert>
#include <string>
#include <utility>
#include <vector>

namespace cp {
// '.' free, '#' blocked. Sweep the shorter dimension without copying the board.
template <class T> T domino_tilings(const std::vector<std::string> &grid) {
    if (grid.empty()) return T(1);
    int h = grid.size(), w = grid[0].size();
    for (const auto &row : grid) assert(int(row.size()) == w);
    if (!w) return T(1);
    const bool flip = w > h;
    if (flip) std::swap(w, h);
    assert(w < 31);
    auto open = [&](int r, int c) { return (flip ? grid[c][r] : grid[r][c]) != '#'; };
    std::vector<T> f(1 << w), g;
    f[0] = 1;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            g.assign(f.size(), T{});
            for (int s = 0; s < int(f.size()); ++s) {
                int t = s >> 1;
                if (!open(r, c)) {
                    if (!(s & 1)) g[t] += f[s];
                } else if (s & 1)
                    g[t] += f[s];
                else {
                    if (c + 1 < w && !(s & 2) && open(r, c + 1)) g[t | 1] += f[s];
                    if (r + 1 < h && open(r + 1, c)) g[t | (1 << (w - 1))] += f[s];
                }
            }
            f.swap(g);
        }
    return f[0];
}
} // namespace cp
#endif
