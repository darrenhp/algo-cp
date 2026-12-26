#pragma once
#include "modint.hpp"
#include <cmath>
#include <map>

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
    // 在 0 和所有不同的 floor(n/i) 上存储前缀和。prefix(x) 返回下标 1 到 x 的和。
    template <class Prefix> Table prefix_table(Prefix prefix) const {
        Table f(end);
        for (int i=1;i<end;i++) f[i]=prefix(value(i));
        return f;
    }
    // H=F*G 的狄利克雷卷积前缀表。按双曲线两侧枚举，O(n^(3/4))。
    Table dirichlet(const Table &f,const Table &g) const {
        assert(int(f.size())==end && int(g.size())==end);
        return prefix_table([&](ll x) {
            ll k=0;
            M ans=0;
            while ((k+1)*(k+1)<=x) {
                ++k;
                int j=index(x/k);
                ans+=(f[k]-f[k-1])*g[j]+(g[k]-g[k-1])*f[j];
            }
            return ans-f[k]*g[k];
        });
    }
    // 给定 H 和 F，反求 G。要求 f(1) 可逆或能精确整除。
    Table dirichlet_div(const Table &h,const Table &f) const {
        assert(int(f.size())==end && int(h.size())==end);
        Table g(end);
        if(!n) return g;
        assert(f[1]!=0);
        g[1]=h[1]/f[1];
        for(int i=2;i<end;i++){
            ll x=value(i),k=1;
            M ans=h[i]-g[1]*f[i];
            while((k+1)*(k+1)<=x){
                ++k;
                int j=index(x/k);
                ans-=(f[k]-f[k-1])*g[j]+(g[k]-g[k-1])*f[j];
            }
            g[i]=(ans+f[k]*g[k])/f[1];
        }
        return g;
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
    // d 为 4 或 6，按余数 +1、−1 返回两张前缀表。sum=true 求和，否则计数。
    // 可查询点沿用 at 的整除分块端点，要求 2 可逆或 M 可做精确整除。
    std::pair<Table,Table> residue_classes(int d, bool sum = false) const {
        assert(d == 4 || d == 6);
        auto prefix = [&](ll x, int r) -> M {
            ll k = (x + d - r) / d;
            return sum ? M(k) * (M(r) + M(d/2)*M(k-1)) : M(k);
        };
        // 两个剩余类的和与差分别是主特征和实特征，均为完全积性。
        auto a=sieve([&](ll x){return prefix(x,1)+prefix(x,d-1);});
        auto b=sieve([&](ll x){return prefix(x,1)-prefix(x,d-1);});
        for(int i=0;i<end;++i){
            M u=(a[i]+b[i])/2;
            b[i]=a[i]-u;
            a[i]=u;
        }
        return {std::move(a),std::move(b)};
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
    // 统计闭区间 [1,n] 内各质因子指数类型的出现次数。例如 12 与 18 同属 {2,1}，1 对应空向量。
    // 用 Min25<long long> 得到精确计数。模整数版本只保留取模后非零的项。
    // 题型参考并致谢 maspypy/library/nt/count_by_factor_type.hpp。
    std::map<std::vector<int>, M> count_by_factor_type() const {
        std::map<std::vector<int>, M> ans;
        if (!n) return ans;
        ans[{}] = 1;
        auto pi = affine(1, 0);
        std::vector<int> type;
        // 已选质数严格递增。剩余乘积至多为 limit，下一质数从 primes[first] 开始。
        auto visit = [&](auto &&self, ll limit, int first) -> void {
            // 最大质数只出现一次时，整批计入，不逐个枚举大质数。
            M singles = at(pi, limit) - M(first);
            if (singles != M(0)) {
                type.push_back(1);
                ans[type] += singles;
                type.pop_back();
            }
            for (int i = first; i < int(primes.size()); ++i) {
                ll p = primes[i];
                if (p * p > limit) break;
                ll rest = limit / p;
                for (int e = 1; rest; ++e, rest /= p) {
                    // 插入指数 e，保持降序。末项为 p 的一次幂的情形已经计入 singles。
                    int pos = int(type.size());
                    while (pos && type[pos - 1] < e) --pos;
                    type.insert(type.begin() + pos, e);
                    if (e > 1) ans[type] += 1;
                    if (rest > p) self(self, rest, i + 1);
                    type.erase(type.begin() + pos);
                }
            }
        };
        visit(visit, n, 0);
        std::erase_if(ans, [](const auto &item) { return item.second == M(0); });
        return ans;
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
