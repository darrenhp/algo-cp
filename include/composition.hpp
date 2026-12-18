#pragma once
#include "fps.hpp"

namespace comb {
// Kinoshita-Li via power projection and its transpose.
// Pack x^i y^j at i + (2*d+1)*j before multiplying polynomials of x-degree d.
template <class M = mint> struct Composition {
    using F = FPS<M>;
private:
    struct Layer {
        int d, h, stride;
        F neg, next;
        Layer(const F &q, int d, int h) : d(d), h(h), stride(2*d+1), neg(h*stride+d+1) {
            for (int j = 0; j <= h; ++j)
                for (int i = 0; i <= d; ++i)
                    neg[j*stride+i] = (i&1) ? -q[j*(d+1)+i] : q[j*(d+1)+i];
            F pos = neg;
            for (int j = 0; j <= h; ++j)
                for (int i = 1; i <= d; i+=2) pos[j*stride+i] = -pos[j*stride+i];
            F prod = pos * neg;
            for (int j = 0; j <= 2*h; ++j)
                for (int i = 0; i <= d; i+=2) next.push_back(prod[j*stride+i]);
        }
        // p has y-degree < h. Odd/even extraction halves x precision.
        F forward(const F &p) const {
            F a((h-1)*stride+d+1), r;
            for (int j = 0; j < h; ++j)
                for (int i = 0; i <= d; ++i) a[j*stride+i] = p[j*(d+1)+i];
            a = a * neg;
            for (int j = 0; j < 2*h; ++j)
                for (int i = d&1; i <= d; i+=2) r.push_back(a[j*stride+i]);
            return r;
        }
        F transpose(const F &p) const {
            F a((2*h-1)*stride+d+1), r;
            int k = 0;
            for (int j = 0; j < 2*h; ++j)
                for (int i = d&1; i <= d; i+=2) a[j*stride+i] = p[k++];
            a = a * neg.rev();
            for (int j = 0; j < h; ++j)
                for (int i = 0; i <= d; ++i) r.push_back(a[neg.len()-1+j*stride+i]);
            return r;
        }
    };
    static F apply(F p, const F &q, int d, int h, bool transposed) {
        if (!d) return p.pre(h); // Q(0,y)=1
        Layer layer(q,d,h);
        if (!transposed) p = layer.forward(p);
        F r = apply(std::move(p),layer.next,d/2,2*h,transposed);
        return transposed ? layer.transpose(r) : r;
    }
    static F denominator(const F &g, int n) {
        assert(n > 0 && !g.at_or_zero(0));
        F q(2*n);
        q[0] = 1;
        for (int i = 1; i < n; ++i) q[n+i] = -g.at_or_zero(i);
        return q;
    }
public:
    // Return [x^(n-1)] w(x) g(x)^i for 0 <= i < n, g(0)=0.
    static F project(F w, const F &g, int n) {
        if (!n) return {};
        return apply(w.pre(n),denominator(g,n),n-1,1,false).pre(n);
    }
    static F compose(F f, F g, int n) {
        if (!n) return {};
        if (g.at_or_zero(0)) {
            f = f.shift(g[0]);
            g[0] = 0;
        }
        return apply(f.pre(n),denominator(g,n),n-1,1,true).rev();
    }
    static F revert(const F &f, int n) {
        assert(!f.at_or_zero(0) && f.at_or_zero(1) && n < M::mod());
        if (n <= 1) return F(n);
        int d = n-1;
        F p = project({1},f,n), a(d);
        M scale = f[1].pow(-d);
        M::reserve(d);
        for (int k = 1; k <= d; ++k) a[d-k] = p[k]*d/M(k)*scale;
        F g = (a.log(d)*(-M(d).inv())).exp(d)*f[1].inv();
        g.insert(g.begin(),M(0));
        return g;
    }
};
} // namespace comb
