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
    // Split by highest bit: exp(a + t*b) = exp(a) * (1+t*b), t^2=0.
    static V exp(const V &a) {
        int n = int(a.size());
        assert(n && !(n&(n-1)) && !a[0]);
        V r{1};
        for (int h = 1; h < n; h *= 2) {
            V b = subset(r,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
        }
        return r;
    }
    static V log(const V &a) {
        int n = int(a.size());
        assert(n && !(n&(n-1)) && a[0]==1);
        V r{0}, inv{1};
        for (int h = 1; h < n; h *= 2) {
            V b = subset(inv,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
            V t = subset(inv,b);
            for (M x : t) inv.push_back(-x);
        }
        return r;
    }
};
} // namespace comb
