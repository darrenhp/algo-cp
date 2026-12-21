#pragma once
#include <cassert>
#include <vector>
#include <tuple>
#include <limits>
#include "modint.hpp"

// 素数幂模组合数
namespace cp {
class PrimePowerTable {
    using ll = long long;
    int p, q, exponent = 0;
    std::vector<int> f, inv;
    int power(ll a, int n) const {
        ll r = 1;
        for (; n; n >>= 1, a = a*a%q) if(n&1) r = r*a%q;
        return int(r);
    }
    int product_C(ll n, ll k) const {
        k = std::min(k,n-k);
        int v = 0;
        ll num = 1, den = 1;
        for (ll i = 1; i <= k; ++i) {
            ll a = n-i+1, b = i;
            while (a%p == 0) a /= p, ++v;
            while (b%p == 0) b /= p, --v;
            num = num*(a%q)%q;
            den = den*(b%q)%q;
        }
        if(v >= exponent) return 0;
        return int(num*inverse(int(den))%q*power(p,v)%q);
    }
public:
    PrimePowerTable(int prime, int modulus, int table_limit = std::numeric_limits<int>::max()) : p(prime), q(modulus) {
        assert(p >= 2 && q >= p);
        int t = q;
        while (t%p == 0) t /= p, ++exponent;
        assert(t == 1);
        if(q > table_limit) return;
        f.resize(q); inv.resize(q); f[0] = 1;
        for (int i = 1; i < q; ++i) f[i] = ll(f[i-1])*(i%p ? i : 1)%q;
        inv.back() = inverse(f.back());
        for (int i = q-1; i; --i) inv[i-1] = ll(inv[i])*(i%p ? i : 1)%q;
    }
    int inverse(int a) const { return power(a,q-q/p-1); }
    int C(ll n, ll k) const {
        if(k < 0 || k > n) return 0;
        if(f.empty()) return product_C(n,k);
        ll r = n-k, result = 1;
        int v = 0;
        while (n) {
            ll x = n/q, y = k/q, z = r/q;
            if(x != y+z) result = result*f.back()%q;
            result = result*f[n-x*q]%q*inv[k-y*q]%q*inv[r-z*q]%q;
            n /= p; k /= p; r /= p;
            v += int(n-k-r);
            if(v >= exponent) return 0;
        }
        return int(result*power(p,v)%q);
    }
};

template <int P, int Q> struct PrimePower : PrimePowerTable {
    static_assert(P >= 2 && Q >= P);
    static constexpr int modulus = Q;
    PrimePower() : PrimePowerTable(P,Q) {}
    static long long valuation(long long n) {
        long long r = 0;
        while (n) r += (n /= P);
        return r;
    }
};

class BinomialMod {
    int m;
    std::vector<PrimePowerTable> tables;
    std::vector<int> weights;
public:
    explicit BinomialMod(int modulus, int table_limit = std::numeric_limits<int>::max()) : m(modulus) {
        if(m < 1 || table_limit < 0) throw std::invalid_argument("BinomialMod: invalid modulus or table limit");
        auto add = [&](int p, int q) {
            tables.emplace_back(p,q,table_limit);
            int a = m/q;
            weights.push_back(a*tables.back().inverse(a%q));
        };
        int rest = m;
        for (int p = 2; p <= rest/p; ++p) if(rest%p == 0) {
            int q = 1;
            do { rest /= p; q *= p; } while (rest%p == 0);
            add(p,q);
        }
        if(rest > 1) add(rest,rest);
    }
    int C(long long n, long long k) const {
        long long r = 0;
        for (auto [w,table] : std::views::zip(weights,tables)) r = (r+1LL*w*table.C(n,k))%m;
        return int(r);
    }
};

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
}
