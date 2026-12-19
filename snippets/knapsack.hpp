#pragma once
#include <algorithm>
#include <cassert>
#include <deque>
#include <utility>
#include <vector>

namespace cp {
// f[c] = max value at weight <= c. All intermediate values must fit T.
template <class T> struct Knapsack {
    std::vector<T> f;
    explicit Knapsack(int capacity) : f(capacity + 1) {}
    void once(int w, T v) {
        assert(w > 0);
        for (int i = int(f.size()) - 1; i >= w; --i)
            f[i] = std::max(f[i], f[i - w] + v);
    }
    void unlimited(int w, T v) {
        assert(w > 0);
        for (int i = w; i < int(f.size()); ++i)
            f[i] = std::max(f[i], f[i - w] + v);
    }
    void bounded(int w, T v, int count) {
        assert(w > 0 && count >= 0);
        for (int r = 0; r < std::min(w, int(f.size())); ++r) {
            std::deque<std::pair<int, T>> q;
            for (int i = r, k = 0; i < int(f.size()); i += w, ++k) {
                T x = f[i] - k * v;
                while (!q.empty() && q.front().first < k - count) q.pop_front();
                while (!q.empty() && q.back().second <= x) q.pop_back();
                q.emplace_back(k, x);
                f[i] = q.front().second + k * v;
            }
        }
    }
    // Choose at most one item from this group.
    void group(const std::vector<std::pair<int, T>> &items) {
        auto old = f;
        for (auto [w, v] : items) {
            assert(w > 0);
            for (int i = w; i < int(f.size()); ++i)
                f[i] = std::max(f[i], old[i - w] + v);
        }
    }
};
} // namespace cp
