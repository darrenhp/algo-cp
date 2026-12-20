#pragma once
#include "modint.hpp"
#include <unordered_map>
#include <cmath>
#include <utility>

namespace cp {
// Index 0 is ignored. Reuse the same prime list across transforms.
class DivisorTransform {
    friend struct Arithmetic;
    int n;
    std::vector<int> primes;
    template <class T> void apply(std::vector<T> &a, bool multiples, bool inverse) const {
        assert(int(a.size()) == n+1);
        for (int p : primes) {
            int last = n/p;
            for (int j = 1; j <= last; ++j) {
                int i = multiples != inverse ? last-j+1 : j;
                T &x = multiples ? a[i] : a[i*p], &y = multiples ? a[i*p] : a[i];
                if(inverse) x -= y;
                else x += y;
            }
        }
    }
    template <class T> std::vector<T> convolve(std::vector<T> a, std::vector<T> b, bool gcd) const {
        apply(a,gcd,false); apply(b,gcd,false);
        a[0] = T(0);
        for (int i = 1; i <= n; ++i) a[i] *= b[i];
        apply(a,gcd,true);
        return a;
    }
public:
    explicit DivisorTransform(int bound) : n(bound) {
        assert(n >= 0);
        std::vector<bool> composite(n+1);
        for (int p = 2; p <= n; ++p) if(!composite[p]) {
            primes.push_back(p);
            for (long long j = 1LL*p*p; j <= n; j += p) composite[j] = true;
        }
    }
    template <class T> void divisor_zeta(std::vector<T> &a) const { apply(a,false,false); }
    template <class T> void divisor_mobius(std::vector<T> &a) const { apply(a,false,true); }
    template <class T> void multiple_zeta(std::vector<T> &a) const { apply(a,true,false); }
    template <class T> void multiple_mobius(std::vector<T> &a) const { apply(a,true,true); }
    template <class T> std::vector<T> gcd_convolution(std::vector<T> a, std::vector<T> b) const {
        return convolve(std::move(a),std::move(b),true);
    }
    template <class T> std::vector<T> lcm_convolution(std::vector<T> a, std::vector<T> b) const {
        return convolve(std::move(a),std::move(b),false);
    }
    // Choose k distinct indices from a histogram of positive values.
    template <class M = mint> std::vector<M> gcd_subsets(std::vector<int> freq, int k) const {
        assert(k > 0);
        multiple_zeta(freq);
        std::vector<M> r(n+1); for (int d = 1; d <= n; ++d) r[d] = M::C(freq[d],k);
        multiple_mobius(r);
        return r;
    }
};

struct Arithmetic {
    using ll = long long;
    std::vector<ll> prefix;
    std::unordered_map<ll,ll> memo;
    explicit Arithmetic(int bound) : prefix(bound+1) {
        for (int i = 1; i <= bound; ++i) prefix[i] = i;
        for (int i = 2; i <= bound; ++i) if(prefix[i] == i)
            for (int j = i; j <= bound; j += i) prefix[j] -= prefix[j]/i;
        for (int i = 1; i <= bound; ++i) prefix[i] += prefix[i-1];
    }
    ll totient_sum(ll n) {
        assert(n >= 0 && n <= 3000000000LL);
        if(n < ll(prefix.size())) return prefix[n];
        if(auto it = memo.find(n); it != memo.end()) return it->second;
        ll r = n*(n+1)/2;
        for (ll l = 2, h; l <= n; l = h+1) {
            h = n/(n/l);
            r -= (h-l+1)*totient_sum(n/l);
        }
        return memo[n] = r;
    }
    // Min_25 prime-sum stage for f(p)=1.
    static ll prime_count(ll n) {
        if(n < 2) return 0;
        ll m = ll(std::sqrt(n));
        while ((m+1) <= n/(m+1)) ++m;
        while (m > n/m) --m;
        std::vector<ll> small(m+1), large(m+1);
        for (ll i = 1; i <= m; ++i) small[i] = i-1, large[i] = n/i-1;
        for (ll p = 2; p <= m; ++p) if(small[p] != small[p-1]) {
            for (ll i = 1; i <= m && n/i >= p*p; ++i) {
                ll x = n/i/p;
                large[i] -= (x <= m ? small[x] : large[i*p])-small[p-1];
            }
            for (ll i = m; i >= p*p; --i) small[i] -= small[i/p]-small[p-1];
        }
        return large[1];
    }
    template <class T> static std::vector<T> dirichlet(const std::vector<T> &a,
                                                       const std::vector<T> &b) {
        assert(a.size() == b.size());
        int n = int(a.size())-1;
        std::vector<T> r(n+1);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n/i; ++j) r[i*j] += a[i]*b[j];
        return r;
    }
    // Compatibility with the original flag-based API.
    template <class T> static void zeta(std::vector<T> &a, bool multiples, bool inverse = false) {
        assert(!a.empty());
        DivisorTransform(int(a.size())-1).apply(a,multiples,inverse);
    }
    template <class T> static std::vector<T> lattice(std::vector<T> a, std::vector<T> b, bool g) {
        assert(!a.empty());
        DivisorTransform plan(int(a.size())-1);
        return plan.convolve(std::move(a),std::move(b),g);
    }
};
} // namespace cp
