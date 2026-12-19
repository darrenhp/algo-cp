#pragma once
#include "fps.hpp"

namespace cp {
template <class M = mint> struct Sequences {
    using F = FPS<M>;
    static F stirling2(int n) {
        F a(n + 1), b(n + 1);
        for (int i = 0; i <= n; ++i) {
            a[i] = M(i).pow(n) * M::ifac(i);
            b[i] = i % 2 ? -M::ifac(i) : M::ifac(i);
        }
        return (a * b).pre(n + 1);
    }
    // Unsigned first kind: rising factorial.
    static F stirling1(int n) {
        if(!n) return {1};
        if(n % 2) return stirling1(n - 1) * F{n - 1, 1};
        F a = stirling1(n / 2);
        return a * a.shift(n / 2);
    }
    static F bell(int n) {
        F a(n + 1); for (int i = 1; i <= n; ++i) a[i] = M::ifac(i);
        F r = a.exp(n + 1); for (int i = 1; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    static F partitions(int n) {
        F a(n + 1); a[0] = 1;
        for (long long i = 1; i * (3 * i - 1) / 2 <= n; ++i) {
            for (int s : {-1, 1}) {
                long long j = i * (3 * i + s) / 2;
                if(j <= n) a[j] = i % 2 ? -1 : 1;
            }
        }
        return a.inv(n + 1);
    }
    // Lower: b[i] = sum_{j<=i} C(i,j)*a[j].
    // Upper: b[i] = sum_{j>=i} C(j,i)*a[j] (Taylor shift).
    static F binomial(F a, bool inverse = false, bool upper = false) {
        if(upper) return a.shift(inverse ? -1 : 1);
        int n = a.len();
        F b(n);
        for (int i = 0; i < n; ++i) {
            a[i] *= M::ifac(i);
            b[i] = inverse && i%2 ? -M::ifac(i) : M::ifac(i);
        }
        F c = (a*b).pre(n); for (int i = 0; i < n; ++i) c[i] *= M::fac(i);
        return c;
    }
    static F binomial_transform(F a) { return binomial(std::move(a)); }
    static F binomial_inverse(F a) { return binomial(std::move(a),true); }
    static F upper_transform(F a) { return binomial(std::move(a),false,true); }
    static F upper_inverse(F a) { return binomial(std::move(a),true,true); }
    // Product of (1+x^w) for indexed items. Zero weights contribute a factor 2.
    static F subset_sum(const std::vector<int> &weights, int limit) {
        assert(0 <= limit && limit < M::mod());
        std::vector<int> cnt(limit+1);
        for (int w : weights) {
            assert(w >= 0);
            if(w <= limit) ++cnt[w];
        }
        M::reserve(limit);
        F logf(limit+1);
        for (int w = 1; w <= limit; ++w) if(cnt[w]) {
            for (int k = 1; k <= limit/w; ++k) {
                M t = M(cnt[w])/M(k);
                logf[k*w] += k%2 ? t : -t;
            }
        }
        return logf.exp(limit+1)*M(2).pow(cnt[0]);
    }
    // Given marked counts a[j], sum weight[t] over objects with t true events.
    static M sieve(const F &a, F weight) {
        if(weight.size() != a.size()) throw std::invalid_argument("sieve: size mismatch");
        F coeff = binomial_inverse(std::move(weight));
        M r = 0;
        for (int i = 0; i < a.len(); ++i) r += a[i]*coeff[i];
        return r;
    }
    // All k: sum_{j>=k} (-1)^(j-k) C(j-1,k-1) a[j], with a[0] = universe size.
    static F at_least(F a) {
        F r = upper_inverse(std::move(a));
        for (int i = r.len()-2; i >= 0; --i) r[i] += r[i+1];
        return r;
    }
};
} // namespace cp
