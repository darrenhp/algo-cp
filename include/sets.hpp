#pragma once
#include "modint.hpp"

namespace comb {
template <class M = mint> struct Sets {
    using V = std::vector<M>;
    enum Op { OR, AND, XOR };
    static void transform(V &a, Op op = OR, bool inverse = false) {
        int n = int(a.size());
        assert(n && !(n & (n-1)));
        for (int b = 1; b < n; b *= 2)
            for (int i = 0; i < n; ++i) if (!(i & b)) {
                M &x = a[i], &y = a[i|b];
                if (op == OR) y += inverse ? -x : x;
                if (op == AND) x += inverse ? -y : y;
                if (op == XOR) {
                    M t = x - y;
                    x += y; y = t;
                }
            }
        if (op == XOR && inverse) {
            M scale = M(n).inv();
            for (M &x : a) x *= scale;
        }
    }
    static V convolve(V a, V b, Op op) {
        assert(a.size() == b.size());
        transform(a, op); transform(b, op);
        for (int i = 0; i < int(a.size()); ++i) a[i] *= b[i];
        transform(a, op, true);
        return a;
    }
    static V subset(const V &a, const V &b) {
        int n = int(a.size()), k = 0;
        assert(n && !(n & (n-1)) && a.size() == b.size());
        while ((1 << k) < n) ++k;
        std::vector<V> x(k+1,V(n)), y(k+1,V(n));
        for (int i = 0; i < n; ++i) {
            int j = __builtin_popcount(i);
            x[j][i] = a[i]; y[j][i] = b[i];
        }
        for (auto &v : x) transform(v);
        for (auto &v : y) transform(v);
        V r(n);
        for (int j = 0; j <= k; ++j) {
            V z(n);
            for (int l = 0; l <= j; ++l)
                for (int i = 0; i < n; ++i) z[i] += x[l][i] * y[j-l][i];
            transform(z, OR, true);
            for (int i = 0; i < n; ++i) if (__builtin_popcount(i) == j) r[i] = z[i];
        }
        return r;
    }
};
} // namespace comb
