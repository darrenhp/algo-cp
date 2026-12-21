#include "../../../include/comb/min25.hpp"
#include "../../../include/comb/dp.hpp"
#include "../../../include/comb/prime_power.hpp"
#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/arithmetic.hpp"
#include <numeric>
#include <random>
#include <set>

using namespace cp;

int main() {
    for (int m = 1; m <= 256; ++m) {
        BinomialMod b(m);
        std::vector<int> row(101);
        row[0] = 1%m;
        for (int n = 0; n <= 100; ++n) {
            for (int k = -1; k <= n+1; ++k)
                assert(b.C(n,k)==(k<0 || k>n ? 0 : row[k]));
            for (int k = 100; k; --k) row[k] = (row[k]+row[k-1])%m;
        }
    }
    std::vector<mint> phi(10002), divs(phi), square(phi), radical(phi);
    for (int i = 1; i <= 10001; ++i) {
        int x = i, t = i, d = 1, rad = 1;
        for (int p = 2; p <= x; ++p) if (x%p == 0) {
            int e = 0;
            t -= t/p;
            rad *= p;
            while (x%p == 0) ++e, x /= p;
            d *= e+1;
        }
        phi[i] = phi[i-1]+t;
        divs[i] = divs[i-1]+d;
        square[i] = square[i-1]+mint(i)*i;
        radical[i] = radical[i-1]+rad;
    }
    for (int n = 0; n <= 10001; n += n < 300 ? 1 : 97) {
        Min25<> s(n);
        assert(s.totient()==phi[n] && s.divisors()==divs[n]);
        auto table = s.sieve([](long long x){return mint(x)*(x+1)*(2*x+1)/6;});
        auto sums = s.extend(table,[](long long,int,long long q){return mint(q)*q;});
        assert(sums.back()==square[n]);
        auto radicals = s.extend(s.affine(0,1),[](long long p,int,long long){return mint(p);});
        for (int i = 1; i <= n; ++i) {
            assert(s.at(sums,n/i)==square[n/i]);
            assert(s.at(radicals,n/i)==radical[n/i]);
        }
    }
    std::mt19937 gen(2027);
    for (int n : {0,1,2,3,5,10,25,100,256}) {
        Poly a(n+1), b(n+1), lower(n+1), upper(n+1), gcd(n+1), lcm(n+1);
        for (int i = 0; i <= n; ++i) a[i]=gen(), b[i]=gen();
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= i; ++j) {
                lower[i] += a[j]*mint::C(i,j);
                upper[j] += a[i]*mint::C(i,j);
            }
        assert(Sequences<>::binomial(a)==lower);
        assert(Sequences<>::binomial(lower,true)==a);
        assert(Sequences<>::binomial(a,false,true)==upper);
        assert(Sequences<>::binomial(upper,true,true)==a);
        Poly tail = a;
        for (int i = n-1; i >= 0; --i) tail[i] += tail[i+1];
        assert(Sequences<>::at_least(upper)==tail);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                gcd[std::gcd(i,j)] += a[i]*b[j];
                if (std::lcm(i,j) <= n) lcm[std::lcm(i,j)] += a[i]*b[j];
            }
        assert(Arithmetic::lattice<mint>(a,b,true)==gcd);
        assert(Arithmetic::lattice<mint>(a,b,false)==lcm);
    }
    for (int n = 0; n <= 12; ++n) {
        std::vector<int> a(n);
        for (int &x : a) x = gen()%4;
        std::set<std::vector<int>> words;
        Poly sums(13);
        for (int mask = 0; mask < (1<<n); ++mask) {
            std::vector<int> word;
            int s = 0;
            for (int i = 0; i < n; ++i) if (mask>>i&1) {
                word.push_back(a[i]);
                s += a[i];
            }
            if (mask) words.insert(word);
            if (s <= 12) sums[s] += 1;
        }
        assert(DP<>::distinct(a)==mint(words.size()));
        assert(Sequences<>::subset_sum(a,12)==sums);
    }
}
