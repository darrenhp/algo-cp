#ifndef CP_DP_KNAPSACK_HPP
#define CP_DP_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <deque>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// Knapsack(W): capacity <= c. Knapsack(W, neg_inf): exact weight c.
// Reserve neg_inf strictly below every feasible value. Weights must be positive.
template <class T> struct Knapsack {
    std::vector<T> f;
    explicit Knapsack(int W) : f(W + 1) {}
    Knapsack(int W, T neg_inf) : f(W + 1, neg_inf), exact(true), none(neg_inf) { f[0] = T{}; }
    bool reachable(int c) const { return !exact || f[c] != none; }

    void once(int w, T v) { update(w, v, false); }
    void unlimited(int w, T v) { update(w, v, true); }

    void bounded(int w, T v, int count) {
        assert(w > 0 && count >= 0);
        int W = int(f.size()) - 1;
        if (!count || w > W) return;
        if (count == 1) return once(w, v);
        if (count >= W/w) return unlimited(w, v);
        // The transformed key can overflow even when every feasible value fits T.
        using Key = std::conditional_t<std::is_integral_v<T>, __int128, T>;
        for (int r = 0; r < w; ++r) {
            std::deque<std::pair<int,Key>> q;
            for (int i = r, k = 0; i <= W; i += w, ++k) {
                if (!q.empty() && q.front().first < k-count) q.pop_front();
                if (reachable(i)) {
                    Key x = Key(f[i]) - Key(k)*v;
                    while (!q.empty() && q.back().second <= x) q.pop_back();
                    q.emplace_back(k, x);
                }
                if (!q.empty()) f[i] = T(q.front().second + Key(k)*v);
            }
        }
    }
    // At most one item from the group. Descending weights preserve the old layer.
    void group(const std::vector<std::pair<int,T>> &items) {
        for (int i = int(f.size())-1; i > 0; --i)
            for (auto [w, v] : items) {
                assert(w > 0);
                if (i >= w && reachable(i-w)) f[i] = std::max(f[i], f[i-w]+v);
            }
    }
private:
    bool exact = false;
    T none{};
    void update(int w, T v, bool repeat) {
        assert(w > 0);
        int W = int(f.size()) - 1;
        for (int k = 0; k <= W-w; ++k) {
            int i = repeat ? w+k : W-k;
            if (reachable(i-w)) f[i] = std::max(f[i], f[i-w]+v);
        }
    }
};
} // namespace cp
#endif
#ifndef CP_DP_ROLLBACK_KNAPSACK_HPP
#define CP_DP_ROLLBACK_KNAPSACK_HPP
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
#endif
