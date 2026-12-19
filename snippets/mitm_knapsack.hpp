#ifndef CP_DP_SPARSE_KNAPSACK_HPP
#define CP_DP_SPARSE_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 0/1 knapsack, weight <= capacity. Both weights and values of the retained
// states strictly increase. Each update is linear in the old frontier size.
// Optional traceback stores one signed predecessor index per retained state.
template <class W, class T> class SparseKnapsack {
    using State = std::pair<W, T>;
    W capacity;
    bool trace;
    std::vector<State> f{{W{}, T{}}};
    std::vector<std::vector<int>> from;

  public:
    explicit SparseKnapsack(W limit, bool record = false) : capacity(limit), trace(record) {
        assert(limit >= W{});
    }
    const std::vector<State> &states() const { return f; }
    int index(W limit) const {
        assert(W{} <= limit && limit <= capacity);
        return int(std::upper_bound(f.begin(), f.end(), limit,
                                    [](W x, const State &p) { return x < p.first; }) -
                   f.begin()) -
               1;
    }
    T best(W limit) const { return f[index(limit)].second; }
    void once(W w, T value) {
        assert(w >= W{});
        if (trace) from.emplace_back();
        std::vector<State> next;
        int n = f.size(), i = 0, j = 0;
        auto valid = [&]() { return j < n && w <= capacity - f[j].first; };
        while (i < n || valid()) {
            bool take = valid() && (i == n || f[j].first + w < f[i].first);
            State p = take ? State{f[j].first + w, f[j].second + value} : f[i];
            int parent = take ? ~j++ : i++;
            if (!next.empty()) {
                if (p.second <= next.back().second) continue;
                if (p.first == next.back().first) {
                    next.pop_back();
                    if (trace) from.back().pop_back();
                }
            }
            next.push_back(p);
            if (trace) from.back().push_back(parent);
        }
        f.swap(next);
    }
    // Item IDs are zero-based in insertion order.
    std::vector<int> chosen(W limit) const {
        assert(trace);
        int p = index(limit);
        std::vector<int> ids;
        for (int i = int(from.size()) - 1; i >= 0; --i) {
            int prev = from[i][p];
            if (prev < 0) ids.push_back(i);
            p = prev < 0 ? ~prev : prev;
        }
        std::reverse(ids.begin(), ids.end());
        return ids;
    }
};
} // namespace cp
#endif
#ifndef CP_DP_MITM_KNAPSACK_HPP
#define CP_DP_MITM_KNAPSACK_HPP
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
#endif
