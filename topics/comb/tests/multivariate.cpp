#include "../../../include/comb/holonomic.hpp"
#include "../../../include/comb/multivariate.hpp"
#include <random>
using namespace cp;
#define check(x) do { if(!(x)) throw std::logic_error(std::to_string(__LINE__)); } while(false)

template <class M> void boxes() {
    using F = FPS<M>;
    using B = MultiBostan<M>;
    std::mt19937 rng(87);
    for (int test = 0; test < 90; ++test) {
        std::vector<int> dims;
        for (int i = 0; i < test%5; ++i) dims.push_back(1+rng()%4);
        MultiFPS<M> box(dims);
        int n = box.size();
        F a(n), b(n), c(n), inv(n);
        typename B::Terms p,q;
        std::vector<typename B::Power> ex(n);
        for (int i = 0; i < n; ++i) {
            int v = i;
            for (int d : dims) ex[i].push_back(v%d), v /= d;
            check(box.index(std::vector<int>(ex[i].begin(),ex[i].end()))==i);
            p[ex[i]] = a[i] = rng()%7;
            q[ex[i]] = b[i] = i ? rng()%5 : 3;
        }
        auto fits = [&](int i,int j) {
            for (int k = 0; k < int(dims.size()); ++k) if(ex[i][k]+ex[j][k] >= dims[k]) return false;
            return true;
        };
        for (int i = 0; i < n; ++i) {
            inv[i] = a[i];
            for (int j = 0; j <= i; ++j) if(fits(i-j,j)) {
                c[i] += a[i-j]*b[j];
                if(j) inv[i] -= inv[i-j]*b[j];
            }
            inv[i] /= b[0];
        }
        check(box.multiply(a,b)==c && box.divide(a,b)==inv);
        for (int i : {0,n/2,n-1}) check(B::coeff(p,q,ex[i])==inv[i]);
    }
}
int main() {
    boxes<mint>(); boxes<ModInt<1000000007>>();
    std::mt19937 rng(89);
    for (int t = 1; t <= 110; ++t) {
        int r = 1+t%4, n = t*4;
        Poly a(r+2);
        for (auto &x : a) x = rng();
        std::vector<Poly> p(r+1);
        for (auto &f : p) for (int j = 0; j <= t%5; ++j) f.push_back(rng()%7);
        p[0][0] = 1;
        check(Holonomic<>::nth(a,p,n)==Recurrence<>::polynomial(a,p,n+1)[n]);
        Poly x(33+rng()%130), y(33+rng()%130);
        for (auto &v : x) v = rng();
        for (auto &v : y) v = rng();
        y[0] = 2;
        check(Recurrence<>::coeff(x,y,n)==x.mul_pre(y.inv(n+1),n+1)[n]);
    }
    check(MultiBostan<>::coeff({{{0,0},1}},{{{0,0},1},{{1,0},-1},{{0,1},-1}},{1000000000000LL,2})==mint::choose(1000000000002LL,2));
    bool bad = false;
    try { Holonomic<>::nth({1},{{-5,1},{1}},10); } catch(const std::domain_error &) { bad = true; }
    check(bad);
}
