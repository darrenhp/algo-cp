#pragma once
#include "modint.hpp"

namespace comb {
template <class M = mint> struct NTT {
    using V = std::vector<M>;
    static void transform(V &a, bool inverse = false) {
        int n = int(a.size());
        assert(n && !(n & (n - 1)) && (M::mod() - 1) % n == 0);
        for (int i = 1, j = 0; i < n; ++i) {
            int b = n >> 1;
            while (j & b) j ^= b, b >>= 1;
            j ^= b;
            if (i < j) std::swap(a[i], a[j]);
        }
        for (int h = 1; h < n; h *= 2) {
            M w = M::primitive_root().pow((M::mod() - 1) / (2 * h));
            if (inverse) w = w.inv();
            for (int i = 0; i < n; i += 2 * h) {
                M t = 1;
                for (int j = i; j < i + h; ++j, t *= w) {
                    M x = a[j], y = t * a[j + h];
                    a[j] = x + y; a[j + h] = x - y;
                }
            }
        }
        if (inverse) {
            M scale = M(n).inv();
            for (M &x : a) x *= scale;
        }
    }
    static V multiply(V a, V b) {
        if (a.empty() || b.empty()) return {};
        int len = int(a.size() + b.size() - 1);
        if (std::min(a.size(), b.size()) <= 24) {
            V c(len);
            for (int i = 0; i < int(a.size()); ++i)
                for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
            return c;
        }
        int n = 1;
        while (n < len) n *= 2;
        a.resize(n); b.resize(n);
        transform(a); transform(b);
        for (int i = 0; i < n; ++i) a[i] *= b[i];
        transform(a, true);
        a.resize(len);
        return a;
    }
};
} // namespace comb
