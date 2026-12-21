#ifndef CPG_TREE_SUM
#define CPG_TREE_SUM
#include "../detail/tree_ranges.hpp"
namespace cp {
namespace detail {
struct FenwickRanges {
    using S = long long;
    using F = S;
    std::vector<S> b, c;
    static S identity() { return 0; }
    static S merge(S x, S y) { return x + y; }
    // Build the Fenwick trees of differences and weighted differences in linear time.
    void build(const std::vector<S> &a) {
        int n = a.size();
        b.assign(n + 1, 0);
        c.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            S d = a[i - 1] - (i == 1 ? 0 : a[i - 2]);
            b[i] += d;
            c[i] += d * (i - 1);
            int j = i + (i & -i);
            if (j <= n) {
                b[j] += b[i];
                c[j] += c[i];
            }
        }
    }
    void delta(int p, S x) {
        for (int i = p + 1; i < (int)b.size(); i += i & -i) {
            b[i] += x;
            c[i] += x * p;
        }
    }
    S pref(int p) const {
        S ans = 0;
        for (int i = p; i; i -= i & -i) ans += p * b[i] - c[i];
        return ans;
    }
    void apply(int l, int r, F x) {
        delta(l, x);
        delta(r, -x);
    }
    S prod(int l, int r, bool) const { return pref(r) - pref(l); }
    void set(int i, S x) { apply(i, i + 1, x - prod(i, i + 1, false)); }
};
} // namespace detail
using TreeSum = TreeRanges<detail::FenwickRanges>;
} // namespace cp
#endif
