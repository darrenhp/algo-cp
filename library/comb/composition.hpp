#pragma once
#include "fps.hpp"

// 二元 Bostan–Mori 与幂投影
namespace cp {
template <class M = mint> struct Composition {
    using F = FPS<M>;
private:
    struct Layer {
        int d, h, stride;
        F neg, next;
        Layer(const F &q, int d, int h) : d(d), h(h), stride(2*d+1), neg(h*stride+d+1) {
            for (int j = 0; j <= h; ++j)
                for (int i = 0; i <= d; ++i) neg[j*stride+i] = (i&1) ? -q[j*(d+1)+i] : q[j*(d+1)+i];
            F pos = neg;
            for (int j = 0; j <= h; ++j)
                for (int i = 1; i <= d; i+=2) pos[j*stride+i] = -pos[j*stride+i];
            F prod = std::move(pos)*neg;
            next.reserve((2*h+1)*(d/2+1));
            for (int j = 0; j <= 2*h; ++j)
                for (int i = 0; i <= d; i+=2) next.push_back(prod[j*stride+i]);
        }
        F forward(const F &p) const {
            F a((h-1)*stride+d+1), r;
            for (int j = 0; j < h; ++j)
                for (int i = 0; i <= d; ++i) a[j*stride+i] = p[j*(d+1)+i];
            a *= neg;
            for (int j = 0; j < 2*h; ++j)
                for (int i = d&1; i <= d; i+=2) r.push_back(a[j*stride+i]);
            return r;
        }
        F transpose(const F &p) const {
            F a((2*h-1)*stride+d+1), r;
            int k = 0;
            for (int j = 0; j < 2*h; ++j)
                for (int i = d&1; i <= d; i+=2) a[j*stride+i] = p[k++];
            a *= neg.rev();
            for (int j = 0; j < h; ++j)
                for (int i = 0; i <= d; ++i) r.push_back(a[neg.len()-1+j*stride+i]);
            return r;
        }
    };
    static F apply(F p, F q, int d, int h, bool transposed) {
        while (d) {
            Layer layer(q,d,h);
            F().swap(q);
            if(transposed) {
                F r = apply(std::move(p),std::move(layer.next),d/2,2*h,true);
                return layer.transpose(r);
            }
            p = layer.forward(p);
            q = std::move(layer.next);
            d /= 2; h *= 2;
        }
        p.resize(h);
        return p;
    }
    static F denominator(const F &g, int n) {
        if(n <= 0 || g.at_or_zero(0)) throw std::invalid_argument("project: expected g(0)=0");
        F q(2*n); q[0] = 1;
        for (int i = 1; i < n; ++i) q[n+i] = -g.at_or_zero(i);
        return q;
    }
public:
    static F project(F w, const F &g, int n) {
        if(!n) return {};
        return apply(w.pre(n),denominator(g,n),n-1,1,false).pre(n);
    }
    static F compose(F f, F g, int n) {
        if(!n) return {};
        if(g.at_or_zero(0)) {
            f = f.shift(g[0]);
            g[0] = 0;
        }
        return apply(f.pre(n),denominator(g,n),n-1,1,true).rev();
    }
    static F revert(const F &f, int n) {
        if(n < 0 || f.at_or_zero(0) || !f.at_or_zero(1) || n >= M::mod()) throw std::invalid_argument("revert: invalid series or precision");
        if(n <= 1) return F(n);
        int d = n-1;
        F p = project({1},f,n), a(d);
        M scale = f[1].pow(-d);
        M::reserve(d);
        for (int k = 1; k <= d; ++k) a[d-k] = p[k]*d/M(k)*scale;
        F g = (a.log(d)*(-M(d).inv())).exp(d)*f[1].inv(); g.insert(g.begin(),M(0));
        return g;
    }
};
}
