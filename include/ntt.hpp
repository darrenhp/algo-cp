#pragma once
#include <bit>
#include "modint.hpp"
#include <stdexcept>

namespace cp {
namespace detail {
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod);
}

template <class M = mint> struct NTT {
    using V = std::vector<M>;
    // Direct transforms need a prime field and an n-th root of unity.
    static bool supports(std::size_t n) {
        static constexpr bool prime = detail::prime(M::mod());
        return prime && std::has_single_bit(n) && (M::mod()-1)%n == 0;
    }
    // Forward DIF emits bit-reversed frequencies. Inverse DIT consumes
    // them in that order, avoiding permutations inside convolutions.
    static void butterfly(V &a, bool inverse = false) {
        if(!supports(a.size())) throw std::invalid_argument("NTT: unsupported modulus or transform length");
        int n = int(a.size());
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
        if(!inverse) {
            for (int h = n/2; h; h /= 2) {
                for (int i = 0; i < n; i += 2*h) {
                    for (int j = i; j < i+h; ++j) {
                        M x = a[j], y = a[j+h];
                        a[j] = x+y;
                        a[j+h] = (x-y)*roots[h+j-i];
                    }
                }
            }
            return;
        }
        for (int h = 1; h < n; h *= 2) {
            for (int i = 0; i < n; i += 2 * h) {
                for (int j = i; j < i + h; ++j) {
                    M x = a[j], y = roots[h+j-i] * a[j + h];
                    a[j] = x + y;
                    a[j + h] = x - y;
                }
            }
        }
        std::ranges::reverse(a | std::views::drop(1));
        M scale = M(n).inv();
        for (M &x : a) x *= scale;
    }
    // Public point values are always in natural frequency order.
    static void transform(V &a, bool inverse = false) {
        if(!supports(a.size())) throw std::invalid_argument("NTT: unsupported modulus or transform length");
        if(!inverse) butterfly(a);
        int n = int(a.size());
        for (int i = 1, j = 0; i < n; ++i) {
            int b = n >> 1;
            while (j & b) j ^= b, b >>= 1;
            j ^= b;
            if(i < j) std::swap(a[i], a[j]);
        }
        if(inverse) butterfly(a,true);
    }
    // Natural-order n-point evaluations -> 2n, assuming degree < n.
    static V doubling(const V &values) {
        if(!supports(2*values.size())) throw std::invalid_argument("doubling: unsupported length");
        int n = int(values.size());
        V odd = values, out(2*n); transform(odd,true);
        M w = M::primitive_root().pow((M::mod()-1)/(2*n)), t = 1;
        for (auto &x : odd) x *= t, t *= w;
        transform(odd);
        for (int i = 0; i < n; ++i) out[2*i] = values[i], out[2*i+1] = odd[i];
        return out;
    }
    // Fixed left operand. Cache a transform only when the modulus supports it.
    class Kernel {
        V data;
        int len, cap;
        bool fast;
    public:
        Kernel(V a, int max_length) : data(std::move(a)), len(int(data.size())), cap(max_length), fast(false) {
            if(cap < 0 || 1LL*len+cap > (1LL<<30)) throw std::invalid_argument("kernel: invalid length");
            if(std::min(len,cap) <= 24) return;
            int n = 1;
            while (n < len+cap-1) n *= 2;
            fast = supports(n);
            if(fast) {
                data.resize(n);
                butterfly(data);
            }
        }
        V operator()(V b) const {
            if(int(b.size()) > cap) throw std::length_error("kernel: operand too long");
            if(!fast || b.empty()) return multiply(data,std::move(b));
            int size = len+int(b.size())-1;
            b.resize(data.size()); butterfly(b);
            for (int i = 0; i < int(b.size()); ++i) b[i] *= data[i];
            butterfly(b,true); b.resize(size);
            return b;
        }
    };
private:
    static void cyclic_product(V &a, V &b, int n) {
        a.resize(n); b.resize(n);
        if(a == b) {
            V().swap(b);
            butterfly(a);
            for (M &x : a) x *= x;
        } else {
            butterfly(a); butterfly(b);
            for (int i = 0; i < n; ++i) a[i] *= b[i];
        }
        butterfly(a,true);
    }
public:
    // Coefficients min(lenA,lenB)-1 through max(lenA,lenB)-1 of A*B.
    static V middle_product(V a, V b) {
        if(a.empty() || b.empty()) return {};
        if(a.size() > b.size()) a.swap(b);
        if(b.size() > (1u<<30)) throw std::length_error("NTT: result too long");
        int l = int(a.size())-1, r = int(b.size()), n = 1;
        while (n < r) n *= 2;
        // Wraparound stops at degree l-1.
        if(l >= 24 && supports(n)) cyclic_product(a,b,n);
        else a = multiply(std::move(a),std::move(b));
        return V(a.begin()+l,a.begin()+r);
    }
    static V multiply(V a, V b) {
        if(a.empty() || b.empty()) return {};
        if(a.size()+b.size()-1 > (1u<<30)) throw std::length_error("NTT: result too long");
        int len = int(a.size()+b.size()-1);
        if(std::min(a.size(), b.size()) <= 24) {
            V c(len);
            for (int i = 0; i < int(a.size()); ++i)
                for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
            return c;
        }
        int n = 1;
        while (n < len) n *= 2;
        if(!supports(n)) {
            if(n > (1<<24)) throw std::length_error("CRT: need padded length <= 2^24");
            auto values = [](V &v) {
                std::vector<int> r; r.reserve(v.size());
                for (M x : v) r.push_back(x.val());
                V().swap(v);
                return r;
            };
            auto c = detail::crt_convolution(values(a),values(b),M::mod());
            return V(c.begin(),c.end());
        }
        cyclic_product(a,b,n);
        a.resize(len);
        return a;
    }
};
namespace detail {
template <int P> inline std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
    using M = ModInt<P>;
    auto c = NTT<M>::multiply({a.begin(),a.end()},{b.begin(),b.end()});
    std::vector<int> ans; for (M x : c) ans.push_back(x.val());
    return ans;
}
// Nonnegative residues, padded length <= 2^24. Reconstruct in mixed radix.
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod) {
    if(mod <= 0) throw std::invalid_argument("CRT: modulus must be positive");
    if(a.empty() || b.empty()) return {};
    if(a.size()+b.size()-1 > (1<<24)) throw std::length_error("CRT: need padded length <= 2^24");
    for (auto *v : {&a,&b}) {
        for (int &x : *v) {
            x %= mod;
            if(x < 0) x += mod;
        }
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
} // namespace cp
