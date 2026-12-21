#ifndef CP_DP_OFFLINE_CHT_HPP
#define CP_DP_OFFLINE_CHT_HPP
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
// Fixed slopes, query coordinates and half-open ranges. Change only intercepts.
// O((n+q) log(n+q)) construction, space and worst-case time per batch.
// Slopes/intercepts are signed 64-bit. Cross products must fit signed __int128.
class OfflineCHT {
    using V = std::vector<long long>;
    struct Bucket {
        std::vector<int> lines, queries;
    };
    V m, x;
    std::vector<Bucket> tree;

  public:
    enum Mode { QueryRanges, LineRanges };
    // QueryRanges: one range of line IDs per query. LineRanges: vice versa.
    OfflineCHT(V slopes, V points, Mode mode, const std::vector<std::pair<int, int>> &ranges)
        : m(std::move(slopes)), x(std::move(points)) {
        int n = mode == QueryRanges ? m.size() : x.size();
        tree.resize(2 * n);
        auto index = [&](const V &v, bool lines, auto member) {
            std::vector<int> order(v.size());
            std::iota(order.begin(), order.end(), 0);
            std::stable_sort(order.begin(), order.end(),
                             [&](int a, int b) { return lines ? v[a] > v[b] : v[a] < v[b]; });
            for (int i : order) {
                auto add = [&](int p) { (tree[p].*member).push_back(i); };
                if (lines == (mode == QueryRanges)) {
                    for (int p = i + n; p; p /= 2) add(p);
                } else {
                    assert(ranges.size() == v.size());
                    auto [l, r] = ranges[i];
                    assert(0 <= l && l <= r && r <= n);
                    for (l += n, r += n; l < r; l /= 2, r /= 2) {
                        if (l & 1) add(l++);
                        if (r & 1) add(--r);
                    }
                }
            }
        };
        index(m, true, &Bucket::lines);
        index(x, false, &Bucket::queries);
    }

    // Ignore lines with id < first. Return -1 for an empty set.
    // Ties prefer greater slope, then smaller id.
    std::vector<int> argmin(const V &b, int first = 0) const {
        assert(b.size() >= m.size());
        using W = __int128;
        std::vector<int> ans(x.size(), -1), h;
        for (const auto &node : tree) {
            if (node.lines.empty() || node.queries.empty()) continue;
            h.clear();
            for (int i : node.lines) {
                if (i < first) continue;
                if (!h.empty() && m[h.back()] == m[i]) {
                    if (b[h.back()] <= b[i]) continue;
                    h.pop_back();
                }
                while (h.size() >= 2) {
                    int a = h[h.size() - 2], c = h.back();
                    if ((W(b[c]) - b[a]) * (W(m[c]) - m[i]) < (W(b[i]) - b[c]) * (W(m[a]) - m[c])) break;
                    h.pop_back();
                }
                h.push_back(i);
            }
            if (h.empty()) continue;
            int p = 0;
            for (int q : node.queries) {
                auto eval = [&](int i) { return W(m[i]) * x[q] + b[i]; };
                while (p + 1 < int(h.size()) && eval(h[p + 1]) < eval(h[p])) ++p;
                int i = h[p], j = ans[q];
                if (j < 0 || eval(i) < eval(j) ||
                    (eval(i) == eval(j) && (m[i] > m[j] || (m[i] == m[j] && i < j))))
                    ans[q] = i;
            }
        }
        return ans;
    }
};
} // namespace cp
#endif
#ifndef CP_DP_MAX_LENGTH_PARTITION_HPP
#define CP_DP_MAX_LENGTH_PARTITION_HPP
#include <cassert>
#include <vector>
namespace cp {
// Minimize sum(length * maximum) for exactly k nonempty segments.
// O(kn log n) time, O(n log n) space (+ O(kn) for cuts).
// Products, intercepts and costs must fit long long.
inline long long max_length_partition(const std::vector<long long> &a, int k,
                                      std::vector<int> *cuts = nullptr) {
    int n = a.size();
    assert(1 <= k && k <= n);
    std::vector<long long> dp(n + 1), m(n), x(n), b(n);
    std::vector<std::pair<int, int>> left(n), right(n);
    std::vector<int> stack;
    long long high = a[0];
    for (int p = 0; p < n; ++p) {
        high = std::max(high, a[p]);
        dp[p + 1] = high * (p + 1);
        m[p] = -p;
        x[p] = p + 1;
        // p is the rightmost maximum of [j,r] iff j in left[p], r in right[p].
        while (!stack.empty() && a[stack.back()] <= a[p]) {
            right[stack.back()].second = p;
            stack.pop_back();
        }
        left[p] = {stack.empty() ? 0 : stack.back() + 1, p + 1};
        right[p] = {p, n};
        stack.push_back(p);
    }
    if (cuts) cuts->assign(k + 1, 0), (*cuts)[k] = n;
    if (k == 1) return dp[n];
    OfflineCHT inner(m, a, OfflineCHT::QueryRanges, left), outer(a, x, OfflineCHT::LineRanges, right);
    std::vector<std::vector<int>> parent(cuts ? k + 1 : 0);
    for (int t = 2; t <= k; ++t) {
        auto j = inner.argmin(dp, t - 1);
        for (int p = t - 1; p < n; ++p) b[p] = dp[j[p]] - a[p] * j[p];
        auto best = outer.argmin(b, t - 1);
        if (cuts) parent[t].resize(n + 1);
        for (int i = t; i <= n; ++i) {
            int p = best[i - 1];
            dp[i] = b[p] + i * a[p];
            if (cuts) parent[t][i] = j[p];
        }
    }
    if (cuts)
        for (int t = k; t >= 2; --t) (*cuts)[t - 1] = parent[t][(*cuts)[t]];
    return dp[n];
}
} // namespace cp
#endif
