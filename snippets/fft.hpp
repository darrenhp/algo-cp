#ifndef CP_COMB_FFT_HPP
#define CP_COMB_FFT_HPP
#include <algorithm>
#include <complex>
#include <vector>
#include <cassert>
#include <cmath>

namespace comb {
template <class Real = double> struct FFT {
    using C = std::complex<Real>;
    static void transform(std::vector<C> &a, bool inverse = false) {
        int n = int(a.size());
        assert(n > 0 && !(n&(n-1)));
        for (int i = 1, j = 0; i < n; ++i) {
            int b = n/2;
            while (j&b) j ^= b, b /= 2;
            j ^= b;
            if (i < j) std::swap(a[i],a[j]);
        }
        for (int h = 1; h < n; h *= 2) {
            Real angle = std::acos(Real(-1))*(inverse ? -1 : 1)/h;
            for (int j = 0; j < h; ++j) {
                C w = std::polar(Real(1),angle*j);
                for (int i = j; i < n; i += 2*h) {
                    C t = a[i+h]*w;
                    a[i+h] = a[i]-t;
                    a[i] += t;
                }
            }
        }
        if (inverse) for (C &x : a) x /= Real(n);
    }
    static std::vector<Real> multiply(const std::vector<Real> &a, const std::vector<Real> &b) {
        if (a.empty() || b.empty()) return {};
        int size = int(a.size()+b.size()-1), n = 1;
        while (n < size) n *= 2;
        std::vector<C> x(n), y(n);
        std::copy(a.begin(),a.end(),x.begin());
        std::copy(b.begin(),b.end(),y.begin());
        transform(x); transform(y);
        for (int i = 0; i < n; ++i) x[i] *= y[i];
        transform(x,true);
        std::vector<Real> r(size);
        for (int i = 0; i < size; ++i) r[i] = x[i].real();
        return r;
    }
};
} // namespace comb
#endif
