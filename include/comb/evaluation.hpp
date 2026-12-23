#pragma once
#include "fps.hpp"

// Chirp-Z 几何点求值
namespace cp {
template <class M = mint> struct Evaluation : ProductTree<M> {
    using F = FPS<M>;
    using ProductTree<M>::ProductTree;
    explicit Evaluation(std::initializer_list<M> x) : ProductTree<M>(F(x)) {}
    // 转置范德蒙德乘法。返回 y[k]=Σ w[i]·x[i]^k，0≤k<n，允许重复节点。
    F transpose(const F& w) const {
        int n=this->n;
        assert(w.len()==n);
        if(!n)return {};
        std::vector<F> num(2*n);
        for(int i=0;i<n;i++) num[n+i]={w[i]};
        // 分子按降幂存储，保留每一层的零系数，兼容取值点 0。
        for(int i=n-1;i;i--){
            num[i]=num[2*i]*this->tree[2*i+1]+num[2*i+1]*this->tree[2*i];
            num[i].resize(this->tree[i].len()-1);
        }
        return (num[1].rev()*this->tree[1].rev().inv(n)).pre(n);
    }
    // 由前 n 个矩恢复权值，节点须两两不同。两种转置运算均为 O(M(n) log n)。
    F transpose_inverse(const F& y) const {
        int n=this->n;
        assert(y.len()==n);
        if(!n)return {};
        const F& p=this->tree[1];
        auto num=this->eval((y*p.rev()).pre(n).rev());
        auto den=this->eval(p.diff());
        for(int i=0;i<n;i++){
            assert(den[i]!=0);
            num[i]/=den[i];
        }
        return num;
    }
    // 求 f(x)=Σ b[i]·∏_{j<i}(x−p[j])。允许重复节点，p 的长度至少为 f 的系数个数。
    // 按连续下标建乘积树，向右递归传商，向左传余式，O(M(n) log n)。
    static F newton_basis(F f,const std::vector<M>&p) {
        int n=p.size();
        assert(f.len()<=n);
        if(!n) return {};
        F b(n);
        std::vector<F> prod(4*n);
        auto build=[&](auto&& self,int u,int l,int r)->void{
            if(l+1==r){prod[u]={-p[l],1};return;}
            int m=(l+r)/2;
            self(self,2*u,l,m);self(self,2*u+1,m,r);
            prod[u]=prod[2*u]*prod[2*u+1];
        };
        auto visit=[&](auto&& self,int u,int l,int r,F a)->void{
            if(l+1==r){b[l]=a.at_or_zero(0);return;}
            int m=(l+r)/2;
            auto [q,rem]=a.divmod(prod[2*u]);
            self(self,2*u,l,m,std::move(rem)); self(self,2*u+1,m,r,std::move(q));
        };
        build(build,1,0,n);visit(visit,1,0,n,std::move(f));return b;
    }
    // f(a*q^i), i=0..m-1
    static F geometric(F f, M a, M q, int m) {
        int n = f.len();
        if(!m || !n) return F(m);
        if(!q) {
            F y(m,f[0]); y[0] = f.eval(a);
            return y;
        }
        F b(n+m-1,1), inv(n+m-1,1);
        M t = 1, u = 1, qi = q.inv();
        for (int i = 1; i < b.len(); ++i) {
            b[i] = b[i-1]*t; inv[i] = inv[i-1]*u;
            t *= q; u *= qi;
        }
        t = 1;
        for (int i = 0; i < n; ++i, t *= a) f[i] *= t*inv[i];
        F c = f.rev()*b, y(m); for (int i = 0; i < m; ++i) y[i] = c[n-1+i]*inv[i];
        return y;
    }
    static F to_falling(const F &a) { return basis(a,true); }
    static F to_ordinary(const F &a) { return basis(a,false); }
    static F basis(const F &a, bool to_falling) {
        int n = a.len();
        if(!n) return {};
        F x(n), b(n), c(n);
        for (int i = 0; i < n; ++i) {
            x[i] = i;
            b[i] = to_falling && i%2 ? -M::ifac(i) : M::ifac(i);
        }
        Evaluation e(x);
        if(to_falling) {
            c = e.eval(a);
            for (int i = 0; i < n; ++i) c[i] *= M::ifac(i);
            return (b*c).pre(n);
        }
        c = (a*b).pre(n);
        for (int i = 0; i < n; ++i) c[i] *= M::fac(i);
        return e.interpolate(c);
    }
};
}
