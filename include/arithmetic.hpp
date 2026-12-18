#pragma once
#include "modint.hpp"
#include <unordered_map>
#include <cmath>

namespace comb {
struct Arithmetic {
    using ll = long long;
    std::vector<ll> prefix;
    std::unordered_map<ll,ll> memo;
    explicit Arithmetic(int bound) : prefix(bound+1) {
        for (int i = 1; i <= bound; ++i) prefix[i] = i;
        for (int i = 2; i <= bound; ++i) if (prefix[i] == i)
            for (int j = i; j <= bound; j += i) prefix[j] -= prefix[j]/i;
        for (int i = 1; i <= bound; ++i) prefix[i] += prefix[i-1];
    }
    ll totient_sum(ll n) {
        assert(n >= 0 && n <= 3000000000LL);
        if (n < ll(prefix.size())) return prefix[n];
        if (memo.count(n)) return memo[n];
        ll r = n*(n+1)/2;
        for (ll l = 2, h; l <= n; l = h+1) {
            h = n/(n/l);
            r -= (h-l+1)*totient_sum(n/l);
        }
        return memo[n] = r;
    }
    // Min_25 prime-sum stage for f(p)=1.
    static ll prime_count(ll n) {
        if (n < 2) return 0;
        ll m = ll(std::sqrt(n));
        while ((m+1) <= n/(m+1)) ++m;
        while (m > n/m) --m;
        std::vector<ll> small(m+1), large(m+1);
        for (ll i = 1; i <= m; ++i) small[i] = i-1, large[i] = n/i-1;
        for (ll p = 2; p <= m; ++p) if (small[p] != small[p-1]) {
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
    // Index 0 is unused. multiples=true sums over multiples, false over divisors.
    template <class T> static void zeta(std::vector<T> &a, bool multiples, bool inverse = false) {
        assert(!a.empty());
        int n = int(a.size())-1;
        std::vector<bool> composite(n+1);
        for (int p = 2; p <= n; ++p) if (!composite[p]) {
            for (ll j = 1LL*p*p; j <= n; j += p) composite[j] = true;
            for (int j = 1; j <= n/p; ++j) {
                int i = multiples != inverse ? n/p-j+1 : j;
                T &x = multiples ? a[i] : a[i*p];
                T &y = multiples ? a[i*p] : a[i];
                if (inverse) x -= y;
                else x += y;
            }
        }
    }
    // g=true: gcd, g=false: lcm (discard lcm > n).
    template <class T> static std::vector<T> lattice(std::vector<T> a, std::vector<T> b, bool g) {
        assert(a.size() == b.size() && !a.empty());
        zeta(a,g);
        zeta(b,g);
        a[0] = T(0);
        for (int i = 1; i < int(a.size()); ++i) a[i] *= b[i];
        zeta(a,g,true);
        return a;
    }
};
} // namespace comb
