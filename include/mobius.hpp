#pragma once
#include "modint.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

namespace comb {
struct Mobius {
    std::vector<int> mu, prefix;
    explicit Mobius(int n) : mu(n+1), prefix(n+1) {
        if(n) mu[1] = 1;
        // Reuse the future prefix slots as composite flags.
        std::vector<int> primes;
        for (int i = 1; i <= n; ++i) {
            if(i > 1 && !prefix[i]) primes.push_back(i), mu[i] = -1;
            prefix[i] = prefix[i-1]+mu[i];
            if(i == 1) continue;
            for (int p : primes) {
                if(p > n/i) break;
                prefix[i*p] = 1;
                if(i%p == 0) break;
                mu[i*p] = -mu[i];
            }
        }
    }
    // 1 <= x <= a, 1 <= y <= b, gcd(x,y) = g
    long long pairs(int a, int b, int g = 1) const {
        assert(g > 0 && a >= 0 && b >= 0);
        a /= g; b /= g;
        assert(std::min(a,b) < int(prefix.size()));
        long long ans = 0;
        for (int l = 1, r; l <= std::min(a,b); l = r+1) {
            r = std::min(a/(a/l), b/(b/l));
            ans += 1LL * (prefix[r]-prefix[l-1]) * (a/l) * (b/l);
        }
        return ans;
    }
    // Words with least period n, alphabet of size colors.
    template <class M> M primitive_words(int n, M colors) const {
        assert(n > 0 && n < int(mu.size()));
        M ans = 0;
        for (int i = 1; i <= n/i; ++i) if(n%i == 0) {
            ans += mu[i]*colors.pow(n/i);
            if(i != n/i) ans += mu[n/i]*colors.pow(i);
        }
        return ans;
    }
};
} // namespace comb
