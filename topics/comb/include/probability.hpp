#pragma once
#include <bit>
#include <stdexcept>
#include "modint.hpp"

namespace cp {
template <class M = mint> struct Probability {
    using V = std::vector<M>;
    static V successes(const V &p) {
        V f{1};
        for (M x : p) {
            f.push_back(0);
            for (int i = int(f.size())-1; i; --i) f[i] = f[i]*(1-x)+f[i-1]*x;
            f[0] *= 1-x;
        }
        return f;
    }
    static M mean(const V &p) {
        M r = 0;
        for (int i = 1; i < int(p.size()); ++i) r += i*p[i];
        return r;
    }
    // Expected draws until k distinct types, possibly a blank outcome.
    static M collect(const V &p, int k) {
        int n = int(p.size());
        assert(n < 31 && 0 <= k && k <= n);
        if(!k) return 0;
        int d = n-k+1;
        V sum(1<<n);
        M r = 0;
        for (int s = 1; s < (1<<n); ++s) {
            sum[s] = sum[s&(s-1)]+p[std::countr_zero(unsigned(s))];
            if(int j = std::popcount(unsigned(s)); j >= d) {
                M t = M::C(j-1,d-1)/sum[s];
                r += (j-d)%2 ? -t : t;
            }
        }
        return r;
    }
    // Absorbing walk: probability of reaching n before 0, expected exit time.
    static std::pair<M,M> walk(int i, int n, M p) {
        assert(0 <= i && i <= n && n > 0);
        if(i == 0) return {0,0};
        if(i == n) return {1,0};
        if(!p) return {0,i};
        if(p+p == 1) return {M(i)/n,M(i)*(n-i)};
        M r = (1-p)/p;
        M hit = (1-r.pow(i))/(1-r.pow(n));
        return {hit,(n*hit-i)/(p+p-1)};
    }
    static M moment(const V &p, int k) {
        assert(k >= 0);
        M r = 0;
        for (int i = 0; i < int(p.size()); ++i) r += p[i]*M(i).pow(k);
        return r;
    }
    static M variance(const V &p) {
        M m = mean(p);
        return moment(p,2)-m*m;
    }
    // Q contains only transitions between transient states. Missing mass exits.
    // Return E[T^k] for k=0..order. Invert I-Q once.
    static std::vector<V> exit_moments(std::vector<V> q, int order) {
        int n = int(q.size());
        assert(order >= 0 && order < M::mod());
        std::vector<V> inv(n,V(n)), f(order+1,V(n));
        for (int i = 0; i < n; ++i) {
            if(int(q[i].size()) != n) throw std::invalid_argument("expected square Q");
            for (int j = 0; j < n; ++j) q[i][j] = M(i==j)-q[i][j];
            inv[i][i] = f[0][i] = 1;
        }
        for (int i = 0; i < n; ++i) {
            int p = i;
            while (p < n && !q[p][i]) ++p;
            if(p == n) throw std::domain_error("singular I-Q");
            q[i].swap(q[p]); inv[i].swap(inv[p]);
            M t = q[i][i].inv();
            for (int j = 0; j < n; ++j) q[i][j] *= t, inv[i][j] *= t;
            for (int j = 0; j < n; ++j) if(i != j) {
                M v = q[j][i];
                for (int l = 0; l < n; ++l) {
                    q[j][l] -= v*q[i][l];
                    inv[j][l] -= v*inv[i][l];
                }
            }
        }
        // Q f[k] = f[k] - rhs[k].
        std::vector<V> rhs(order+1,V(n,1));
        for (int k = 1; k <= order; ++k) {
            for (int j = 1; j < k; ++j) {
                M c = M::C(k,j);
                for (int i = 0; i < n; ++i) rhs[k][i] += c*(f[j][i]-rhs[j][i]);
            }
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) f[k][i] += inv[i][j]*rhs[k][j];
        }
        return f;
    }
};
} // namespace cp
