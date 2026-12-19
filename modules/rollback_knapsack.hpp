#pragma once
#include "knapsack.hpp"
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// LIFO checkpoints. Copy a row only on the first update in a frame.
// For a time segment tree the history uses O(W log Q) space.
template <class T> class RollbackKnapsack {
    Knapsack<T> bag;
    std::vector<std::vector<T>> history;
    void save() {
        if (!history.empty() && history.back().empty()) history.back() = bag.f;
    }
public:
    explicit RollbackKnapsack(int W) : bag(W) {}
    RollbackKnapsack(int W, T neg_inf) : bag(W, neg_inf) {}
    const T &operator[](int c) const { return bag.f[c]; }
    bool reachable(int c) const { return bag.reachable(c); }
    int snapshot() {
        history.emplace_back();
        return int(history.size())-1;
    }
    // Restore and consume the checkpoint and any nested checkpoints.
    void rollback(int checkpoint) {
        assert(0 <= checkpoint && checkpoint < int(history.size()));
        while (int(history.size()) > checkpoint) {
            if (!history.back().empty()) bag.f.swap(history.back());
            history.pop_back();
        }
    }
    void once(int w, T v) { save(); bag.once(w,v); }
    void bounded(int w, T v, int k) { save(); bag.bounded(w,v,k); }
    void unlimited(int w, T v) { save(); bag.unlimited(w,v); }
    void group(const std::vector<std::pair<int,T>> &items) { save(); bag.group(items); }
};
} // namespace cp
