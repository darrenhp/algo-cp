#ifndef CP_DP_PLUG_CYCLE_HPP
#define CP_DP_PLUG_CYCLE_HPP
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace cp {
namespace detail {
// Count undirected Hamiltonian cycles, or paths with two prescribed ends.
// Each live plug stores its mate + 1. A self-pair is attached to a path endpoint.
template <class T>
T grid_plugs(const std::vector<std::string> &a, bool path, std::pair<int, int> start,
             std::pair<int, int> goal) {
    using Mask = std::uint64_t;
    if (a.empty()) return T{};
    int h = a.size(), w = a[0].size();
    for (const auto &row : a) assert(int(row.size()) == w);
    bool flip = w > h;
    if (flip) std::swap(w, h);
    assert(w <= 14);
    auto open = [&](int r, int c) { return (flip ? a[c][r] : a[r][c]) == '.'; };
    auto pos = [&](std::pair<int, int> p) {
        if (flip) std::swap(p.first, p.second);
        int r = p.first, c = p.second;
        return r >= 0 && r < h && c >= 0 && c < w && open(r, c) ? r * w + c : -1;
    };
    int first = path ? pos(start) : -1, last = path ? pos(goal) : -1;
    if (path && (first < 0 || last < 0)) return T{};
    int finish = -1, count = 0, balance = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if (open(r, c)) {
                finish = r * w + c;
                ++count;
                balance += ((r + c) & 1) ? -1 : 1;
            }
    if (path && first == last) return T(count == 1);
    auto color = [&](int p) { return ((p / w + p % w) & 1) ? -1 : 1; };
    if (2 * balance != (path ? color(first) + color(last) : 0)) return T{};
    auto mate = [](Mask s, int i) { return int((s >> (4 * i)) & 15) - 1; };
    auto clear = [](Mask s, int i) { return s & ~(Mask(15) << (4 * i)); };
    auto pair = [](Mask s, int i, int j) {
        return s | (Mask(j + 1) << (4 * i)) | (Mask(i + 1) << (4 * j));
    };
    std::unordered_map<Mask, T> f{{0, T(1)}}, g;
    for (int i = 0; i <= finish && !f.empty(); ++i) {
        int r = i / w, c = i % w;
        bool right = c + 1 < w && open(r, c + 1), down = r + 1 < h && open(r + 1, c);
        bool end = i == first || i == last;
        g.clear();
        for (const auto &entry : f) {
            Mask s = entry.first, t = clear(clear(s, c), w);
            const T &ways = entry.second;
            int x = mate(s, c), y = mate(s, w);
            auto extend = [&](int p) {
                if (right) g[pair(t, p < 0 ? w : p, w)] += ways;
                if (down) g[pair(t, p < 0 ? c : p, c)] += ways;
            };
            if (!open(r, c)) {
                if (s == t) g[t] += ways;
            } else if (x < 0 && y < 0) {
                if (end)
                    extend(-1);
                else if (right && down)
                    g[pair(t, c, w)] += ways;
            } else if (x < 0 || y < 0) {
                int z = x < 0 ? y : x;
                bool attached = z == c || z == w;
                t = clear(t, z);
                if (!end)
                    extend(attached ? -1 : z);
                else if (!attached)
                    g[pair(t, z, z)] += ways;
                else if (i == finish && t == 0)
                    g[0] += ways;
            } else if (!end) {
                if (x == w || (x == c && y == w)) {
                    // Completing a cycle is forbidden in path mode.
                    if ((x == w) != path && i == finish && t == 0) g[0] += ways;
                } else {
                    t = clear(clear(t, x), y);
                    g[pair(t, x == c ? y : x, y == w ? x : y)] += ways;
                }
            }
        }
        f.swap(g);
    }
    return finish < 0 ? T{} : f[0];
}
} // namespace detail

template <class T> T grid_cycles(const std::vector<std::string> &grid) {
    return detail::grid_plugs<T>(grid, false, {}, {});
}
// Endpoints are zero-based (row,column) in the original grid. Only '.' cells are visited.
template <class T>
T grid_hamilton_paths(const std::vector<std::string> &grid, std::pair<int, int> start,
                      std::pair<int, int> goal) {
    return detail::grid_plugs<T>(grid, true, start, goal);
}
} // namespace cp
#endif
