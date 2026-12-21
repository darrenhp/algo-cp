#include "../../../include/comb/arithmetic.hpp"
#include "../../../include/comb/classic.hpp"
#include "../../../include/comb/counting.hpp"
#include "../../../include/comb/convolution.hpp"
#include "../../../include/comb/evaluation.hpp"
#include "../../../include/comb/graph_count.hpp"
#include "../../../include/comb/prime_power.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/dp.hpp"
#include <random>

using namespace cp;
int main() {
    std::mt19937 rng(31415);
    ExLucas<PrimePower<2,8>,PrimePower<3,9>,PrimePower<5,5>> ex;
    for (int n = 0; n < 50; ++n) {
        auto p = Classic<ModInt<360>>::pascal(n);
        for (int i = 0; i <= n; ++i) {
            assert(p[i] == ex.C(n,i));
            assert(mint::generalized(n,i) == mint::C(n,i));
            assert(mint::generalized(-n-1,i) == (i%2 ? -1 : 1)*mint::C(n+i,i));
        }
        for (int k = 0; k < 8; ++k) {
            mint r = 0;
            for (int j = 0; j <= n; ++j) r += mint::C(n,j)*mint(j).pow(k);
            assert(r == Counting<>::moment(n,k));
        }
    }
    for (int k = 1; k <= 6; ++k)
        for (int b = 0; b <= 8; ++b)
            for (int s = 0; s <= 14; ++s) {
                std::vector<int> lo(k), hi(k,b);
                assert(Counting<>::ranges_large(s,std::vector<long long>(k,b)) == Counting<>::bounded(s,k,b));
                assert(Counting<>::ranges(s,lo,hi) == Counting<>::bounded(s,k,b));
            }
    for (int n = 1; n < 100; ++n) {
        Poly a(n);
        for (auto &x : a) x = rng();
        auto c = Evaluation<>::basis(a,true);
        assert(Evaluation<>::basis(c,false)==a);
        if (!(n&(n-1))) {
            a[0] = 0;
            assert(Sets<>::log(Sets<>::exp(a))==a);
        }
    }
    for (int mod : {1,12,167772161,1000000007,2147483647}) {
        std::vector<int> a(100), b(123), ans(222);
        for (auto &x : a) x = int(rng());
        for (auto &x : b) x = int(rng());
        for (int i = 0; i < 100; ++i)
            for (int j = 0; j < 123; ++j)
                ans[i+j] = ((ans[i+j]+1LL*a[i]*b[j])%mod+mod)%mod;
        assert(Convolution::any(a,b,mod)==ans);
    }
    for (int q = 0; q < 7; ++q) {
        using M = ModInt<7>;
        std::vector<M> a(51);
        a[0] = 1;
        for (int n = 1; n <= 50; ++n) {
            for (int j = n; j >= 1; --j) a[j] = a[j-1]+a[j]*M(q).pow(j);
            for (int j = 0; j <= n; ++j) assert(Classic<M>::gaussian(n,j,q)==a[j]);
        }
    }
    assert(Counting<>::ranges_large(1000000000000LL,{1000000000000LL,1000000000000LL}) == mint(1000000000001LL));
    assert(Counting<>::moment(1000000000000LL,1) == mint(1000000000000LL)*mint(2).pow(999999999999LL));
    for (int n = 0; n < 30; ++n) {
        for (int d : {1,2,4,7,8,17}) for (int r = 0; r < d; ++r) {
            mint ans = 0;
            for (int k = r; k <= n; k += d) ans += mint::C(n,k);
            assert(Counting<>::residue(n,d,r)==ans);
        }
    }
    int primes = 0;
    Arithmetic phi(20);
    long long sum = 0;
    for (int n = 1; n <= 500; ++n) {
        int count = 0;
        for (int j = 1; j <= n; ++j) count += std::gcd(n,j)==1;
        sum += count;
        primes += count == n-1;
        assert(Arithmetic::prime_count(n)==primes);
        assert(phi.totient_sum(n)==sum);
    }
    for (int n = 2; n <= 8; ++n) {
        GraphCount<>::Edges e;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j) e.emplace_back(i,j);
        auto a = Trees<>::degree_distribution(n,e);
        for (int k = 1; k < n; ++k)
            assert(a[k] == mint::C(n-2,k-1)*mint(n-1).pow(n-1-k));
    }
}
