#pragma once
#include "../comb/permutation_rank.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 分块求区间逆序对 · O(√n) 查询
// 参考并致谢 hitonanode/cplib-cpp/data_structure/static_range_inversion.hpp
// get(l,r) 查询 [l,r)，相等不计。预处理时间与空间均为 O(n√n)。
// cp::StaticRangeInversion<int> s({3, 1, 2, 2});
// assert(s.get(0, 4) == 3);
// 参考 https://stackoverflow.com/questions/21763392/counting-inversions-in-ranges
template <typename T> struct StaticRangeInversion {
    const int N;
    const int bs;
    const int nb_bc;
    std::vector<int> vals;
    std::vector<std::pair<int, int>> vals_sorted;
    std::vector<std::vector<int>> presuf;
    std::vector<int> sufG, preH;
    std::vector<std::vector<long long>> R;

    StaticRangeInversion(const std::vector<T> &sequence)
        : N(sequence.size()), bs(ceil(sqrt(std::max(N, 1)))), nb_bc((N + bs - 1) / bs) {
        std::vector<T> dict = sequence;
        std::sort(dict.begin(), dict.end());
        dict.erase(std::unique(dict.begin(), dict.end()), dict.end());
        const int D = dict.size();
        vals.reserve(N);
        vals_sorted.reserve(N);
        for (auto x : sequence) {
            vals.emplace_back(std::lower_bound(dict.begin(), dict.end(), x) - dict.begin());
            vals_sorted.emplace_back(vals.back(), int(vals.size()) - 1);
        }

        presuf.assign(nb_bc, std::vector<int>(N));
        sufG.resize(N);
        preH.resize(N);

        for (int ibc = 0; ibc < nb_bc; ibc++) {
            const int L = ibc * bs, R = std::min(L + bs, N);
            std::sort(vals_sorted.begin() + L, vals_sorted.begin() + R);
            std::vector<int> cnt(D + 1);
            for (int i = L; i < R; i++) {
                cnt[vals[i] + 1]++;
            }
            for (int i = 0; i < D; i++) {
                cnt[i + 1] += cnt[i];
            }
            for (int b = 0; b < ibc; b++) {
                for (int i = (b + 1) * bs - 1; i >= b * bs; i--) {
                    presuf[ibc][i] = presuf[ibc][i + 1] + cnt[vals[i]];
                }
            }
            for (int b = ibc + 1; b < bs; b++) {
                for (int i = b * bs; i < std::min((b + 1) * bs, N); i++) {
                    presuf[ibc][i] =
                        (i == b * bs ? 0 : presuf[ibc][i - 1]) + cnt.back() - cnt[vals[i] + 1];
                }
            }
            for (int i = L + 1; i < R; i++) {
                preH[i] = preH[i - 1] + std::count_if(vals.begin() + L, vals.begin() + i,
                                                      [&](int x) { return x > vals[i]; });
            }
            for (int i = R - 2; i >= L; i--) {
                sufG[i] = sufG[i + 1] + std::count_if(vals.begin() + i + 1, vals.begin() + R,
                                                      [&](int x) { return x < vals[i]; });
            }
        }

        R.resize(nb_bc, std::vector<long long>(nb_bc));
        for (int i = nb_bc - 1; i >= 0; i--) {
            R[i][i] = sufG[i * bs];
            for (int j = i + 1; j < nb_bc; j++) {
                R[i][j] = R[i][j - 1] + R[i + 1][j] - R[i + 1][j - 1] + presuf[j][i * bs];
            }
        }
    }
    long long get(int l, int r) const {
        assert(l >= 0 and l <= N and r >= 0 and r <= N and l <= r);
        if (l == r)
            return 0;
        const int lb = (l + bs - 1) / bs, rb = (r == N ? nb_bc : r / bs) - 1;
        long long ret = 0;
        if (l / bs == (r - 1) / bs) {
            const int b = l / bs;
            ret += preH[r - 1] - (l % bs ? preH[l - 1] : 0);
            int less_cnt = 0;
            for (int p = b * bs, q = std::min((b + 1) * bs, N); p < q; p++) {
                less_cnt += (vals_sorted[p].second >= l and vals_sorted[p].second < r);
                ret -= less_cnt * (vals_sorted[p].second < l);
            }
            return ret;
        }
        ret += R[lb][rb];
        if (bs * lb > l) {
            ret += sufG[l];
            for (int b = lb; b <= rb; b++) {
                ret += presuf[b][l];
            }
        }
        if (bs * (rb + 1) < r) {
            ret += preH[r - 1];
            for (int b = lb; b <= rb; b++) {
                ret += presuf[b][r - 1];
            }
        }
        int less_cnt = 0, j = (rb + 1) * bs;
        for (int p = std::max(0, (lb - 1) * bs), q = lb * bs; p < q; p++) {
            if (vals_sorted[p].second >= l) {
                while (j < std::min(N, (rb + 2) * bs) and
                       (vals_sorted[j].second >= r or vals_sorted[j].first < vals_sorted[p].first)) {
                    less_cnt += (vals_sorted[j].second < r);
                    j++;
                }
                ret += less_cnt;
            }
        }
        return ret;
    }
};

// 对相同的键按原位置编号，避免把相等元素计作逆序。
namespace detail {
template <class T> std::vector<int> inversion_order(const std::vector<T> &a) {
    std::vector<int> order(a.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j])
            return true;
        if (a[j] < a[i])
            return false;
        return i < j;
    });
    return order;
}
} // namespace detail
// 第 i 项为向左轮转 i 位后的逆序数，i ∈ [0,n)。O(n log n)。
template <class T> std::vector<long long> rotation_inversions(const std::vector<T> &a) {
    auto order = detail::inversion_order(a);
    int n = a.size();
    std::vector<int> rank(n), delta(n);
    for (int l = 0, r; l < n; l = r) {
        r = l + 1;
        while (r < n && !(a[order[l]] < a[order[r]]))
            ++r;
        for (int i = l; i < r; ++i) {
            rank[order[i]] = i;
            delta[order[i]] = n - r - l; // 首项移到末尾，增加严格大于它的项数，减去严格小于它的项数。
        }
    }
    long long inv = PermutationRank::inversions(rank);
    std::vector<long long> ans(n);
    for (int i = 0; i < n; ++i) {
        ans[i] = inv;
        inv += delta[i];
    }
    return ans;
}
// 将 a 变成 b 的最少相邻交换次数，重集不同返回 −1。O(n log n)。
template <class T> long long adjacent_swap_distance(const std::vector<T> &a, const std::vector<T> &b) {
    if (a.size() != b.size())
        return -1;
    auto x = detail::inversion_order(a), y = detail::inversion_order(b);
    std::vector<int> dest(a.size());
    for (int i = 0; i < int(a.size()); ++i) {
        if (a[x[i]] < b[y[i]] || b[y[i]] < a[x[i]])
            return -1;
        dest[x[i]] = y[i];
    }
    return PermutationRank::inversions(dest);
}
// 表项 [l][r] 为 0 基区间 [l,r) 的逆序数，含空区间。时间、空间 O(n²)。
template <class T> auto all_range_inversions(const std::vector<T> &a) {
    int n = a.size();
    std::vector ans(n + 1, std::vector<long long>(n + 1));
    for (int l = n - 1; l >= 0; --l) {
        int smaller = 0;
        for (int r = l + 1; r <= n; ++r) {
            smaller += a[r - 1] < a[l];
            ans[l][r] = ans[l + 1][r] + smaller;
        }
    }
    return ans;
}
} // namespace cp
