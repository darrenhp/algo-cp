#ifndef CP_DP_ORDERED_MATCHING_HPP
#define CP_DP_ORDERED_MATCHING_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 不交叉匹配与空座位 · n²
// 把所有人搬到不同空位，移动代价是距离之和。
// 行、列下标均从 0 开始，返回 {是否可行, 最小费用}，n > m 时不可行。
namespace cp {
template <class T, class Cost>
std::pair<bool, T> ordered_matching(int n, int m, Cost cost, std::vector<int> *columns = nullptr) {
    assert(n >= 0 && m >= 0);
    if (columns) columns->clear();
    if (n > m) return {false, T{}};
    if (!n) return {true, T{}};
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
    if (!columns) return {true, scan(0, n, 0, m, false).back()};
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
    return {true, solve(solve, 0, n, 0, m)};
}
}
#endif
