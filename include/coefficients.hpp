#pragma once
#include "fps.hpp"
#include <stdexcept>

namespace cp {
template <class M = mint> struct Coefficients {
    using F = FPS<M>;
    using Matrix = std::vector<std::vector<M>>;
    // [x^target] product of sums x^(t*weight) for lo <= t <= hi.
    struct Factor { std::vector<int> weight; int lo,hi; };
    static M bounded(std::vector<int> target, const std::vector<Factor> &factors) {
        int d = int(target.size());
        for (int t : target) if(t < 0) return 0;
        for (const auto &f : factors) {
            if(int(f.weight.size()) != d || f.lo < 0 || f.hi < f.lo) throw std::invalid_argument("invalid factor");
            for (int j = 0; j < d; ++j) {
                if(f.weight[j] < 0) throw std::invalid_argument("negative weight");
                long long cost = 1LL*f.lo*f.weight[j];
                if(cost > target[j]) return 0;
                target[j] -= int(cost);
            }
        }
        std::size_t size = 1;
        std::vector<std::size_t> stride(d);
        for (int j = 0; j < d; ++j) {
            stride[j] = size;
            if(size > F().max_size()/(1ULL+target[j])) throw std::length_error("coefficient box");
            size *= 1ULL+target[j];
        }
        F a(size); a[0] = 1;
        for (const auto &f : factors) {
            int cap = f.hi-f.lo;
            std::size_t step = 0;
            for (int j = 0; j < d; ++j) if(f.weight[j]) {
                cap = std::min(cap,target[j]/f.weight[j]);
                if(!cap) break;
                step += stride[j]*f.weight[j];
            }
            if(!cap) continue;
            if(!step) { a *= M(1LL+cap); continue; }
            F b = a;
            for (std::size_t i = step; i < size; ++i) {
                int dist = std::numeric_limits<int>::max();
                for (int j = 0; j < d; ++j) if(f.weight[j])
                    dist = std::min(dist,int(i/stride[j]%(1ULL+target[j]))/f.weight[j]);
                if(dist) b[i] += b[i-step];
                if(dist > cap) b[i] -= a[i-step*(cap+1ULL)];
            }
            a.swap(b);
        }
        return a.back();
    }
    // Labeled assemblies. Inputs and outputs already include 1/n!.
    static F seq(const F &a, int n) {
        assert(!a.at_or_zero(0));
        return (F{1}-a).inv(n);
    }
    static F set(const F &a, int n) { return a.exp(n); }
    static F cycle(const F &a, int n) { return (F{1}-a).log(n)*M(-1); }
    // A Riordan array entry, [x^n]g(x)f(x)^k.
    static M riordan(const F &g, const F &f, int n, int k) {
        if(k < 0 || n < k) return 0;
        assert(!f.at_or_zero(0));
        return g.mul_pre(f.pow(k,n+1),n+1)[n];
    }
    // Coefficients of 1/Q on the diagonal, indexed by [x^i y^i].
    static F diagonal(const Matrix &q, int n) {
        if(q.empty() || q[0].empty()) throw std::invalid_argument("missing constant");
        M inv = q[0][0].inv();
        Matrix a(n+1,std::vector<M>(n+1));
        F r(n+1);
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= n; ++j) {
                M t = i == 0 && j == 0;
                for (int u = 0; u <= i && u < int(q.size()); ++u)
                    for (int v = !u; v <= j && v < int(q[u].size()); ++v) t -= q[u][v]*a[i-u][j-v];
                a[i][j] = t*inv;
            }
            r[i] = a[i][i];
        }
        return r;
    }
    // [x^r] prod_i (sum_j A[i][j] x[j])^r[i], MacMahon's master theorem.
    static M macmahon(const Matrix &a, const std::vector<int> &r) {
        int n = int(r.size());
        if(int(a.size()) != n) throw std::invalid_argument("expected square matrix");
        std::vector<std::size_t> stride(n);
        std::size_t size = 1;
        for (int i = 0; i < n; ++i) {
            if(int(a[i].size()) != n || r[i] < 0) throw std::invalid_argument("invalid dimensions");
            stride[i] = size;
            if(size > F().max_size()/(r[i]+1ULL)) throw std::length_error("state space too large");
            size *= r[i]+1ULL;
        }
        F f(size); f[0] = 1;
        for (int i = 0; i < n; ++i) {
            for (int t = 0; t < r[i]; ++t) {
                for (std::size_t s = size; s--;) if(f[s]) {
                    for (int j = 0; j < n; ++j) if(s/stride[j]%(r[j]+1ULL) < unsigned(r[j]))
                        f[s+stride[j]] += f[s]*a[i][j];
                    f[s] = 0;
                }
            }
        }
        return f.back();
    }
    // Lagrange-Good for U=x*phi(V), V=y*psi(U). Extract [x^n y^m]U^a V^b.
    static M good(const F &phi, const F &psi, int n, int m, int a, int b) {
        assert(a >= 0 && b >= 0);
        if(n < a || m < b) return 0;
        int i = n-a, j = m-b;
        M ans = phi.pow(n,j+1)[j]*psi.pow(m,i+1)[i];
        if(i && j) ans -= phi.pow(n-1,j).mul_pre(phi.diff(),j)[j-1]*
                           psi.pow(m-1,i).mul_pre(psi.diff(),i)[i-1];
        return ans;
    }
    // Increasing runs with given weights, returned as ordinary counts.
    static F increasing_runs(F weights, int n) {
        weights.resize(n+1);
        weights[0] = 1;
        F b = weights.inv(n+1); for (int i = 0; i <= n; ++i) b[i] *= M::ifac(i);
        F f = b.inv(n+1); for (int i = 0; i <= n; ++i) f[i] *= M::fac(i);
        return f;
    }
};
} // namespace cp
