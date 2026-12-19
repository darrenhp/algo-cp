#pragma once
#include "recurrence.hpp"

namespace cp {
// p[0](i) a_i + ... + p[r](i) a_{i-r} = 0 from i = initial.size().
template <class M = mint> struct Holonomic {
    using F = FPS<M>;
    using Matrix = std::vector<std::vector<F>>;
    // B(x,h) = A(x+h-1)...A(x). h must be a power of two.
    static Matrix block(Matrix a, int h) {
        int r = int(a.size());
        if(h <= 0 || (h&(h-1))) throw std::invalid_argument("block length");
        for (const auto &row : a) if(int(row.size()) != r) throw std::invalid_argument("square matrix required");
        for (int len = 1; len < h; len *= 2) {
            Matrix b(r,std::vector<F>(r));
            for (int i = 0; i < r; ++i) {
                for (int k = 0; k < r; ++k) if(!a[i][k].empty()) {
                    F left = a[i][k].shift(len);
                    for (int j = 0; j < r; ++j) if(!a[k][j].empty()) b[i][j] += left*a[k][j];
                }
            }
            a.swap(b);
        }
        return a;
    }
    static M nth(const F &initial, std::vector<F> p, long long n) {
        int r = int(p.size())-1, start = initial.len();
        if(n < 0 || r < 1 || r > start) throw std::invalid_argument("invalid recurrence");
        if(n < start) return initial[n];
        int d = 0;
        for (auto &f : p) {
            f.trim();
            d = std::max(d,f.deg());
        }
        if(!d) {
            F c(r);
            for (int j = 0; j < r; ++j) c[j] = -p[j+1].at_or_zero(0)/p[0].at_or_zero(0);
            return Recurrence<M>::nth(F(initial.end()-r,initial.end()),c,n-(start-r));
        }
        long long steps = n-start+1;
        int h = 1;
        while (h < (1<<29) && 1LL*h*h < steps/d) h *= 2;
        if(steps/h >= (1<<29) || 1LL*d*h >= std::min(M::mod(),1<<29))
            throw std::length_error("Holonomic: block degree or count too large");
        int count = int(steps/h);
        Matrix a(r,std::vector<F>(r));
        for (int j = 0; j < r; ++j) a[0][j] = p[j+1]*M(-1);
        for (int i = 1; i < r; ++i) a[i][i-1] = p[0];
        a = block(std::move(a),h);
        F den = block({{p[0]}},h)[0][0], points(count);
        for (int i = 0; i < count; ++i) points[i] = start+1LL*i*h;
        ProductTree<M> tree(points);
        for (auto &row : a)
            for (F &f : row) f = tree.eval(f);
        den = tree.eval(den);
        F v(initial.rbegin(),initial.rbegin()+r), w(r);
        M scale = 1;
        for (int t = 0; t < count; ++t) {
            std::fill(w.begin(),w.end(),M(0));
            for (int i = 0; i < r; ++i)
                for (int j = 0; j < r; ++j) w[i] += a[i][j][t]*v[j];
            v.swap(w); scale *= den[t];
        }
        for (long long t = 1LL*h*count; t < steps; ++t) {
            M x = start+t, q = p[0].eval(x);
            w[0] = 0;
            for (int j = 0; j < r; ++j) w[0] -= p[j+1].eval(x)*v[j];
            for (int i = 1; i < r; ++i) w[i] = q*v[i-1];
            v.swap(w); scale *= q;
        }
        if(!scale) throw std::domain_error("Holonomic: singular leading coefficient");
        return v[0]/scale;
    }
};
} // namespace cp
