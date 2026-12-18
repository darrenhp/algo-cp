#pragma once
#include <cassert>
#include <vector>
#include <tuple>
#include <limits>
#include "modint.hpp"

namespace comb {
// P prime, Q=P^e small enough for a table of Q entries.
template <int P, int Q> class PrimePower {
    using ll = long long;
    static_assert(P >= 2 && Q >= P);
    std::vector<int> f;
    static int power(ll x, ll n) {
        ll r = 1;
        for (; n; n >>= 1, x = x*x % Q) if (n&1) r = r*x % Q;
        return int(r);
    }
    int unit(ll n) const {
        ll r = 1;
        for (; n; n /= P) r = r * power(f.back(), n/Q) % Q * f[n%Q] % Q;
        return int(r);
    }
public:
    static constexpr int modulus = Q;
    PrimePower() : f(Q,1) {
        int q = Q;
        while (q % P == 0) q /= P;
        assert(q == 1);
        for (int i = 1; i < Q; ++i) f[i] = ll(f[i-1]) * (i % P ? i : 1) % Q;
    }
    static ll valuation(ll n) {
        ll r = 0;
        while (n) r += (n /= P);
        return r;
    }
    int C(ll n, ll k) const {
        if (k < 0 || k > n) return 0;
        ll v = valuation(n) - valuation(k) - valuation(n-k);
        ll d = ll(unit(k)) * unit(n-k) % Q;
        return int(ll(unit(n)) * power(d, Q-Q/P-1) % Q * power(P,v) % Q);
    }
};
// Pairwise coprime prime powers; the product must fit in a signed long long.
template <class... Factors> struct ExLucas {
    std::tuple<Factors...> tables;
    long long C(long long n, long long k) const {
        long long x = 0, prod = 1;
        auto merge = [&](const auto &table) {
            constexpr int q = std::decay_t<decltype(table)>::modulus;
            using M = ModInt<q>;
            assert(prod <= std::numeric_limits<long long>::max()/q);
            int t = ((M(table.C(n,k))-x)/M(prod)).val();
            x += prod*t;
            prod *= q;
        };
        std::apply([&](const auto &...table) { (merge(table),...); }, tables);
        return x;
    }
};
} // namespace comb
