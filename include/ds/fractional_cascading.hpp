#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {
// 分数级联归并树。只计数时不分配权值前缀和。
// cp::FractionalCascading<int> t({4, 1, 4});
// assert(t.count(0, 3, 4) == 2);
template <class T, class W = long long> class FractionalCascading {
    using Result = std::pair<int, W>;
    int n;
    std::vector<T> keys;
    std::vector<std::vector<int>> left;
    std::vector<std::vector<W>> pref;
    Result query(int d, int l, int r, int a, int b, int k) const {
        if (!k || b <= l || r <= a) return {};
        // 本节点前 k 项的统计量存于 l+k-1，k=0 无需占位。
        int i = l + k - 1;
        if (a <= l && r <= b) return {k, pref.empty() ? W{} : pref[d][i]};
        int m = (l + r) / 2, u = left[d][i];
        auto x = query(d + 1, l, m, a, b, u), y = query(d + 1, m, r, a, b, k - u);
        return {x.first + y.first, x.second + y.second};
    }
    Result read(int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= n);
        return query(0, 0, n, l, r, k);
    }

  public:
    explicit FractionalCascading(const std::vector<T> &a, const std::vector<W> &weights = {})
        : n(a.size()) {
        assert(weights.empty() || weights.size() == a.size());
        if (!n) return;
        int h = std::bit_width(unsigned(n - 1));
        left.assign(h, std::vector<int>(n));
        if (!weights.empty()) pref.assign(h + 1, std::vector<W>(n));
        std::vector<int> idx(n), tmp(n);
        std::ranges::iota(idx, 0);
        auto build = [&](auto &&self, int d, int l, int r) -> void {
            int m = (l + r) / 2;
            if (r - l > 1) {
                self(self, d + 1, l, m);
                self(self, d + 1, m, r);
                auto it = idx.begin();
                std::merge(it + l, it + m, it + m, it + r, tmp.begin() + l,
                           [&](int x, int y) { return a[x] < a[y]; });
                std::copy(tmp.begin() + l, tmp.begin() + r, it + l);
            }
            int c = 0;
            W sum{};
            for (int i = l; i < r; ++i) {
                if (r - l > 1) left[d][i] = (c += idx[i] < m);
                if (!pref.empty()) pref[d][i] = (sum += weights[idx[i]]);
            }
        };
        build(build, 0, 0, n);
        keys.reserve(n);
        for (int i : idx)
            keys.push_back(a[i]);
    }
    Result less(int l, int r, const T &x) const {
        return read(l, r, std::lower_bound(keys.begin(), keys.end(), x) - keys.begin());
    }
    Result leq(int l, int r, const T &x) const {
        return read(l, r, std::upper_bound(keys.begin(), keys.end(), x) - keys.begin());
    }
    int count(int l, int r, const T &x) const { return leq(l, r, x).first - less(l, r, x).first; }
};
}
