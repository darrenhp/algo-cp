#pragma once
#include "smawk.hpp"
#include <algorithm>
#include <array>
#include <functional>
#include <utility>
#include <vector>

// 单侧凸 min-plus 卷积 · n+m
// minplus 要求第二列 b 凸，maxplus 要求 b 凹，第一列 a 任意。arg 返回 a 的最优下标。
namespace cp {
template <class T, class Better>
std::vector<T> convex_convolve(const std::vector<T> &a, const std::vector<T> &b,
                       Better better, std::vector<int> *arg) {
    int n = a.size(), m = b.size();
    if (!n || !m) {
        if (arg) arg->clear();
        return {};
    }
    auto val = [&](int k, int i) { return a[i] + b[k-i]; };
    auto opt = smawk_argmin(n + m - 1, n, [&](int k, int x, int y) {
        if (x > k) return false;
        if (k-y >= m) return true;
        return better(val(k, x), val(k, y));
    });
    std::vector<T> c(n + m - 1);
    for (int k = 0; k < n + m - 1; ++k) c[k] = val(k, opt[k]);
    if (arg) arg->swap(opt);
    return c;
}

template <class T>
std::vector<T> minplus(const std::vector<T> &a, const std::vector<T> &b,
                       std::vector<int> *arg = nullptr) {
    return convex_convolve(a, b, std::less<>{}, arg);
}
template <class T>
std::vector<T> maxplus(const std::vector<T> &a, const std::vector<T> &b,
                       std::vector<int> *arg = nullptr) {
    return convex_convolve(a, b, std::greater<>{}, arg);
}


// 每组分别取 0、1、2 个的代价，可为负。下标从 0 开始，T 须能容纳差分与总和。
// 参考并致谢 maspypy/library/convex/minplus_convolution_of_triples.hpp。
template <class T = long long> class TripleMinPlus {
    std::vector<int> unit, pairs, single, split;
    std::vector<T> cost;

  public:
    // 所有 k 一起计算，时间 O(n log n)，空间 O(n)。
    explicit TripleMinPlus(const std::vector<std::array<T, 3>> &a) {
        T base{};
        std::vector<std::pair<T, int>> steps;
        auto first = [&](int i) { return a[i][1] - a[i][0]; };
        auto second = [&](int i) { return a[i][2] - a[i][1]; };
        auto both = [&](int i) { return a[i][2] - a[i][0]; };
        for (int i = 0; i < int(a.size()); ++i) {
            base += a[i][0];
            if (first(i) <= second(i)) {
                steps.emplace_back(first(i), i);
                steps.emplace_back(second(i), i);
            } else
                pairs.push_back(i);
        }
        // 边际代价递增的组可拆开排序，取前缀就是一条凸序列。
        std::ranges::sort(steps);
        std::vector<T> convex{base};
        for (auto [d, i] : steps) {
            unit.push_back(i);
            convex.push_back(convex.back() + d);
        }
        // 其余组若有两个单取，改为其中一组双取、另一组不取必有一种更优。
        // 偶数取最便宜的若干对。奇数可在前缀外加一个，或在多选一对后撤掉第二个。
        std::ranges::sort(pairs, {}, both);
        int m = pairs.size();
        std::vector<T> b(2 * m + 1);
        single.resize(m);
        for (int i = 0; i < m; ++i)
            b[2 * i + 2] = b[2 * i] + both(pairs[i]);
        for (int i = m - 1, j = m - 1; i >= 0; --i) {
            if (first(pairs[i]) < first(pairs[j]))
                j = i;
            b[2 * i + 1] = b[2 * i] + first(pairs[j]);
            single[i] = j;
        }
        for (int i = 0, j = 0; i < m; ++i) {
            if (second(pairs[i]) > second(pairs[j]))
                j = i;
            T alt = b[2 * i + 2] - second(pairs[j]);
            if (alt < b[2 * i + 1]) {
                b[2 * i + 1] = alt;
                single[i] = j;
            }
        }
        cost = minplus(b, convex, &split);
    }
    // 0≤k≤2n，O(1) 取最优值。
    T operator[](int k) const {
        assert(0 <= k && k < int(cost.size()));
        return cost[k];
    }
    // O(n) 还原一组最优取法，按输入顺序返回每组选取的数量。
    std::vector<int> restore(int k) const {
        assert(0 <= k && k < int(cost.size()));
        int t = split[k], p = t / 2;
        std::vector<int> ans(unit.size() / 2 + pairs.size());
        for (int i = 0; i < k - t; ++i)
            ++ans[unit[i]];
        int full = p + ((t & 1) && single[p] < p);
        for (int i = 0; i < full; ++i)
            ans[pairs[i]] = 2;
        if (t & 1)
            ans[pairs[single[p]]] = 1;
        return ans;
    }
};
}
