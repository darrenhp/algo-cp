#pragma once
#include <limits>
#include <stdexcept>

#include <utility>
#include <vector>
#include <cassert>
namespace cp {
struct Bezout {
    __int128 gcd, x, y;
};
inline Bezout ext_gcd(long long a, long long b) {
    Bezout u{a, 1, 0}, v{b, 0, 1};
    while (v.gcd) {
        auto q = u.gcd / v.gcd;
        Bezout r{u.gcd % v.gcd, u.x - q * v.x, u.y - q * v.y};
        u = v;
        v = r;
    }
    return u.gcd < 0 ? Bezout{-u.gcd, -u.x, -u.y} : u;
}

// Garner 重建后只返回模 target 的值。输入模数两两互素，target>0，无需与输入互素。
// 输入每项为 {余数,模数}，模数至少为 2。中间不存所有模数的乘积，O(n²+n log m)。
inline long long garner(const std::vector<std::pair<long long,long long>>&eq,long long target) {
    assert(target>0);
    int n=eq.size();
    std::vector<long long> base(n+1,1), val(n+1);
    for(int i=0;i<n;++i){
        auto [r,m]=eq[i];
        assert(m>=2);
        auto [g,x,y]=ext_gcd(base[i],m);
        if(g!=1) throw std::invalid_argument("garner: non-coprime moduli");
        __int128 c=((__int128(r)-val[i])%m*x%m+m)%m;
        for(int j=i+1;j<=n;++j){
            long long d=j==n?target:eq[j].second;
            val[j]=(val[j]+c*base[j])%d;
            base[j]=__int128(base[j])*m%d;
        }
    }
    return val[n];
}
// 维护 x ≡ residue (mod period)。add 追加 ax ≡ b (mod m)，无解时保持原状态。
struct Congruence {
    long long residue = 0, period = 1;

    bool add(long long a, long long b, long long m) {
        if (m <= 0) throw std::invalid_argument("nonpositive modulus");
        using I = __int128;
        auto [g, inv, unused] = ext_gcd(I(a) * period % m, m);
        I rhs = (I(b) - I(a) * residue) % m;
        if (rhs % g) return false;
        I step = m / g, next = step * period;
        if (next > std::numeric_limits<long long>::max()) throw std::overflow_error("period");
        I k = (rhs / g * inv % step + step) % step;
        residue += period * k;
        period = next;
        return true;
    }
    bool merge(long long r, long long m) { return add(1, r, m); }
};
// m > 0，逆元取 [0,m)，无解返回 -1。
inline long long mod_inverse(long long a, long long m) {
    Congruence c;
    if (!c.add(a, 1, m)) return -1;
    return c.residue;
}
}
