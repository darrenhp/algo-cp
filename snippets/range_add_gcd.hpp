#pragma once
#include <cassert>
#include <numeric>
#include <vector>

// CUT begin
namespace cp {

// 差分树同时维护和与最大公约数，区间加与区间 GCD 均 O(log n)。
// cp::RangeAddGCD t({6,9,15});
// t.add(1,3,3);
// assert(t.gcd(0,3)==6);
class RangeAddGCD {
    using I = long long;
    struct Node {
        I sum = 0, g = 0;
    };
    int n;
    std::vector<Node> t;
    static Node join(Node a, Node b) { return {a.sum + b.sum, std::gcd(a.g, b.g)}; }
    void update(int i, I d) {
        i += n;
        I x = t[i].sum + d;
        t[i] = {x, x};
        while (i >>= 1) t[i] = join(t[i * 2], t[i * 2 + 1]);
    }
    Node prod(int l, int r) const {
        Node s;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) s = join(s, t[l++]);
            if (r & 1) s = join(s, t[--r]);
        }
        return s;
    }

  public:
    explicit RangeAddGCD(const std::vector<I> &a) : n(a.size()), t(2 * n) {
        for (int i = 0; i < n; i++) {
            I d = a[i] - (i ? a[i - 1] : 0);
            t[n + i] = {d, d};
        }
        for (int i = n - 1; i > 0; --i) t[i] = join(t[2 * i], t[2 * i + 1]);
    }
    void add(int l, int r, I d) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        update(l, d);
        if (r < n) update(r, -d);
    }
    I gcd(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return 0;
        return std::gcd(prod(0, l + 1).sum, prod(l + 1, r).g);
    }
};

} // namespace cp
