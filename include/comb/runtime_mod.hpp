#pragma once
#include "modint.hpp"
#include <stdexcept>

// 动态模整数。每个编号独立保存模数，切换模数后旧值失效。
namespace cp {
template <int Id = 0> class RuntimeMod {
    using M = RuntimeMod;
    inline static thread_local int p = 998244353;
    int v = 0;
public:
    static void set_mod(int m) {
        if(m < 2) throw std::invalid_argument("modulus must be >=2");
        p = m;
    }
    static int mod() { return p; }
    RuntimeMod(long long x = 0) : v(int(x%p)) { if(v < 0) v += p; }
    template <std::unsigned_integral T> requires (sizeof(T) >= 8)
    RuntimeMod(T x) : v(int(x%p)) {}
    static M decimal(std::string_view s) { return detail::parse_decimal<M>(s); }
    int val() const { return v; }
    explicit operator bool() const { return v != 0; }
    M operator-() const { return M(-v); }
    M &operator+=(M b) { v = detail::add_mod(v,b.v,p); return *this; }
    M &operator-=(M b) { v = detail::sub_mod(v,b.v,p); return *this; }
    M &operator*=(M b) { v = int(1LL*v*b.v%p); return *this; }
    M &operator/=(M b) { return *this *= b.inv(); }
    friend M operator+(M a, M b) { return a += b; }
    friend M operator-(M a, M b) { return a -= b; }
    friend M operator*(M a, M b) { return a *= b; }
    friend M operator/(M a, M b) { return a /= b; }
    friend bool operator==(M a, M b) { return a.v == b.v; }
    friend bool operator!=(M a, M b) { return a.v != b.v; }
    friend std::ostream &operator<<(std::ostream &s, M a) { return s << a.v; }
    friend std::istream &operator>>(std::istream &s, M &a) {
        long long x;
        if(s >> x) a = x;
        return s;
    }
    std::optional<M> try_inv() const { return detail::inverse_mod(*this); }
    M pow(long long k) const { return detail::signed_power(*this,k); }
    static std::vector<M> batch_inv(const std::vector<M> &a) { return detail::batch_inverse(a); }
    // 当前模数必须是质数。返回较小非负平方根，无解返回空。
    std::optional<M> sqrt() const {
        if (!detail::prime(p)) throw std::invalid_argument("sqrt: prime modulus required");
        return detail::prime_sqrt(*this);
    }
    M inv() const { return try_inv().value(); }
};
}
