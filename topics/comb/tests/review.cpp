// These checks must run even when assertions are compiled out.
#include "../../../include/comb/fps.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/counting.hpp"
#include "../../../include/comb/burnside.hpp"
#include "../../../include/comb/probability.hpp"
#include <random>
#include <stdexcept>
using namespace cp;
void check(bool ok) {
    if (!ok) throw std::logic_error("review regression");
}
template <int P> void products() {
    using F = FPS<ModInt<P>>;
    std::mt19937 gen(42);
    for (int n : {0,1,24,25,32,33,64,129}) {
        F a(n), b(n);
        for (auto &x : a) x = gen();
        for (auto &x : b) x = gen();
        F c(n?2*n-1:0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) c[i+j] += a[i]*b[j];
        check(a*b == c);
    }
}
int main() {
    products<1000000007>();
    products<998244353>();
    products<65>(); // Length 64 divides P-1, but P is composite.
    products<2>();
    products<2147483647>();
    using M = ModInt<1000000007>;
    FPS<M> f(25,1);
    check((f*f)[24] == 25);
    check(!NTT<M>::supports(64) && !NTT<ModInt<65>>::supports(64));
    bool rejected = false;
    try { NTT<M>::transform(f); } catch (const std::invalid_argument &) { rejected = true; }
    check(rejected);
    check(f.log(128).exp(128) == f.pre(128));
    check((f*f.inv(128)).pre(128) == FPS<M>{1}.pre(128));
    check(Probability<ModInt<7>>::walk(0,7,ModInt<7>(2).inv()).second == 0);
    check(Counting<>::exactly({2,1},-1)==0);
    for (int n = 1; n <= 200; ++n) {
        mint s = 0, t = 0;
        int k = n/2;
        for (int i = 0; i < n; ++i) {
            int g = std::gcd(i,n);
            s += mint(3).pow(g);
            if (k%(n/g) == 0) t += mint::C(g,k/(n/g));
        }
        check(Burnside<>::necklaces(n,3)*n==s);
        check(Burnside<>::binary(n,k)*n==t);
    }
    using S = Sets<>;
    using V = S::V;
    std::mt19937 gen(77);
    for (int k = 0; k <= 8; ++k) {
        int n = 1<<k;
        V a(n), w(n), f(k+5), sub(n), sup(n);
        for (auto &v : a) v = gen();
        for (auto &v : w) v = gen();
        for (auto &v : f) v = gen();
        auto layers = S::ranked_zeta(a);
        for (int i = 0; i < n; ++i) {
            V rank(k+1);
            for (int j = i; ; j = (j-1)&i) {
                sub[i] += a[j];
                sup[j] += a[i];
                rank[__builtin_popcount(j)] += a[j];
                if (!j) break;
            }
            for (int j = 0; j <= k; ++j) check(rank[j] == layers[j][i]);
        }
        V t = a;
        S::subset_zeta(t); check(t == sub);
        S::subset_mobius(t); check(t == a);
        S::superset_zeta(t); check(t == sup);
        S::superset_mobius(t); check(t == a);
        V unit(n);
        unit[0] = 1;
        check(S::subset(a,S::inv(a)) == unit);
        for (int zero : {0,1}) {
            if (zero) a[0] = 0;
            V power = unit, eval(n);
            V proj = S::project(a,w,int(f.size()));
            for (int j = 0; j < int(f.size()); ++j) {
                check(power==S::pow(a,j));
                mint dot = 0;
                V next(n);
                for (int i = 0; i < n; ++i) {
                    dot += w[i]*power[i];
                    eval[i] += f[j]*power[i];
                    for (int s = i; ; s = (s-1)&i) {
                        next[i] += power[s]*a[i^s];
                        if (!s) break;
                    }
                }
                check(proj[j]==dot);
                power.swap(next);
            }
            check(eval==S::compose(f,a));
        }
        V unions(n), intersections(n);
        std::vector<int> items(10);
        std::vector<long long> freq(n);
        for (int &mask : items) ++freq[mask=gen()%n];
        for (int s = 1; s < (1<<10); ++s) {
            int u = 0, v = n-1;
            for (int j = 0; j < 10; ++j) if (s>>j&1) u |= items[j], v &= items[j];
            unions[u] += 1; intersections[v] += 1;
        }
        check(S::selections(freq,S::OR)==unions);
        check(S::selections(freq,S::AND)==intersections);
    }
}
