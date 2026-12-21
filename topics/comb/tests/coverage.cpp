#include "../../../include/comb/subgraphs.hpp"
#include "../../../include/comb/twelvefold.hpp"
#include "../../../include/comb/sieve.hpp"
#include "../../../include/comb/automaton.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/paths.hpp"
#include "../../../include/comb/counting.hpp"
#include "../../../include/comb/series.hpp"
#include "../../../include/comb/online.hpp"
#include "../../../include/comb/gosper.hpp"
#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/burnside.hpp"
#include "../../../include/comb/runtime_mod.hpp"
#include "../../../include/comb/coefficients.hpp"
#include <climits>
#include <random>
#include <set>
#include <numeric>
using namespace cp;
#define check(x) do { if(!(x)) throw std::logic_error(std::to_string(__LINE__)); } while(false)
template <class F> void rejects(F f) {
    try { f(); } catch(const std::invalid_argument &) { return; }
    throw std::logic_error("expected exception");
}

template <class M> void streams() {
    using F = FPS<M>;
    std::mt19937 rng(71);
    F b(199), a(530);
    for (auto &x : b) x = rng();
    typename Online<M>::Fixed z(b);
    for (int pass = 0; pass < 3; ++pass) {
        z.reset();
        for (auto &x : a) x = rng();
        Online<M> pair;
        for (int i = 0; i < a.len(); ++i) {
            M t = 0;
            for (int j = 0; j <= i && j < b.len(); ++j) t += b[j]*a[i-j];
            check(t==z.push(a[i]) && t==pair.push(a[i],b.at_or_zero(i)));
        }
    }
}
void graph_checks() {
    for (int g = 0; g < 64; ++g) {
        Subgraphs<> a(4);
        Trees<> tree(4);
        std::vector<std::pair<int,int>> edges;
        int mask = 1;
        for (int i = 0; i < 4; ++i) for (int j = 0; j < i; ++j, mask <<= 1) if(g&mask) {
            a.edge(i,j); tree.edge(i,j);
            edges.emplace_back(i,j);
        }
        int m = int(edges.size());
        Poly comp(5), ind(5), mat(3), through(m);
        for (int s = 0; s < (1<<m); ++s) {
            int color[] = {0,1,2,3}, used = 0;
            bool ok = true;
            for (int i = 0; i < m; ++i) if(s>>i&1) {
                auto [u,v] = edges[i];
                int bits = (1<<u)|(1<<v), c = color[u];
                if(used&bits) ok = false;
                used |= bits;
                for (int &x : color) if(x==c) x = color[v];
            }
            int k = int(std::set<int>(color,color+4).size());
            comp[k] += 1;
            if(k==1 && __builtin_popcount(s)==3)
                for (int i = 0; i < m; ++i) if(s>>i&1) through[i] += 1;
            if(ok) mat[__builtin_popcount(s)] += 1;
        }
        check(a.components()==comp && a.matchings()==mat);
        for (int i = 0; i < m; ++i) check(tree.through(edges[i].first,edges[i].second)==through[i]);
        for (int s = 0; s < 16; ++s) {
            bool ok = true;
            for (auto [u,v] : edges) if((s>>u&1) && (s>>v&1)) ok = false;
            if(ok) ind[__builtin_popcount(s)] += 1;
        }
        check(a.independence()==ind);
        auto f = a.chromatic();
        for (int q = 1; q <= 5; ++q) {
            int cnt = 0;
            for (int s = 0; s < q*q*q*q; ++s) {
                int col[4], t = s;
                for (int &x : col) x = t%q, t /= q;
                bool ok = true;
                for (auto [u,v] : edges) if(col[u]==col[v]) ok = false;
                cnt += ok;
            }
            check(f.eval(q)==cnt);
        }
    }
    check(Series<>::blocks(6)==Poly({0,0,1,1,10,238,11368}));
    RootedForests<> t(3); t.edge(0,1); t.edge(1,2);
    check(t.minor({0},{1})==-1 && t.minor({0,1},{0,2})==-1);
}
void twelve() {
    for (int n = 0; n <= 6; ++n) for (int k = 0; k <= 4; ++k) {
        std::set<std::vector<int>> seen[4][3];
        std::vector<int> assignment(n), counts(k);
        auto go = [&](auto &&self, int i) -> void {
            if(i < n) {
                for (int j = 0; j < k; ++j) {
                    assignment[i] = j; ++counts[j]; self(self,i+1); --counts[j];
                }
                return;
            }
            std::vector<int> unlabeled(k);
            for (int j = 0; j < n; ++j) unlabeled[assignment[j]] |= 1<<j;
            auto sorted = counts;
            std::sort(unlabeled.begin(),unlabeled.end());
            std::sort(sorted.begin(),sorted.end());
            for (int j = 0; j < 3; ++j) {
                if(j==1 && k && sorted.back()>1) continue;
                if(j==2 && k && !sorted.front()) continue;
                seen[0][j].insert(assignment); seen[1][j].insert(counts);
                seen[2][j].insert(unlabeled); seen[3][j].insert(sorted);
            }
        };
        go(go,0);
        auto table = Twelvefold<>::count(n,k);
        for (int i = 0; i < 4; ++i) for (int j = 0; j < 3; ++j) check(table[i][j]==seen[i][j].size());
    }
}
void corridor_checks() {
    // Enumerate right/up paths on a 4 by 4 grid for every column interval.
    std::vector<int> lo(4), hi(4);
    for (int code = 0; code < (1<<16); ++code) {
        for (int x = 0; x < 4; ++x) {
            lo[x] = (code>>(4*x))&3;
            hi[x] = (code>>(4*x+2))&3;
        }
        auto walk = [&](auto &&self, int x, int y) -> int {
            if(y < lo[x] || y > hi[x]) return 0;
            if(x == 3 && y == 3) return 1;
            int ways = 0;
            if(x < 3) ways += self(self,x+1,y);
            if(y < 3) ways += self(self,x,y+1);
            return ways;
        };
        check(Paths<>::corridor(3,lo,hi)==walk(walk,0,0));
    }
}

