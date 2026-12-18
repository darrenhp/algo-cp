#pragma once
#include "modint.hpp"
#include <stdexcept>

namespace comb {
// Each Id has its own modulus. Discard all old values before changing it.
template <int Id = 0> class RuntimeMod {
    using M = RuntimeMod;
    inline static thread_local int p = 998244353;
    int v = 0;
public:
    static void set_mod(int m) {
        if (m < 2) throw std::invalid_argument("modulus must be >=2");
        p = m;
    }
    static int mod() { return p; }
    RuntimeMod(long long x = 0) : v(int(x%p)) { if (v < 0) v += p; }
    int val() const { return v; }
    explicit operator bool() const { return v != 0; }
    M operator-() const { return M(-v); }
    M &operator+=(M b) { v = v >= p-b.v ? v-(p-b.v) : v+b.v; return *this; }
    M &operator-=(M b) { if ((v -= b.v) < 0) v += p; return *this; }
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
        if (s >> x) a = x;
        return s;
    }
    std::optional<M> try_inv() const {
        long long a = v,b = p,x = 1,y = 0;
        while (b) {
            long long q = a/b;
            a -= q*b; std::swap(a,b);
            x -= q*y; std::swap(x,y);
        }
        return a == 1 ? std::optional<M>(M(x)) : std::nullopt;
    }
    M inv() const { return try_inv().value(); }
    M pow(long long k) const {
        M a = k < 0 ? inv() : *this, r = 1;
        for (auto e = k < 0 ? 0ULL-k : static_cast<unsigned long long>(k); e; e >>= 1, a *= a)
            if (e&1) r *= a;
        return r;
    }
};
} // namespace comb
