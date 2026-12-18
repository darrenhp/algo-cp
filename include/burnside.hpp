#pragma once
#include "modint.hpp"
#include <numeric>

namespace comb {
template <class M = mint> struct Burnside {
    // Number of colorings of a cycle up to rotation, optionally reflection.
    static M necklaces(int n, M colors, bool reflect = false) {
        assert(n > 0);
        M s = 0;
        for (int i = 0; i < n; ++i) s += colors.pow(std::gcd(n,i));
        if (!reflect) return s / n;
        if (n % 2) s += n * colors.pow(n/2+1);
        else s += (n/2) * (colors.pow(n/2) + colors.pow(n/2+1));
        return s / n / 2;
    }
};
} // namespace comb
