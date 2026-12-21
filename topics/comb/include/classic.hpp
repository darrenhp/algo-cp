#pragma once
#include "young.hpp"

namespace cp {
template <class M = mint> struct Classic {
    using V = std::vector<M>;
    static V pascal(int n) {
        V a(n+1); a[0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int j = i; j; --j) a[j] += a[j-1];
        return a;
    }
    static V eulerian(int n) {
        V a(n+1); a[0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int j = i-1; j; --j) a[j] = (j+1)*a[j]+(i-j)*a[j-1];
        return a;
    }
    static M lah(int n, int k) {
        if(!k) return n==0;
        return M::C(n-1,k-1)*M::fac(n)*M::ifac(k);
    }
    // Motzkin or large Schroeder, indexed by length or semilength respectively.
    static V paths(int n, bool schroeder = false) {
        V a(n+1); a[0] = 1;
        for (int i = 1; i <= n; ++i) {
            a[i] = a[i-1];
            int d = i-(schroeder ? 1 : 2);
            for (int j = 0; j <= d; ++j) a[i] += a[j]*a[d-j];
        }
        return a;
    }
    // q-Lucas. Use the first zero q-integer as block size.
    static M gaussian(int n, int k, M q) {
        if(k < 0 || k > n) return 0;
        if(!q) return 1;
        int d = 0;
        V f{1};
        M s = 0;
        for (int i = 1; i <= n; ++i) {
            s = s*q+1;
            if(!s) { d = i; break; }
            f.push_back(f.back()*s);
        }
        M r = 1;
        if(d) {
            r = M::lucas(n/d,k/d);
            n %= d; k %= d;
            if(k > n) return 0;
        }
        return r*f[n]/(f[k]*f[n-k]);
    }
    // Compatibility helpers. Reuse YoungDiagram directly for a fixed shape.
    static std::vector<int> shape(const std::vector<int> &word) { return YoungDiagram<M>::shape(word); }
    static M tableaux(const std::vector<int> &lambda) { return YoungDiagram<M>(lambda).tableaux(); }
    static M schur(const std::vector<int> &lambda, int m) { return YoungDiagram<M>(lambda).schur(m); }
};
} // namespace cp
