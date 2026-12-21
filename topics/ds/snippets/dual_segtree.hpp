#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 对偶线段树 · O(log n) · CP DS
// apply(l,r,f) 作用于 [l,r)。compose(f,g) 先 g 后 f，get 不改树。
// cp::DualSegTree<int, int, [](int f, int x) { return f < 0 ? x : f; },
//                 [](int f, int g) { return f < 0 ? g : f; },
//                 []() {
//                     return -1;
//                 }>
//     t({1, 2, 3});
// t.apply(0, 3, 7);
// t.apply(1, 2, 0);
// assert(t.get(1) == 0 && t.get(2) == 7);
template <class T, class F, auto mapping, auto compose, auto id> class DualSegTree {
    std::vector<T> a;
    std::vector<F> tags;
    int n;
    void push(int p) {
        for (int c : {2 * p, 2 * p + 1})
            tags[c] = compose(tags[p], tags[c]);
        tags[p] = id();
    }
    void update(int p, int l, int r, int x, int y, F f) {
        if (x <= l && r <= y) {
            tags[p] = compose(f, tags[p]);
            return;
        }
        push(p);
        int m = (l + r) / 2;
        if (x < m) update(2 * p, l, m, x, y, f);
        if (m < y) update(2 * p + 1, m, r, x, y, f);
    }

  public:
    explicit DualSegTree(const std::vector<T> &v) : a(v), tags(4 * v.size(), id()), n(v.size()) {}
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n);
        if (l < r) update(1, 0, n, l, r, f);
    }
    T get(int i) const {
        assert(0 <= i && i < n);
        int l = 0, r = n, p = 1;
        F f = id();
        while (r - l > 1) {
            f = compose(f, tags[p]);
            int m = (l + r) / 2;
            if (i < m) {
                r = m;
                p *= 2;
            } else {
                l = m;
                p = p * 2 + 1;
            }
        }
        return mapping(compose(f, tags[p]), a[i]);
    }
};

} // namespace cp
