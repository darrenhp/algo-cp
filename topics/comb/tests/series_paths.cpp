#include "../../../include/comb/fps.hpp"
#include "../../../include/comb/sets.hpp"
#include <random>
#include <stdexcept>
using namespace cp;

void check(bool ok) { if(!ok) throw std::logic_error("series regression"); }

template <class M> void series_checks() {
    using F = FPS<M>;
    std::mt19937 gen(704);
    for (int n : {1,2,16,17,18,31,32,33,63,64,65,99,128,129,257}) {
        if(n > M::mod()) continue;
        for (int count : {0,3,16,17,n}) {
            F a(n), e(n), b(n), p(n), root(n);
            for (int i = 1; i < n && i <= count; ++i) a[i] = 1+gen()%(M::mod()-1);
            e[0] = 1;
            for (int i = 1; i < n; ++i) {
                for (int j = 1; j <= i; ++j) e[i] += j*a[j]*e[i-j];
                e[i] /= M(i);
            }
            check(a.exp(n)==e);
            a[0] = 4; root[0] = 2;
            for (int i = 1; i < n; ++i) {
                M t = a[i];
                for (int j = 1; j < i; ++j) t -= root[j]*root[i-j];
                root[i] = t/M(4);
            }
            check(a.sqrt(n)==root);
            for (int i = 0; i < n; ++i) for (int j = 0; j <= i; ++j) b[i] += a[j]*a[i-j];
            for (int i = 0; i < n; ++i) for (int j = 0; j <= i; ++j) p[i] += b[j]*a[i-j];
            check(a.pow(3,n)==p);
            if(n+6 <= M::mod()) check((a<<2).pow(3,n+6)==(p<<6));
            check((a<<2).sqrt(n+2)==((root<<1).pre(n+2)));
        }
    }
    for (int n : {1,24,25,32,33,64,85,129}) for (int m : {1,25,32,64,79,128}) {
        F a(n), b(m), c(n+m-1);
        for (auto &x : a) x = gen();
        for (auto &x : b) x = gen();
        for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) c[i+j] += a[i]*b[j];
        check(NTT<M>::middle_product(a,b)==F(c.begin()+std::min(n,m)-1,c.begin()+std::max(n,m)));
    }
}

int main() {
    series_checks<mint>();
    series_checks<ModInt<17>>();
    series_checks<ModInt<1000000007>>();
    std::mt19937 gen(31);
    for (int n = 1; n <= 256; n *= 2) {
        Poly a(n); for (auto &x : a) x = gen();
        Poly b = a; NTT<>::transform(b);
        mint w = mint::primitive_root().pow((mint::mod()-1)/n);
        for (int i = 0; i < n; ++i) check(b[i]==a.eval(w.pow(i)));
        NTT<>::transform(b,true); check(b==a);
    }
    for (int k = 0; k <= 11; ++k) {
        int n = 1<<k;
        Poly a(n), b(n), c(n);
        for (auto &x : a) x = gen();
        for (auto &x : b) x = gen();
        for (int s = 0; s < n; ++s) for (int t = s; ; t = (t-1)&s) {
            c[s] += a[t]*b[s^t];
            if(!t) break;
        }
        check(Sets<>::subset(a,b)==c);
        a[0] = 0;
        check(Sets<>::log(Sets<>::exp(a))==a);
    }
}
