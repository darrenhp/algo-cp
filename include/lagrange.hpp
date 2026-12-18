#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Lagrange {
    // T=x*phi(T). Return [x^n] T^k.
    static M coefficient(const FPS<M> &phi, int n, int k = 1) {
        assert(n >= 0 && k >= 0 && n < M::mod());
        if (!k || k > n) return n == k;
        return M(k) / n * phi.pre(n-k+1).pow(n,n-k+1)[n-k];
    }
};
} // namespace comb
