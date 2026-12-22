#pragma once
#include "fps.hpp"
#include <map>

// 多变量截断乘法与进位分层
namespace cp {
template <class M = mint> class MultiFPS {
    using F = FPS<M>;
    std::vector<int> shape, stride, color;
    int n = 1;
    void check(const F &a) const {
        if(a.len() != n) throw std::invalid_argument("MultiFPS: wrong coefficient count");
    }
public:
    explicit MultiFPS(std::vector<int> dims) : shape(std::move(dims)) {
        for (int d : shape) {
            if(d < 1) throw std::invalid_argument("MultiFPS: nonpositive dimension");
            if(n > (1<<29)/d) throw std::length_error("MultiFPS: box too large");
            stride.push_back(n); n *= d;
        }
        int k = ranks();
        color.resize(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < int(shape.size()); ++j)
                if(shape[j] > 1 && stride[j] > 1) color[i] = (color[i]+i/stride[j])%k;
    }
    int size() const { return n; }
    int ranks() const { return std::max(1,int(std::ranges::count_if(shape,[](int d){ return d > 1; }))); }
    int index(const std::vector<int> &exponents) const {
        if(exponents.size() != shape.size()) throw std::invalid_argument("MultiFPS: dimension mismatch");
        int r = 0;
        for (int i = 0; i < int(shape.size()); ++i) {
            if(exponents[i] < 0 || exponents[i] >= shape[i]) throw std::out_of_range("MultiFPS: exponent");
            r += exponents[i]*stride[i];
        }
        return r;
    }
    F multiply(const F &a, const F &b) const {
        check(a); check(b);
        int k = ranks(), len = 1;
        if(k == 1) return a.mul_pre(b,n);
        while (len < 2*n-1) len *= 2;
        bool direct = NTT<M>::supports(len);
        std::vector<F> x(k,F(direct ? len : n)), y = x;
        for (int i = 0; i < n; ++i) x[color[i]][i] = a[i], y[color[i]][i] = b[i];
        F out(n);
        if(!direct) {
            for (int i = 0; i < k; ++i) {
                for (int j = 0; j < k; ++j) {
                    F z = x[i].mul_pre(y[j],n);
                    for (int t = 0; t < n; ++t) if(color[t] == (i+j)%k) out[t] += z[t];
                }
            }
            return out;
        }
        for (int i = 0; i < k; ++i) NTT<M>::butterfly(x[i]), NTT<M>::butterfly(y[i]);
        F z(len);
        for (int r = 0; r < k; ++r) {
            std::ranges::fill(z,M(0));
            for (int i = 0; i < k; ++i) {
                const F &v = y[(r+k-i)%k];
                for (int j = 0; j < len; ++j) z[j] += x[i][j]*v[j];
            }
            NTT<M>::butterfly(z,true);
            for (int t = 0; t < n; ++t) if(color[t] == r) out[t] = z[t];
        }
        return out;
    }
    F inv(const F &a) const {
        check(a);
        F g(n); g[0] = a[0].inv();
        int degree = 0;
        for (int d : shape) degree += d-1;
        for (int h = 1; h <= degree; h *= 2) g = multiply(g,F{2}-multiply(a,g));
        return g;
    }
    // 按总次数做欧拉微分或其逆，常数项取 0。总次数须小于模数。
    F euler(F a, bool inverse = false) const {
        check(a);
        a[0] = M{};
        for (int i = 1; i < n; ++i) {
            int degree = 0;
            for (int j = 0; j < int(shape.size()); ++j)
                degree += i / stride[j] % shape[j];
            if (inverse) a[i] /= M(degree);
            else a[i] *= M(degree);
        }
        return a;
    }
    // 第一维变化最快，二维形状 {w,h} 的 x^i y^j 存放在 i+w*j。
    F log(const F &a) const {
        check(a);
        if (a[0] != M(1)) throw std::invalid_argument("对数要求常数项为 1");
        return euler(multiply(euler(a), inv(a)), true);
    }
    F exp(const F &a) const {
        check(a);
        if (a[0] != M{}) throw std::invalid_argument("指数要求常数项为 0");
        int degree = 0;
        for (int d : shape) degree += d-1;
        F g(n);
        g[0] = 1;
        for (int h = 1; h <= degree; h *= 2) {
            auto correction = a - log(g);
            correction[0] += M(1);
            g = multiply(g, correction);
        }
        return g;
    }
    // 非负整次幂允许常数项为零，零次幂定义为 1。
    F pow(F a, unsigned long long k) const {
        check(a);
        F g(n);
        g[0] = 1;
        while(k) {
            if(k&1) g = multiply(g,a);
            k >>= 1;
            if(k) a = multiply(a,a);
        }
        return g;
    }
    F divide(const F &p, const F &q) const { check(p); return multiply(p,inv(q)); }
};

template <class M = mint> struct MultiBostan {
    using Power = std::vector<long long>;
    using Terms = std::map<Power,M>;
    static M coeff(Terms p, Terms q, Power target) {
        Power zero(target.size());
        for (auto t : target) if(t < 0) throw std::invalid_argument("negative index");
        auto prune = [&](Terms &f) {
            for (auto it = f.begin(); it != f.end(); ) {
                const auto &e = it->first;
                if(e.size() != target.size()) throw std::invalid_argument("dimension mismatch");
                bool drop = !it->second;
                for (int i = 0; i < int(e.size()); ++i) {
                    if(e[i] < 0) throw std::invalid_argument("negative exponent");
                    if(e[i] > target[i]) drop = true;
                }
                if(drop) it = f.erase(it);
                else ++it;
            }
        };
        prune(p); prune(q);
        if(!q.contains(zero)) throw std::invalid_argument("missing denominator constant");
        auto section = [&](const Terms &a, int axis, int bit) {
            Terms r;
            Power e = zero;
            for (const auto &[u,x] : a) {
                for (const auto &[v,y] : q) {
                    if(((u[axis]^v[axis])&1) != bit) continue;
                    bool fits = true;
                    for (int i = 0; i < int(e.size()); ++i) {
                        if(u[i] > target[i]-v[i]) {
                            fits = false;
                            break;
                        }
                        e[i] = u[i]+v[i];
                    }
                    if(!fits) continue;
                    e[axis] /= 2;
                    r[e] += (v[axis]&1 ? -x : x)*y;
                }
            }
            prune(r);
            return r;
        };
        for (int axis = 0; axis < int(target.size()); ++axis) {
            while (target[axis]) {
                if(p.empty()) return 0;
                p = section(p,axis,target[axis]&1);
                q = section(q,axis,0);
                target[axis] /= 2;
            }
        }
        return p[zero]/q.at(zero);
    }
};
}
