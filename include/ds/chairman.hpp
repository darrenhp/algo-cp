#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// 区间 [l,r) 从 0 开始，重复值分别计数，排名要求 0 ≤ k < r-l。
namespace cp {

// 主席树与区间第 k 小 · O(log σ) 查询 · CP DS
// k 从 0 开始，要求 0 ≤ k < r−l。count_less(l,r,x) 严格小于 x。
// cp::Chairman<int> s({4, 1, 4, 2});
// assert(s.kth(1, 4, 1) == 2 && s.count_less(0, 4, 4) == 2);
template <class T> class Chairman {
    struct Node {
        int left = 0, right = 0, count = 0;
    };
    std::vector<Node> t = {{}};
    std::vector<int> roots = {0};
    std::vector<T> vals;
    int insert(int old, int l, int r, int x) {
        int p = t.size();
        t.push_back(t[old]);
        ++t[p].count;
        if (r - l > 1) {
            int m = (l + r) / 2;
            if (x < m)
                t[p].left = insert(t[old].left, l, m, x);
            else
                t[p].right = insert(t[old].right, m, r, x);
        }
        return p;
    }
    int rank(const T &x) const {
        return std::lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }

  public:
    explicit Chairman(const std::vector<T> &a) : vals(a) {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
        for (auto &v : a)
            roots.push_back(insert(roots.back(), 0, vals.size(), rank(v)));
    }
    T kth(int l, int r, int k) const {
        assert(0 <= l && l <= r && r < int(roots.size()) && 0 <= k && k < r - l);
        int a = roots[l], b = roots[r], lo = 0, hi = vals.size();
        while (hi - lo > 1) {
            int m = (lo + hi) / 2, c = t[t[b].left].count - t[t[a].left].count;
            if (k < c) {
                hi = m;
                a = t[a].left;
                b = t[b].left;
            } else {
                lo = m;
                k -= c;
                a = t[a].right;
                b = t[b].right;
            }
        }
        return vals[lo];
    }
    int count_less(int l, int r, const T &x) const {
        assert(0 <= l && l <= r && r < int(roots.size()));
        int a = roots[l], b = roots[r], lo = 0, hi = vals.size(), q = rank(x), ans = 0;
        while (lo < q) {
            if (hi <= q) return ans + t[b].count - t[a].count;
            int m = (lo + hi) / 2;
            if (q <= m) {
                hi = m;
                a = t[a].left;
                b = t[b].left;
            } else {
                ans += t[t[b].left].count - t[t[a].left].count;
                lo = m;
                a = t[a].right;
                b = t[b].right;
            }
        }
        return ans;
    }
};

}
