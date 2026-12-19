#pragma once
#include "modint.hpp"

namespace cp {
class Sieve {
    int n;
    std::vector<int> least, primes;
public:
    explicit Sieve(int bound) : n(bound) {
        if(n < 0 || n == std::numeric_limits<int>::max()) throw std::invalid_argument("sieve bound");
        least.resize(n+1);
        for (int i = 2; i <= n; ++i) {
            if(!least[i]) primes.push_back(i), least[i] = i;
            for (int p : primes) {
                if(p > least[i] || p > n/i) break;
                least[p*i] = p;
            }
        }
    }
    const std::vector<int> &prime_list() const { return primes; }
    // value(p,e,q) supplies f(q) for q=p^e. f(1)=1, index zero unused.
    template <class T, class PrimePower> std::vector<T> multiplicative(PrimePower value) const {
        std::vector<int> power(n+1), exponent(n+1);
        std::vector<T> f(n+1);
        if(n) f[1] = 1;
        for (int i = 2; i <= n; ++i) {
            int p = least[i], t = i/p;
            power[i] = least[t] == p ? power[t]*p : p;
            exponent[i] = least[t] == p ? exponent[t]+1 : 1;
            f[i] = f[i/power[i]]*value(p,exponent[i],power[i]);
        }
        return f;
    }
    std::vector<int> phi() const {
        return multiplicative<int>([](int p,int,int q){ return q-q/p; });
    }
    std::vector<int> mobius() const {
        return multiplicative<int>([](int,int e,int){ return e == 1 ? -1 : 0; });
    }
    template <class Visit> static void blocks(long long n, Visit visit) {
        if(n < 0) throw std::invalid_argument("negative block bound");
        for (long long l = 1; l <= n; ) {
            long long q = n/l, r = n/q;
            visit(l,r,q);
            if(r == n) break;
            l = r+1;
        }
    }
};
} // namespace cp
