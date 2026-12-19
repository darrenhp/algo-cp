#pragma once
#include "minplus.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <map>
#include <utility>
#include <vector>

namespace cp {
// 0/1 knapsack for every capacity <= W. O(n log n + W * distinct weights).
template <class T>
std::vector<T> weight_knapsack(int W, const std::vector<std::pair<int,T>> &items) {
    std::map<int, std::vector<T>> groups;
    for (auto [w,v] : items) {
        assert(w > 0);
        if (w <= W && v > T{}) groups[w].push_back(v);
    }
    std::vector<T> f(W+1);
    for (auto &[w, values] : groups) {
        std::sort(values.begin(), values.end(), std::greater<>{});
        std::vector<T> gain{T{}};
        for (int i = 0; i < std::min(W/w, int(values.size())); ++i)
            gain.push_back(gain.back() + values[i]);
        for (int r = 0; r < w; ++r) {
            std::vector<T> a;
            for (int i = r; i <= W; i += w) a.push_back(f[i]);
            auto b = maxplus(a, gain);
            for (int i = 0; i < int(a.size()); ++i) f[r+i*w] = b[i];
        }
    }
    return f;
}
} // namespace cp
