#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Online {
    using F = FPS<M>;
    F a, b, c;
    // Return coefficient i immediately after receiving a[i], b[i].
    M push(M x, M y) {
        int i = a.len();
        a.push_back(x); b.push_back(y);
        c.resize(2*i+1);
        c[i] += x*b[0];
        if (i) c[i] += a[0]*y;
        int end = i+1;
        for (int h = 1; end%h == 0; h *= 2) {
            if (end < 2*h) break;
            auto add = [&](const F &u, const F &v) {
                F p(u.begin()+h,u.begin()+2*h), q(v.end()-h,v.end());
                F z = p*q;
                for (int j = 0; j < z.len(); ++j) c[end+j] += z[j];
            };
            add(a,b);
            if (end != 2*h) add(b,a);
        }
        return c[i];
    }
    // f[i] = seed[i] + sum_{j<i} f[j]*kernel[i-j]
    static F cdq(F seed, const F &kernel) {
        auto solve = [&](auto &&self, int l, int r) -> void {
            if (r-l <= 1) return;
            int m = (l+r)/2;
            self(self,l,m);
            F z = F(seed.begin()+l,seed.begin()+m)*kernel.pre(r-l);
            for (int i = m; i < r; ++i) seed[i] += z[i-l];
            self(self,m,r);
        };
        solve(solve,0,seed.len());
        return seed;
    }
};
} // namespace comb
