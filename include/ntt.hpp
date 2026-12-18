#pragma once
#include "modint.hpp"
#include <stdexcept>

namespace comb {
namespace detail {
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod);
}

template <class M = mint> struct NTT {
    using V = std::vector<M>;
    // Direct transforms need a prime field and an n-th root of unity.
    static bool supports(std::size_t n) {
        static const bool prime = [] {
            int p = M::mod();
            for (int d = 2; d <= p/d; ++d) if (p%d == 0) return false;
            return p >= 2;
        }();
        return prime && n && !(n & (n-1)) && (M::mod()-1)%n == 0;
    }
    static void transform(V &a, bool inverse = false) {
        if (!supports(a.size()))
            throw std::invalid_argument("NTT: unsupported modulus or transform length");
        int n = int(a.size());
        for (int i = 1, j = 0; i < n; ++i) {
            int b = n >> 1;
            while (j & b) j ^= b, b >>= 1;
            j ^= b;
            if (i < j) std::swap(a[i], a[j]);
        }
        // Stage h uses roots[h+j] = omega_(2h)^j. Inversion uses the
        // same forward transform, with frequency indices negated.
        static thread_local V roots{0,1};
        while (int(roots.size()) < n) {
            int h = int(roots.size());
            M w = M::primitive_root().pow((M::mod()-1)/(2*h));
            roots.resize(2*h);
            for (int j = h; j < 2*h; j += 2) {
                roots[j] = roots[j/2];
                roots[j+1] = roots[j/2]*w;
            }
        }
        for (int h = 1; h < n; h *= 2) {
            for (int i = 0; i < n; i += 2 * h) {
                for (int j = i; j < i + h; ++j) {
                    M x = a[j], y = roots[h+j-i] * a[j + h];
                    a[j] = x + y; a[j + h] = x - y;
                }
            }
        }
        if (inverse) {
            std::reverse(a.begin()+1,a.end());
            M scale = M(n).inv();
            for (M &x : a) x *= scale;
        }
    }
    static V multiply(V a, V b) {
        if (a.empty() || b.empty()) return {};
        if (a.size()+b.size()-1 > (1u<<30))
            throw std::length_error("NTT: result too long");
        int len = int(a.size()+b.size()-1);
        if (std::min(a.size(), b.size()) <= 24) {
            V c(len);
            for (int i = 0; i < int(a.size()); ++i)
                for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
            return c;
        }
        int n = 1;
        while (n < len) n *= 2;
        if (!supports(n)) {
            if (n > (1<<24)) throw std::length_error("CRT: need padded length <= 2^24");
            auto values = [](V &v) {
                std::vector<int> r;
                r.reserve(v.size());
                for (M x : v) r.push_back(x.val());
                V().swap(v);
                return r;
            };
            auto c = detail::crt_convolution(values(a),values(b),M::mod());
            return V(c.begin(),c.end());
        }
        a.resize(n); b.resize(n);
        if (a == b) {
            V().swap(b);
            transform(a);
            for (M &x : a) x *= x;
        } else {
            transform(a); transform(b);
            for (int i = 0; i < n; ++i) a[i] *= b[i];
        }
        transform(a, true);
        a.resize(len);
        return a;
    }
};
namespace detail {
template <int P> inline std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
    using M = ModInt<P>;
    auto c = NTT<M>::multiply({a.begin(),a.end()},{b.begin(),b.end()});
    std::vector<int> ans;
    for (M x : c) ans.push_back(x.val());
    return ans;
}
// Nonnegative residues, padded length <= 2^24. Reconstruct in mixed radix.
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod) {
    if (mod <= 0) throw std::invalid_argument("CRT: modulus must be positive");
    if (a.empty() || b.empty()) return {};
    if (a.size()+b.size()-1 > (1<<24))
        throw std::length_error("CRT: need padded length <= 2^24");
    for (auto *v : {&a,&b}) for (int &x : *v) {
        x %= mod;
        if (x < 0) x += mod;
    }
    constexpr int P = 167772161, Q = 469762049, R = 754974721;
    using B = ModInt<Q>;
    using C = ModInt<R>;
    auto x = residue<P>(a,b), y = residue<Q>(a,b), z = residue<R>(a,b);
    B u = B(P).inv();
    C v = (C(P)*Q).inv();
    for (int i = 0; i < int(x.size()); ++i) {
        int j = ((B(y[i])-x[i])*u).val();
        int k = ((C(z[i])-x[i]-C(P)*j)*v).val();
        x[i] = (x[i]+1LL*P*((j+1LL*Q*k)%mod))%mod;
    }
    return x;
}
} // namespace detail
} // namespace comb