int main() {
    corridor_checks();
    rejects([]{ Paths<>::corridor(1,{0,0},{1}); });
    rejects([]{ Counting<>::ranges(2,{0},{1,2}); });
    rejects([]{ Counting<>::ranges_auto(2,{0},{1,2}); });
    rejects([]{ DP<>::ranges(2,{0},{1,2}); });
    check(Paths<>::avoid({3,2},{{1,1},{1,1},{4,1},{-1,1}})==4);
    check(mint::batch_inv({}).empty());
    check(mint::batch_inv({2,3,4})==Poly({mint(2).inv(),mint(3).inv(),mint(4).inv()}));
    using C = Counting<>;
    using E = ModInt<8>;
    rejects([]{ E::reserve(2); });
    check(E(1).inv()==1 && E::cached_through()==-1);
    rejects([]{ Poly{1,2}.exp(3); }); rejects([]{ Poly{2}.log(2); });
    rejects([]{ Poly{}.inv(4); }); rejects([]{ Poly{1}.pow(-1,3); });
    check(C::cycle_lemma({INT_MIN,-1})==0);
    check(mint::decimal("-18446744073709551615")==-mint(ULLONG_MAX));
    RuntimeMod<>::set_mod(9);
    check(RuntimeMod<>::decimal("18446744073709551615")==RuntimeMod<>(ULLONG_MAX));
    mint::clear_cache(); check(mint::C(100,0)==1 && mint::cached_through()>=100);
    using P = ModInt<7>;
    for (int n = 0; n <= 200; ++n) {
        unsigned cnt = 0;
        for (int k = 0; k <= n; ++k) {
            check(P::choose(n,k,0)==P::lucas(n,k));
            cnt += P::choose(n,k)!=0;
        }
        check(P::nonzero_count(n)==cnt);
    }
    check(P::multinomial_lucas({7,1,1})==2);
    streams<mint>(); streams<ModInt<1000000007>>();
    for (int n = 1; n <= 512; n *= 2) {
        Poly a(n); for (int i = 0; i < n; ++i) a[i] = i+7;
        Poly b = a.pre(2*n);
        NTT<>::transform(a); NTT<>::transform(b);
        check(NTT<>::doubling(a)==b);
    }
    Poly f{1,2,3};
    check(Poly::product({f,f,f},6)==(f*f*f).pre(6));
    check(f.mul_sparse({{0,1},{2,3}},6).div_sparse({{0,1},{2,3}},6)==f.pre(6));
    check(Poly({0,1}).pow_mod(7,{-1,0,1})==Poly({0,1}));
    LinearRecurrence<> fib({0,1},{1,1});
    check(fib.sum(2,6)==11 && fib.prefix(6)==12 && fib.stride(1,2,4)==Poly({1,2,5,13}));
    SetFPS<>::Workspace work;
    for (int k : {4,3,3,4,0}) {
        SetFPS<> a(k);
        for (int i = 0; i < a.size(); ++i) a[i] = i+1;
        check(a.multiply(a,work)==a*a);
    }
    twelve(); graph_checks();
    Sieve s(500);
    auto phi = s.phi();
    for (int i = 1; i <= 500; ++i) {
        int c = 0;
        for (int j = 1; j <= i; ++j) c += std::gcd(i,j)==1;
        check(phi[i]==c);
    }
    for (int n = 0; n < 9; ++n) {
        AvoidWords<> ac("01",{"00","101","1011"});
        int good = 0;
        for (int x = 0; x < (1<<n); ++x) {
            std::string w;
            for (int i = 0; i < n; ++i) w += '0'+(x>>i&1);
            good += w.find("00")==w.npos && w.find("101")==w.npos;
        }
        check(ac.recurrence().nth(n)==good);
    }
    for (int i = 0; i < 7; ++i) for (int j = 0; j < 7; ++j) {
        int count = 0;
        for (int x = 1; x <= 3; ++x) for (int y = 0; y <= 2; ++y) for (int z = 0; z <= 4; ++z)
            count += x+z==i && y+2*z==j;
        check(Coefficients<>::bounded({i,j},{{{1,0},1,3},{{0,1},0,2},{{1,2},0,4}})==count);
    }
    for (int n = 1; n <= 7; ++n) {
        std::vector<int> c(n+1);
        for (int mask = 0; mask < (1<<n); ++mask) {
            int best = mask;
            for (int j = 0; j < n; ++j) for (int sign : {-1,1}) {
                int y = 0;
                for (int i = 0; i < n; ++i) y |= (mask>>((j+sign*i+n)%n)&1)<<i;
                best = std::min(best,y);
            }
            if(mask==best) ++c[__builtin_popcount(mask)];
        }
        for (int j = 0; j <= n; ++j) check(Burnside<>::bracelets({j,n-j})==c[j]);
    }
    auto g = Gosper<>::solve({2,2},{0,1},2,1);
    check(bool(g));
    for (int i = 1; i < 20; ++i) {
        auto r = [&](int x){return g->first.eval(x)/g->second.eval(x);};
        check(r(i+1)*2*(i+1)/i-r(i)==1);
    }
}
