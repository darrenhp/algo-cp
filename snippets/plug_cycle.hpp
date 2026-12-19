#ifndef CP_DP_PLUG_CYCLE_HPP
#define CP_DP_PLUG_CYCLE_HPP
#include <cassert>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace cp {
// Undirected Hamiltonian cycles on the '.' cells of a rectangular grid.
// Each slot stores its partner + 1. Slot w is the horizontal frontier edge.
template <class T> T grid_cycles(const std::vector<std::string> &a) {
    using Mask = std::uint64_t;
    if (a.empty()) return T{};
    int h = a.size(), w = a[0].size(), last = -1;
    assert(w <= 14);
    for (int i = 0; i < h * w; ++i)
        if (a[i / w][i % w] == '.') last = i;
    if (last < 0) return T{};
    auto mate = [](Mask s, int i) { return int((s >> (4 * i)) & 15) - 1; };
    auto clear = [](Mask s, int i) { return s & ~(Mask(15) << (4 * i)); };
    auto pair = [](Mask s, int i, int j) {
        return s | (Mask(j + 1) << (4 * i)) | (Mask(i + 1) << (4 * j));
    };
    std::unordered_map<Mask, T> f{{0, T(1)}}, g;
    for (int i = 0; i <= last; ++i) {
        int r = i / w, c = i % w;
        bool right = c + 1 < w && a[r][c + 1] == '.';
        bool down = r + 1 < h && a[r + 1][c] == '.';
        g.clear();
        for (auto [s, ways] : f) {
            int x = mate(s, c), y = mate(s, w);
            Mask t = clear(clear(s, c), w);
            if (a[r][c] != '.') {
                if (s == t) g[t] += ways;
            } else if (x < 0 && y < 0) {
                if (right && down) g[pair(t, c, w)] += ways;
            } else if (x < 0 || y < 0) {
                int z = x < 0 ? y : x;
                t = clear(t, z);
                if (right) g[pair(t, z, w)] += ways;
                if (down) g[pair(t, z, c)] += ways;
            } else if (x == w) {
                if (i == last && t == 0) g[0] += ways;
            } else
                g[pair(clear(clear(t, x), y), x, y)] += ways;
        }
        f.swap(g);
    }
    return f[0];
}
} // namespace cp
#endif
