#include "../../../include/comb/recurrence.hpp"
#include <random>
using namespace cp;
void check(bool ok) { if(!ok) throw std::logic_error("Half-GCD regression"); }

// Independent long division without transforms or quotient matrices.
template <class F> F reference(F a, F b) {
    a.trim(); b.trim();
    while (!b.empty()) {
        auto inv = b.back().inv();
        while (a.len() >= b.len()) {
            int offset = a.len()-b.len();
            auto t = a.back()*inv;
            for (int i = 0; i < b.len(); ++i) a[i+offset] -= t*b[i];
            a.trim();
        }
        a.swap(b);
    }
    if(!a.empty()) a /= a.back();
    return a;
}

template <class M> void check_field(int limit) {
    using F = FPS<M>;
    std::mt19937 rng(757);
    auto draw = [&](int n) {
        F f(n); for (auto &x : f) x = rng();
        if(n) f.back() = 1;
        return f;
    };
    for (int n : {1024,1025,1026,1297,limit}) {
        F a = draw(n), b = draw(n-1);
        F h = draw(7);
        a *= h; b *= h;
        if(n%2) a.swap(b);
        if(n==1025) b.resize(1700);
        auto [g,x,y] = a.xgcd(b);
        F sum = a*x+b*y; sum.trim();
        check(sum==g && g==reference(a,b) && a.gcd(b)==g);
    }
    for (int n : {1,2,64,65,128,129,130,255,256,257,513,777}) {
        F p = draw(n), q = draw(n+1); q[0] = 1;
        F samples = p.mul_pre(q.inv(2*n),2*n);
        auto result = samples.pade(); check(bool(result));
        auto [u,v] = *result;
        check(u.deg()<n && v.deg()<=n && v[0]==1);
        F diff = u*q-v*p; diff.trim();
        check(diff.empty());
        F singular(2*n); singular.back() = 1;
        check(!singular.pade());
    }
}

int main() {
    check_field<mint>(8193);
    check_field<ModInt<2>>(1536);
    Poly f(3000);
    auto z = f.pade();
    check(z && z->first.empty() && z->second==Poly{1});
    for (Poly bad : {Poly{},Poly{1,0,1}}) {
        try { bad.pade(); check(false); } catch(const std::invalid_argument &) {}
    }
    f.back() = 1;
    Poly h = f*Poly{1,2,3};
    check(h.gcd(f)==f && f.gcd(h)==f && f.gcd(f)==f);
    auto [g,x,y] = h.xgcd(f);
    Poly diff = x*h+y*f-g; diff.trim();
    check(diff.empty() && g==f);
}
