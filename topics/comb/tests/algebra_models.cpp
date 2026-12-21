#include "../../../include/comb/fps.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/prime_power.hpp"
#include <random>
#include <climits>

using namespace cp;
void check(bool ok) { if(!ok) throw std::logic_error("algebra model regression"); }

template <class M> void polynomials() {
    using F = FPS<M>;
    std::mt19937 gen(731);
    auto random_poly = [&](int n) {
        F a(n); for (M &v : a) v = gen();
        return a;
    };
    for (int i = 0; i < 220; ++i) {
        F a = random_poly(gen()%50), b = random_poly(gen()%42), h = random_poly(1+gen()%5);
        a *= h; b *= h;
        a.resize(a.size()+2);
        auto [g,x,y] = a.xgcd(b);
        F sum = x*a+y*b; sum.trim();
        check(g==sum && g==a.gcd(b));
        if(g.empty()) { check(a.deg()<0 && b.deg()<0); continue; }
        check(g.back()==1 && a.divmod(g).second.empty() && b.divmod(g).second.empty());
        if(b.deg() > 0) {
            auto inv = a.inv_mod(b);
            check(bool(inv)==(g.deg()==0));
            if(inv) check(inv->deg()<b.deg() && (a*(*inv)).divmod(b).second==F{1});
        }
    }
    check(F{}.gcd({0,0}).empty());
    check(F{1,1}.gcd({0})==F({1,1}));
    check(!F{1,1}.inv_mod({1,2,1}));
    try { F{1}.divmod({0,0}); check(false); } catch(const std::invalid_argument &) {}
    try { F{1}.inv_mod({3}); check(false); } catch(const std::invalid_argument &) {}
}

// Enumerate outgoing choices, discarding directed cycles.
void forests() {
    std::mt19937 gen(556);
    for (int rep = 0; rep < 150; ++rep) {
        int n = rep%6;
        RootedForests<> f(n);
        std::vector<std::vector<std::pair<int,int>>> edges(n);
        for (int i = 0; i < n; ++i) {
            int j = gen()%n, w = gen()%5;
            f.edge(i,j,w);
            edges[i].emplace_back(j,w); edges[j].emplace_back(i,w);
            j = gen()%n; w = gen()%5;
            f.arc(i,j,w); edges[i].emplace_back(j,w);
        }
        std::vector<int> parent(n);
        std::vector<mint> fixed(1<<n), dist(n+1), weighted(n+1), w(n);
        for (auto &x : w) x = gen()%3;
        auto visit = [&](auto &&self, int i, int mask, mint ways) -> void {
            if(i == n) {
                for (int j = 0; j < n; ++j) {
                    int v = j;
                    for (int t = 0; t < n && v >= 0; ++t) v = parent[v];
                    if(v >= 0) return;
                }
                fixed[mask] += ways;
                return;
            }
            parent[i] = -1; self(self,i+1,mask|(1<<i),ways);
            for (auto [v,c] : edges[i]) {
                parent[i] = v; self(self,i+1,mask,ways*c);
            }
        };
        visit(visit,0,0,1);
        for (int s = 0; s < (1<<n); ++s) {
            std::vector<int> roots;
            mint weight = 1;
            for (int i = 0; i < n; ++i) if(s>>i&1) roots.push_back(i), weight *= w[i];
            check(f.fixed(roots)==fixed[s]);
            dist[roots.size()] += fixed[s];
            weighted[roots.size()] += fixed[s]*weight;
        }
        check(f.distribution()==dist && f.distribution(w)==weighted);
    }
}

int main() {
    polynomials<mint>(); polynomials<ModInt<2>>();
    forests();
    for (int m : {1,2,8,12,27,72,360,125,1073741824,INT_MAX,INT_MAX-1}) {
        BinomialMod plain(m,0), mixed(m,10);
        std::vector<int> row{1%m};
        for (int n = 0; n <= 90; ++n) {
            for (int k = 0; k <= n; ++k) check(plain.C(n,k)==row[k] && mixed.C(n,k)==row[k]);
            row.push_back(0);
            for (int k = n+1; k; --k) row[k] = (row[k]+1LL*row[k-1])%m;
        }
        check(plain.C(LLONG_MAX,LLONG_MAX-1)==LLONG_MAX%m);
        check(plain.C(LLONG_MAX,2)==(LLONG_MAX%m)*((LLONG_MAX/2)%m)%m);
    }
}
