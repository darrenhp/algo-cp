#include "../../../include/comb/structures.hpp"
#include "../../../include/comb/coefficients.hpp"
#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/probability.hpp"
#include "../../../include/comb/counting.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/runtime_mod.hpp"
#include <random>
#include <numeric>
using namespace cp;
using S = Structures<>;
using C = Coefficients<>;
using T = Trees<>;
using R = RuntimeMod<>;
int main() {
    std::mt19937 gen(42);
    for (int n = 0; n <= 9; ++n) {
        for (int z = 0; z < 80; ++z) {
            T::Matrix a(n,std::vector<mint>(n)), b = a;
            for (auto &row : a) for (auto &v : row) v = gen()%3;
            for (auto &row : b) for (auto &v : row) v = gen()%2;
            for (int j = 0; j < z%(n+1); ++j) b[j].assign(n,0);
            auto f = T::pencil(a,b);
            for (int x = 0; x <= n; ++x) {
                auto c = a;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) c[i][j] += x*b[i][j];
                mint ans = 0;
                for (int j = n; j >= 0; --j) ans = ans*x+f[j];
                assert(ans == T::det(c));
            }
            std::vector<int> lo(n), hi(n);
            for (int &x : hi) x = gen()%15;
            int sum = gen()%80;
            assert(Counting<>::ranges_auto(sum,lo,hi) == Counting<>::ranges(sum,lo,hi));
        }
        std::vector<mint> a(1<<n), b = a;
        for (auto &x : a) x = gen();
        for (auto &x : b) x = gen();
        std::vector<mint> ref(1<<n);
        for (int s = 0; s < (1<<n); ++s) for (int t = s; ; t = (t-1)&s) {
            ref[s] += a[t]*b[s^t];
            if(!t) break;
        }
        assert(Sets<>::subset_compact(a,b) == ref);
        std::vector<unsigned> board(n);
        for (auto &v : board) v = gen()%(1<<n);
        std::vector<int> p(n), hits(n+1);
        std::iota(p.begin(),p.end(),0);
        std::vector<std::vector<int>> records(n+1,std::vector<int>(n+1));
        int runs = 0;
        do {
            int h = 0, l = 0, r = 0, left = -1, right = -1;
            bool good = true;
            for (int i = 0; i < n; ++i) {
                h += board[i]>>p[i]&1;
                if (p[i] > left) ++l, left = p[i];
                if (p[n-i-1] > right) ++r, right = p[n-i-1];
                if (i >= 2 && p[i-2] < p[i-1] && p[i-1] < p[i]) good = false;
            }
            ++hits[h]; ++records[l][r]; runs += good;
        } while (std::next_permutation(p.begin(),p.end()));
        assert(C::increasing_runs({0,1,1},n)[n] == runs);
        for (int i = 0; i <= n; ++i) {
            assert(S::hits(board,i) == hits[i]);
            for (int j = 0; j <= n; ++j) assert(S::records(n,i,j) == records[i][j]);
        }
        for (std::string w : {"0","00","010","0101","0000"}) {
            mint z = 0;
            Poly first(n+1), last(n+1);
            for (int mask = 0; mask < (1<<n); ++mask) {
                std::string s;
                for (int i = 0; i < n; ++i) s += char('0'+(mask>>i&1));
                int t = 0;
                for (int i = 0; i < n; ++i) t += s.compare(i,w.size(),w)==0;
                z += mint(3).pow(t);
                first[t ? s.find(w)+w.size() : 0] += 1;
                last[t ? s.rfind(w)+1 : 0] += 1;
            }
            assert(S::occurrence(n,2,w)==first);
            assert(S::occurrence(n,2,w,true)==last);
            assert(S::cluster(n,2,w,3)[n] == z);
        }
    }
    assert(Counting<>::ranges_auto(1000000000000LL,{0,0,0},{INT32_MAX,2,3})==0);
    assert(Counting<>::ranges_auto(2000000000,{0,0,0},{INT32_MAX,INT32_MAX,INT32_MAX})==mint::C_large(2000000002,2));
    for (int n = 1; n <= 128; ++n) {
        Poly a(n), b(n+2);
        for (auto &x : a) x = gen();
        for (auto &x : b) x = gen();
        using U = Sequences<>;
        assert(U::upper_inverse(U::upper_transform(a)) == a);
        assert(U::binomial_inverse(U::binomial_transform(a)) == a);
        assert(a.mul_pre(b,n/2)==(a*b).pre(n/2));
        assert(a.mul_pre(a,n+1)==(a*a).pre(n+1));
    }
    assert(S::unrooted(10)==Poly({0,1,1,1,2,3,6,11,23,47,106}));
    assert(S::separated({2,2,1}) == 12);
    assert(C::macmahon({{1,2},{3,4}},{1,1})==10);
    for (int n = 1; n <= 7; ++n) for (int m = 1; m <= 7; ++m) {
        // U=x(1+V), V=y(1+U) gives U=x(1+y)/(1-xy).
        assert(C::good({1,1},{1,1},n,m,1,0)==(n==m || n==m+1));
    }
    auto f = Probability<>::exit_moments({{0,1},{0,mint(1)/2}},3);
    assert(f[3][1]==26 && f[3][0]==51);
    R::set_mod(12);
    assert(!R(6).try_inv() && R(5).pow(-1)==5);
    assert(DP<R>::ranges(2,{0,0,0},{1,1,1})==3);
}
