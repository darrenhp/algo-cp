#ifndef CP_DP_SPARSE_KNAPSACK_HPP
#define CP_DP_SPARSE_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 稀疏背包与 Pareto 前沿 · Σ Sᵢ
// 容量很大，但有用的重量与收益组合较少。
namespace cp {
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
}
#endif
