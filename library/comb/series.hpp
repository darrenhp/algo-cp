#pragma once
#include "composition.hpp"

// 伯努利数与幂和
namespace cp {
template <class M = mint> struct Series {
    using F = FPS<M>;
    static F ode(F a, F b, M c, int n) {
        if(!n) return {};
        F e = a.pre(n-1).integral().exp(n);
        return (e*(F{c}+(b.pre(n)*e.inv(n)).pre(n-1).integral())).pre(n);
    }
    template <class Equation> static F implicit(M c, int n, Equation equation) {
        F g{c};
        while (g.len() < n) {
            int m = std::min(n,2*g.len());
            auto [h,d] = equation(g,m);
            g = (g-h.pre(m)*d.inv(m)).pre(m);
        }
        return g.pre(n);
    }
    static F bernoulli(int n) {
        F a(n+1); for (int i = 0; i <= n; ++i) a[i] = M::ifac(i+1);
        F b = a.inv(n+1); for (int i = 0; i <= n; ++i) b[i] *= M::fac(i);
        return b;
    }
    static F egf(F counts) {
        for (int i = 0; i < counts.len(); ++i) counts[i] *= M::ifac(i);
        return counts;
    }
    static F counts(F egf) {
        for (int i = 0; i < egf.len(); ++i) egf[i] *= M::fac(i);
        return egf;
    }
    static F blocks(int n) {
        if(n < 0 || n >= M::mod()) throw std::invalid_argument("blocks: invalid bound");
        if(n < 2) return F(n+1);
        F d = egf(connected(n)).diff();
        F x = Composition<M>::revert(d<<1,n);
        return counts(Composition<M>::compose(d.log(n),x,n).integral());
    }
    static F connected(int n) {
        F g(n+1);
        M ways = 1, step = 1;
        for (int i = 0; i <= n; ++i) {
            g[i] = ways*M::ifac(i);
            ways *= step; step *= 2;
        }
        return counts(g.log(n+1));
    }
    // 有标号无桥连通简单图，返回 0 到 n 的答案，单顶点计 1。要求 n 小于质数模数。
    static F bridgeless(int n) {
        if (n == 0) return F{0};
        F rooted = egf(connected(n));
        for (int i = 1; i <= n; ++i) rooted[i] *= i;
        // 在根所在的无桥块的每个点，挂一个无序的有根连通图集合。
        F x = Composition<M>::revert(rooted.exp(n) << 1, n+1);
        F b = Composition<M>::compose(rooted,x,n+1);
        for (int i = 1; i <= n; ++i) b[i] *= M::fac(i-1);
        return b;
    }
    // 有标号强连通有向图，无自环，允许两点之间有双向边。返回 0 到 n 的答案。
    static F strong_digraphs(int n) {
        // 对源强连通分量做容斥。先用 2^C(i,2) 归一化跨块的选边数。
        F a(n+1), scale(n+1);
        M ways = 1, step = 1;
        for (int i = 0; i <= n; ++i) {
            scale[i] = ways;
            a[i] = ways * M::ifac(i);
            ways *= step;
            step *= 2;
        }
        F b = a.inv(n+1);
        for (int i = 0; i <= n; ++i) b[i] *= scale[i];
        return counts(b.log(n+1)*M(-1));
    }
    static F forests(int n) {
        F a(n+1); for (int i = 1; i <= n; ++i) a[i] = M(i).pow(i-2)*M::ifac(i);
        F r = a.exp(n+1); for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    static F tournaments(int n) {
        F a(n+1); for (int i = 0; i <= n; ++i) a[i] = M(2).pow(1LL*i*(i-1)/2)*M::ifac(i);
        F r = F{1}-a.inv(n+1); for (int i = 1; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    static F bipartite(int n) {
        F a(n+1);
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= i; ++j) a[i] += M(2).pow(1LL*j*(i-j))*M::ifac(j)*M::ifac(i-j);
        F r = (a.log(n+1)*M(2).inv()).exp(n+1);
        for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
};
}
