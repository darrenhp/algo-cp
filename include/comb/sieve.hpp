#pragma once
#include "modint.hpp"
#include <utility>

// 线性筛生成任意积性函数表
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
    // 在筛表 [1,n] 内返回按质数递增的 {质数,指数}，1 的分解为空。
    std::vector<std::pair<int,int>> factor_powers(int x) const {
        if (x < 1 || x > n) throw std::out_of_range("factor_powers");
        std::vector<std::pair<int,int>> out;
        while (x > 1) {
            int p = least[x], e = 0;
            do { x /= p; ++e; } while (x > 1 && least[x] == p);
            out.emplace_back(p,e);
        }
        return out;
    }
    const std::vector<int> &prime_list() const { return primes; }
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
    // 元素在 [0,n]，按各质数的最高幂合成最小公倍数。空输入为 1，含 0 为 0。
    template <class M = mint> M all_lcm(const std::vector<int> &a) const {
        std::vector<int> best(n+1,1);
        for (int x : a) {
            if (x < 0 || x > n) throw std::out_of_range("all_lcm");
            if (!x) return 0;
            while (x > 1) {
                int p = least[x], q = 1;
                do { q *= p; x /= p; } while (x > 1 && least[x] == p);
                if (q > best[p]) best[p] = q;
            }
        }
        M ans = 1;
        for (int p : primes) ans *= best[p];
        return ans;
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
}
