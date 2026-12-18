#pragma once
#include "ntt.hpp"

namespace comb {
struct Convolution {
    template <int P> static std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
        using M = ModInt<P>;
        auto c = NTT<M>::multiply({a.begin(),a.end()},{b.begin(),b.end()});
        std::vector<int> ans;
        for (M x : c) ans.push_back(x.val());
        return ans;
    }
    // Nonnegative residues, padded length <= 2^24. Reconstruct in mixed radix.
    static std::vector<int> any(std::vector<int> a, std::vector<int> b, int mod) {
        assert(mod > 0 && a.size()+b.size() <= (1<<24)+1);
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
    using Matrix = std::vector<std::vector<mint>>;
    static Matrix bivariate(const Matrix &a, const Matrix &b) {
        if (a.empty() || b.empty() || a[0].empty() || b[0].empty()) return {};
        int w = int(a[0].size()+b[0].size()-1);
        auto pack = [w](const Matrix &m) {
            std::vector<mint> f((m.size()-1)*w+m[0].size());
            for (int i = 0; i < int(m.size()); ++i) {
                assert(m[i].size() == m[0].size());
                std::copy(m[i].begin(),m[i].end(),f.begin()+i*w);
            }
            return f;
        };
        auto c = NTT<>::multiply(pack(a),pack(b));
        Matrix r;
        for (int i = 0; i < int(c.size()); i += w) r.emplace_back(c.begin()+i,c.begin()+i+w);
        return r;
    }
};
} // namespace comb
