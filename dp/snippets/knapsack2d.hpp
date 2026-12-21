#ifndef CP_DP_KNAPSACK2D_HPP
#define CP_DP_KNAPSACK2D_HPP
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// Two independent capacity bounds. Empty selection allowed.
template <class T> struct Knapsack2D {
    std::vector<std::vector<T>> f;
    Knapsack2D(int W, int H) : f(W + 1, std::vector<T>(H + 1)) {}
    void once(int w, int h, T v) {
        assert(w >= 0 && h >= 0);
        for (int i = int(f.size()) - 1; i >= w; --i)
            for (int j = int(f[i].size()) - 1; j >= h; --j)
                f[i][j] = std::max(f[i][j], f[i - w][j - h] + v);
    }
    void unlimited(int w, int h, T v) {
        assert(w >= 0 && h >= 0 && (w || h));
        for (int i = w; i < int(f.size()); ++i)
            for (int j = h; j < int(f[i].size()); ++j) f[i][j] = std::max(f[i][j], f[i - w][j - h] + v);
    }
};
} // namespace cp
#endif
