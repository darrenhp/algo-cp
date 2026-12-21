#ifndef CP_DP_ORDERED_MATCHING_HPP
#define CP_DP_ORDERED_MATCHING_HPP
#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>

namespace cp {
// Match every row to a distinct column in strictly increasing order.
// cost(i,j) uses zero-based indices. O(nm) time, O(n) rows plus O(log m) traceback stack.
// With columns, use divide-and-conquer traceback. The cost must be repeatable.
template <class T, class Cost>
std::optional<T> ordered_matching(int n, int m, Cost cost, std::vector<int> *columns = nullptr) {
    assert(n >= 0 && m >= 0);
    if (columns) columns->clear();
    if (n > m) return std::nullopt;
    if (!n) return T{};
    // f[i] is the optimum for the first i rows on this side of a column split.
    auto scan = [&](int a, int b, int l, int r, bool reverse) {
        std::vector<T> f(std::min(b - a, r - l) + 1);
        for (int j = 0; j < r - l; ++j) {
            for (int i = std::min(j, b - a - 1); i >= 0; --i) {
                T x = f[i] + cost(reverse ? b - 1 - i : a + i, reverse ? r - 1 - j : l + j);
                if (i == j || x < f[i + 1]) f[i + 1] = x;
            }
        }
        return f;
    };
    if (!columns) return scan(0, n, 0, m, false).back();
    auto solve = [&](auto &self, int a, int b, int l, int r) -> T {
        if (a == b) return T{};
        if (b - a == 1) {
            int pos = l;
            T best = cost(a, l);
            for (int j = l + 1; j < r; ++j) {
                T x = cost(a, j);
                if (x < best) best = x, pos = j;
            }
            columns->push_back(pos);
            return best;
        }
        int mid = l + (r - l) / 2;
        int split = a;
        {
            auto left = scan(a, b, l, mid, false), right = scan(a, b, mid, r, true);
            split = b - int(right.size()) + 1;
            for (int i = split + 1; i - a < int(left.size()); ++i)
                if (left[i - a] + right[b - i] < left[split - a] + right[b - split]) split = i;
        }
        T first = self(self, a, split, l, mid);
        return first + self(self, split, b, mid, r);
    };
    return solve(solve, 0, n, 0, m);
}
} // namespace cp
#endif
