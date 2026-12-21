#pragma once
#include "sparse_knapsack.hpp"
#include <utility>
#include <vector>

namespace cp {
// 0/1 items (weight,value), empty choice allowed. O(2^ceil(n/2)) time and space.
// Merge the two halves' undominated frontiers in one two-pointer pass.
template <class W, class T>
T mitm_knapsack(W capacity, const std::vector<std::pair<W, T>> &items,
                std::vector<int> *chosen = nullptr) {
    SparseKnapsack<W, T> a(capacity, chosen != nullptr), b(capacity, chosen != nullptr);
    int n = items.size(), mid = n / 2;
    for (int i = 0; i < n; ++i) (i < mid ? a : b).once(items[i].first, items[i].second);
    const auto &right = b.states();
    int j = int(right.size()) - 1;
    T best{};
    W split{};
    for (auto [w, v] : a.states()) {
        while (right[j].first > capacity - w) --j;
        T candidate = v + right[j].second;
        if (w == W{} || best < candidate) best = candidate, split = w;
    }
    if (chosen) {
        *chosen = a.chosen(split);
        for (int i : b.chosen(capacity - split)) chosen->push_back(mid + i);
    }
    return best;
}
} // namespace cp
