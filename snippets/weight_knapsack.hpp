#ifndef CP_DP_SMAWK_HPP
#define CP_DP_SMAWK_HPP
#include <cassert>
#include <numeric>
#include <vector>

namespace cp {
// Every submatrix must have nondecreasing leftmost row minima.
// better(i,x,y) compares column x against y, always with x > y.
template <class Better>
std::vector<int> smawk_argmin(int n, int m, Better &&better) {
    assert(m > 0 || !n);
    using V = std::vector<int>;
    V ans(n), rows(n), cols(m);
    std::iota(rows.begin(), rows.end(), 0);
    std::iota(cols.begin(), cols.end(), 0);
    auto solve = [&](auto &self, const V &r, const V &c) -> void {
        if (r.empty()) return;
        V s, odd;
        for (int j : c) {
            while (!s.empty()) {
                int i = r[s.size() - 1];
                if (!better(i, j, s.back())) break;
                s.pop_back();
            }
            if (s.size() < r.size()) s.push_back(j);
        }
        for (int k = 1; k < int(r.size()); k += 2) odd.push_back(r[k]);
        self(self, odd, s);
        int p = 0;
        for (int k = 0; k < int(r.size()); k += 2) {
            int i = r[k], j = s[p];
            int stop = k + 1 < int(r.size()) ? ans[r[k + 1]] : s.back();
            while (s[p] != stop) {
                ++p;
                if (better(i, s[p], j)) j = s[p];
            }
            ans[i] = j;
        }
    };
    solve(solve, rows, cols);
    return ans;
}

template <class Cost>
std::vector<int> smawk(int n, int m, Cost &&cost) {
    return smawk_argmin(n, m, [&](int i, int x, int y) { return cost(i, x) < cost(i, y); });
}
} // namespace cp
#endif
#ifndef CP_DP_MINPLUS_HPP
#define CP_DP_MINPLUS_HPP
#include <functional>
#include <vector>

namespace cp {
// a arbitrary; b convex for less, concave for greater. Both finite.
// Optional arg[k] is the leftmost i attaining a[i] + b[k-i].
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
        if (x > k) return false; // right of the legal band
        if (k-y >= m) return true; // prefer larger columns left of the band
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
} // namespace cp
#endif
#ifndef CP_DP_WEIGHT_KNAPSACK_HPP
#define CP_DP_WEIGHT_KNAPSACK_HPP
#include <algorithm>
#include <cassert>
#include <functional>
#include <map>
#include <utility>
#include <vector>

namespace cp {
// 0/1 knapsack for every capacity <= W. O(n log n + W * distinct weights).
template <class T>
std::vector<T> weight_knapsack(int W, const std::vector<std::pair<int,T>> &items) {
    std::map<int, std::vector<T>> groups;
    for (auto [w,v] : items) {
        assert(w > 0);
        if (w <= W && v > T{}) groups[w].push_back(v);
    }
    std::vector<T> f(W+1);
    for (auto &[w, values] : groups) {
        std::sort(values.begin(), values.end(), std::greater<>{});
        std::vector<T> gain{T{}};
        for (int i = 0; i < std::min(W/w, int(values.size())); ++i)
            gain.push_back(gain.back() + values[i]);
        for (int r = 0; r < w; ++r) {
            std::vector<T> a;
            for (int i = r; i <= W; i += w) a.push_back(f[i]);
            auto b = maxplus(a, gain);
            for (int i = 0; i < int(a.size()); ++i) f[r+i*w] = b[i];
        }
    }
    return f;
}
} // namespace cp
#endif
