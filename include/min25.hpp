#pragma once
#include "modint.hpp"
#include <cmath>

namespace comb {
// Prefix sums on the distinct quotients floor(n/i), plus 0.
// The table is indexed in increasing order of its arguments.
template <class M = mint> class Min25 {
    using ll = long long;
    ll n, root;
    int end;
    std::vector<int> primes;
    int index(ll x) const { return x <= root ? int(x) : end-int(n/x); }
    // Smallest represented argument >= x (1 <= x <= n).
    int lower_index(ll x) const { return index(n/(n/x)); }
    ll value(int i) const { return i <= root ? i : n/(end-i); }

public:
    using Table = std::vector<M>;
    explicit Min25(ll upper) : n(upper) {
        assert(0 <= n && n <= 1000000000000000000LL);
        root = ll(std::sqrt(n));
        while ((root+1)*(root+1) <= n) ++root;
        while (root*root > n) --root;
        end = int(root+n/(root+1)+1);
        std::vector<bool> composite(root+1);
        for (int i = 2; i <= root; ++i) if (!composite[i]) {
            primes.push_back(i);
            for (ll j = 1LL*i*i; j <= root; j += i) composite[j] = true;
        }
    }
    M at(const Table &t, ll x) const {
        assert(int(t.size()) == end && 0 <= x && x <= n && value(index(x)) == x);
        return t[index(x)];
    }
    // prefix(x) = sum_{1<=i<=x} h(i) for a completely multiplicative h.
    // Return G(x) = sum_{p<=x, prime} h(p).
    template <class Prefix> Table sieve(Prefix prefix) const {
        Table g(end);
        for (int i = 1; i < end; ++i) g[i] = prefix(value(i))-M(1);
        for (ll p : primes) {
            M hp = g[p]-g[p-1];
            int lo = lower_index(p*p);
            for (int i = end-1; i >= lo; --i)
                g[i] -= hp*(g[index(value(i)/p)]-g[p-1]);
        }
        return g;
    }
    // Common case f(p)=a+b*p. Combine AFTER sieving the two basis functions.
    Table affine(M a, M b) const {
        Table g = sieve([](ll x) { return M(x); });
        for (M &v : g) v *= a;
        if (b != M(0)) {
            Table h = sieve([](ll x) {
                return x%2 ? M(x)*M((x+1)/2) : M(x/2)*M(x+1);
            });
            for (int i = 0; i < end; ++i) g[i] += b*h[i];
        }
        return g;
    }
    // Start with prime sums, reinsert composites by decreasing least prime.
    // power(p,e,q) returns f(q) for q=p^e. Assumes f(1)=1.
    template <class Power> Table extend(Table g, Power power) const {
        assert(int(g.size()) == end);
        for (auto it = primes.rbegin(); it != primes.rend(); ++it) {
            ll p = *it;
            M base = g[p];
            int lo = lower_index(p*p);
            // g[x/p^e]-base excludes 1 and every prime <=p.
            // The separate term f(p^(e+1)) counts pure powers once.
            int e = 1;
            std::vector<M> powers;
            for (ll q = p; ; q *= p, ++e) {
                powers.push_back(power(p,e,q));
                if (q > n/p) break;
            }
            for (int i = end-1; i >= lo; --i) {
                ll x = value(i)/p;
                for (int j = 0; x >= p; ++j, x /= p)
                    g[i] += powers[j]*(g[index(x)]-base)+powers[j+1];
            }
        }
        for (int i = 1; i < end; ++i) g[i] += M(1);
        return g;
    }
    template <class Power> M sum(M a, M b, Power power) const {
        return extend(affine(a,b),power).back();
    }
    M totient() const {
        return sum(-1,1,[](ll p,int,ll q) { return M(q-q/p); });
    }
    M divisors() const {
        return sum(2,0,[](ll,int e,ll) { return M(e+1); });
    }
};
} // namespace comb
