#pragma once
#include "ntt.hpp"

namespace comb {
struct Convolution {
    template <int P> static std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
        return detail::residue<P>(a,b);
    }
    static std::vector<int> any(std::vector<int> a, std::vector<int> b, int mod) {
        return detail::crt_convolution(std::move(a),std::move(b),mod);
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
