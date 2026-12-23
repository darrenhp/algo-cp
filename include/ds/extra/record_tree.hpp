#pragma once
#include "../monoid.hpp"
#include <vector>
// 区间前缀纪录的聚合 · 单点修改与查询 O(log² n)
// 下标 0 基，查询 [l,r)。相同最大值全部保留，按从左到右的顺序聚合。键为整数。
namespace cp {
template <class M, class K = long long> class RecordTree {
    using S = typename M::S;
    struct Node {
        K key = std::numeric_limits<K>::lowest();
        S all = M::e(), tail = M::e();
    };
    int n;
    std::vector<Node> t;
    S take(int i, K k) const {
        if (t[i].key < k)
            return M::e();
        if (i >= n)
            return t[i].all;
        if (t[2 * i].key < k)
            return take(2 * i + 1, k);
        return M::op(take(2 * i, k), t[i].tail);
    }
    void pull(int i) {
        auto &l = t[2 * i];
        auto &r = t[2 * i + 1];
        auto tail = take(2 * i + 1, l.key);
        t[i] = {std::max(l.key, r.key), M::op(l.all, tail), tail};
    }

  public:
    explicit RecordTree(const std::vector<std::pair<K, S>> &a) : n(1) {
        while (n < int(a.size()))
            n *= 2;
        t.resize(2 * n);
        for (int i = 0; i < int(a.size()); i++)
            t[n + i] = {a[i].first, a[i].second};
        for (int i = n - 1; i > 0; i--)
            pull(i);
    }
    void set(int i, K k, S v) {
        t[i += n] = {k, v};
        while (i >>= 1)
            pull(i);
    }
    S prod(int l, int r) const {
        S ans = M::e();
        K k = std::numeric_limits<K>::lowest();
        auto visit = [&](int i) {
            ans = M::op(ans, take(i, k));
            k = std::max(k, t[i].key);
        };
        std::vector<int> right;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1)
                visit(l++);
            if (r & 1)
                right.push_back(--r);
        }
        while (!right.empty()) {
            visit(right.back());
            right.pop_back();
        }
        return ans;
    }
};
} // namespace cp
