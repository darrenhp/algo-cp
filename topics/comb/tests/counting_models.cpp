#include "../../../include/comb/arithmetic.hpp"
#include "../../../include/comb/mobius.hpp"
#include "../../../include/comb/graph_count.hpp"
#include "../../../include/comb/fps.hpp"
#include <cstdlib>
#include <numeric>
using namespace cp;

void check(bool ok) { if(!ok) std::abort(); }

template <class M> void inverse_tests(std::mt19937 &rng) {
    for (int n : {0,1,31,32,33,63,64,65,79,128,129,255,256,257,1000}) {
        FPS<M> f(n+1); for (auto &x : f) x = rng();
        f[0] = 5;
        auto g = f.inv(n);
        check(g.len()==n);
        for (int i = 0; i < n; ++i) {
            M sum = 0;
            for (int j = 0; j <= i; ++j) sum += f[j]*g[i-j];
            check(sum == (i==0));
        }
    }
}

int main() {
    std::mt19937 rng(1234);
    inverse_tests<mint>(rng);
    inverse_tests<ModInt<257>>(rng);
    inverse_tests<ModInt<12>>(rng);
    Mobius m(10000);
    std::vector<int> sum(10001);
    for (int i = 1; i <= 10000; ++i) {
        for (int j = i; j <= 10000; j += i) sum[j] += m.mu[i];
        check(sum[i]==(i==1) && m.prefix[i]-m.prefix[i-1]==m.mu[i]);
    }
    for (int n = 1; n <= 50; ++n) {
        DivisorTransform plan(n);
        std::vector<int> a(n+1), b(n+1), gcd(n+1), lcm(n+1);
        for (int i = 1; i <= n; ++i) a[i] = rng()%7, b[i] = rng()%7;
        for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) {
            gcd[std::gcd(i,j)] += a[i]*b[j];
            if(std::lcm(i,j)<=n) lcm[std::lcm(i,j)] += a[i]*b[j];
        }
        check(plan.gcd_convolution(a,b)==gcd && plan.lcm_convolution(a,b)==lcm);
        std::vector<int> x(9), freq(n+1); for (int &i : x) ++freq[i = 1+rng()%n];
        std::vector<std::vector<mint>> cnt(11,std::vector<mint>(n+1));
        for (int s = 1; s < 512; ++s) {
            int g = 0;
            for (int i = 0; i < 9; ++i) if(s>>i&1) g = std::gcd(g,x[i]);
            cnt[__builtin_popcount(s)][g] += 1;
        }
        for (int k = 1; k <= 10; ++k) check(plan.gcd_subsets(freq,k)==cnt[k]);
    }
    for (int rep = 0; rep < 250; ++rep) {
        int n = 1+rng()%5, k = rng()%8;
        GraphCount<>::Edges e(k); for (auto &[u,v] : e) u = rng()%n, v = rng()%n;
        std::vector<int> order(k); std::iota(order.begin(),order.end(),0);
        std::vector<std::vector<int>> count(n,std::vector<int>(n));
        if(!k) for (int i = 0; i < n; ++i) count[i][i] = 1;
        if(k) do {
            bool ok = true;
            for (int i = 1; i < k; ++i) ok &= e[order[i-1]].second==e[order[i]].first;
            if(ok) ++count[e[order.front()].first][e[order.back()].second];
        } while (std::next_permutation(order.begin(),order.end()));
        for (int s = 0; s < n; ++s) for (int t = 0; t < n; ++t) {
            check(GraphCount<>::trails(n,e,s,t)==count[s][t]);
            check(GraphCount<ModInt<2>>::trails(n,e,s,t)==count[s][t]%2);
        }
    }
}
