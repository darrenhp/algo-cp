#pragma once
#include <cassert>
#include <vector>
#include <tuple>
#include <limits>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <type_traits>

// 素数幂模组合数
namespace cp {
// 运行时已知素数 p 和模数 q=p^e 时用 PrimePowerTable(p,q)，第二个参数是模数，不是指数。
// q ≤ table_limit 时建两张长度为 q 的表，否则逐项计算，适合 min(k,n−k) 较小的查询。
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
    // 返回 a 在模 q 下的逆元，要求 0 ≤ a < q 且 a 与 p 互素。
    int inverse(int a) const { return power(a,q-q/p-1); }
    // 求 C(n,k) mod q，n ≥ 0，k 不在 [0,n] 时返回 0。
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

// 编译期已知素数幂时使用，例如 PrimePower<2,8> 计算模 8 的组合数。
template <int P, int Q> struct PrimePower : PrimePowerTable {
    static_assert(P >= 2 && Q >= P);
    static constexpr int modulus = Q;
    PrimePower() : PrimePowerTable(P,Q) {}
    // 返回 n! 中质因子 P 的指数，n ≥ 0。
    static long long valuation(long long n) {
        long long r = 0;
        while (n) r += (n /= P);
        return r;
    }
};

// 运行时输入任意正 int 模数 m，每个对象独立。同一模数只需构造一次，可重复查询。
// cp::BinomialMod b(m, 1'000'000);  // 只为不超过一百万的素数幂建表，传 0 则完全不建表。
// auto ans = b.C(n, k);            // 换模数时重新构造对象，无需设置全局模数。
// 省略第二个参数会为所有素数幂建表，大模数请显式指定上限。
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
    // 合并各素数幂下的结果，返回 [0,m) 内的余数，m=1 时恒为 0。
    int C(long long n, long long k) const {
        long long r = 0;
        for (auto [w,table] : std::views::zip(weights,tables)) r = (r+1LL*w*table.C(n,k))%m;
        return int(r);
    }
};

// 编译期给出两两互素的 PrimePower，模数乘积须能用 long long 表示。
// 例如 ExLucas<PrimePower<2,8>, PrimePower<3,9>> 等价于运行时的 BinomialMod(72)。
template <class... Factors> struct ExLucas {
    std::tuple<Factors...> tables;
    long long C(long long n, long long k) const {
        long long x = 0, prod = 1;
        auto merge = [&](const auto &table) {
            constexpr int q = std::decay_t<decltype(table)>::modulus;
            assert(prod <= std::numeric_limits<long long>::max()/q);
            // 新结果为 x + prod*t，直接复用当前素数幂表的逆元接口。
            int a = int(prod % q);
            if (std::gcd(a, q) != 1) throw std::invalid_argument("ExLucas: moduli must be coprime");
            long long delta = table.C(n,k) - x % q;
            if (delta < 0) delta += q;
            long long t = delta * table.inverse(a) % q;
            x += prod*t;
            prod *= q;
        };
        std::apply([&](const auto &...table) { (merge(table),...); }, tables);
        return x;
    }
};
}
