#pragma once
#include "modint.hpp"
#include <cmath>

// Min_25 的素数权值前缀和
namespace cp {
template <class M = mint> class Min25 {
    using ll = long long;
    ll n, root;
    int end;
    std::vector<int> primes;
    int index(ll x) const { return x <= root ? int(x) : end-int(n/x); }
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
        for (int i = 2; i <= root; ++i) if(!composite[i]) {
            primes.push_back(i);
            for (ll j = 1LL*i*i; j <= root; j += i) composite[j] = true;
        }
    }
    M at(const Table &t, ll x) const {
        assert(int(t.size()) == end && 0 <= x && x <= n && value(index(x)) == x);
        return t[index(x)];
    }
    template <class Prefix> Table sieve(Prefix prefix) const {
        Table g(end);
        for (int i = 1; i < end; ++i) g[i] = prefix(value(i))-M(1);
        for (ll p : primes) {
            M hp = g[p]-g[p-1];
            int lo = lower_index(p*p);
            for (int i = end-1; i >= lo; --i) g[i] -= hp*(g[index(value(i)/p)]-g[p-1]);
        }
        return g;
    }
    Table affine(M a, M b) const {
        Table g = sieve([](ll x) { return M(x); });
        for (M &v : g) v *= a;
        if(b != M(0)) {
            Table h = sieve([](ll x) {
                return x%2 ? M(x)*M((x+1)/2) : M(x/2)*M(x+1);
            });
            for (int i = 0; i < end; ++i) g[i] += b*h[i];
        }
        return g;
    }
    template <class Power> Table extend(Table g, Power power) const {
        assert(int(g.size()) == end);
        for (ll p : primes | std::views::reverse) {
            M base = g[p];
            int lo = lower_index(p*p);
            int e = 1;
            std::vector<M> powers;
            for (ll q = p; ; q *= p, ++e) {
                powers.push_back(power(p,e,q));
                if(q > n/p) break;
            }
            for (int i = end-1; i >= lo; --i) {
                ll x = value(i)/p;
                for (int j = 0; x >= p; ++j, x /= p) g[i] += powers[j]*(g[index(x)]-base)+powers[j+1];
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
}
