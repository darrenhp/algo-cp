#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/recurrence.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/prime_power.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/paths.hpp"
#include "../../../include/comb/mobius.hpp"
#include "../../../include/comb/counting.hpp"
#include <numeric>
#include <random>

using namespace cp;
int main() {
    std::mt19937 rng(2026);
    PrimePower<3, 27> pp;
    std::vector<int> pascal{1};
    for (int i = 0; i < 100; ++i) {
        for (int j = 0; j <= i; ++j) {
            assert(pp.C(i,j) == pascal[j]%27);
            assert(ModInt<7>::lucas(i,j) == pascal[j]%7);
            assert(mint::C(i,j) == mint::C_large(i,j));
        }
        pascal.push_back(0);
        for (int j = i+1; j; --j) pascal[j] = (pascal[j]+pascal[j-1])%189;
    }
    for (int i = 0; i < 97; ++i) {
        using M = ModInt<97>;
        bool ok = false;
        for (int j = 0; j < 97; ++j) ok |= M(j)*j == i;
        auto r = M(i).sqrt();
        assert(bool(r) == ok && (!r || *r * *r == i));
    }
    auto random_poly = [&](int n) {
        Poly a(n);
        for (auto &x : a) x = rng();
        return a;
    };
    for (int n : {1,2,3,12,25,32,71,128,201}) {
        Poly a = random_poly(n), b = random_poly(n), c(2*n-1);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) c[i+j] += a[i]*b[j];
        assert(a*b == c);
        auto [q,r] = (c+Poly{1}).divmod(b);
        assert(q*b+r == c+Poly{1});
        assert((a*a.inv(n)).pre(n) == Poly{1}.pre(n));
        assert(a.pow(3,n) == (a*a*a).pre(n));
        assert(a.shift(19).shift(-19) == a);
        a[0] = 0;
        assert(a.exp(n).log(n) == a);
        auto root = (a*a).sqrt(n).value();
        assert((root*root).pre(n) == (a*a).pre(n));
        Poly s = a;
        for (int i = n; i <= 3*n; ++i) {
            mint t = 0;
            for (int j = 0; j < n; ++j) t += b[j]*s[i-j-1];
            s.push_back(t);
        }
        auto rel = Recurrence<>::infer(s.pre(2*n));
        assert(Recurrence<>::nth(s,rel,3*n) == s.back());
    }
    for (int n = 1; n <= 128; n *= 2) {
        Poly a = random_poly(n), b = random_poly(n);
        using S = Sets<>;
        Poly sub(n), x(n), y(n), z(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                mint t = a[i]*b[j];
                if (!(i&j)) sub[i|j] += t;
                x[i|j] += t; y[i&j] += t; z[i^j] += t;
            }
        assert(S::subset(a,b) == sub);
        assert(S::convolve(a,b,S::OR) == x);
        assert(S::convolve(a,b,S::AND) == y);
        assert(S::convolve(a,b,S::XOR) == z);
    }
    Poly bell = Sequences<>::bell(100), first{1}, second{1};
    for (int n = 1; n <= 100; ++n) {
        first = first*Poly{n-1,1};
        second.resize(n+1);
        for (int j = n; j; --j) second[j] = j*second[j]+second[j-1];
        second[0] = 0;
        assert(Sequences<>::stirling1(n) == first);
        assert(Sequences<>::stirling2(n) == second);
        assert(std::accumulate(second.begin(),second.end(),mint(0)) == bell[n]);
    }
    for (int n = 1; n <= 12; ++n) {
        Trees<> g(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j) g.edge(i,j);
        assert(g.count() == Trees<>::cayley(n));
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) cnt += std::gcd(i,j)==1;
        assert(Mobius(n).pairs(n,n) == cnt);
    }
    assert(Paths<>::avoid({2,2},{{2,2}})==0);
    assert(Paths<>::avoid({2,2},{{0,0}})==0);
}
