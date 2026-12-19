#include "../include/classic.hpp"
#include "../include/evaluation.hpp"
#include "../include/sets.hpp"
#include "../include/structures.hpp"
#include <random>
#include <stdexcept>

using namespace comb;
void require(bool ok) { if(!ok) throw std::logic_error("interface regression"); }
template <class Error = std::invalid_argument, class F> void rejects(F f) {
    try { f(); } catch (const Error &) { return; }
    throw std::logic_error("expected exception");
}

template <class M> void set_checks() {
    using A = SetFPS<M>;
    using V = std::vector<M>;
    std::mt19937 gen(818);
    for (int k = 0; k <= 7; ++k) {
        int n = 1<<k;
        A f(k), g(k);
        for (M &x : f) x = gen()%13;
        for (M &x : g) x = gen()%17;
        require(f.bits()==k && f.size()==n);
        auto h = f*g;
        for (int s = 0; s < n; ++s) {
            M v = 0;
            for (int t = s; ; t = (t-1)&s) {
                v += f[t]*g[s^t];
                if(!t) break;
            }
            require(h[s]==v);
        }
        auto e = A::one(k);
        require(f.pow(0)==e && f.pow(3)==f*f*f);
        require(f.compose({3,2,1})==3*e+f*2+f*f);
        require(f.compose({})==A(k) && f+g-g==f);
        require(f.project(g.coeffs(),0).empty());
        A u = e;
        auto dots = f.project(g.coeffs(),k+2);
        for (auto val : dots) {
            M expected = 0;
            for (int s = 0; s < n; ++s) expected += u[s]*g[s];
            require(expected==val);
            u *= f;
        }
        f[0] = 1;
        require(f*f.inv()==e);
        rejects([&]{ f.partitions(); });
        rejects([&]{ f.exp(); });
        f[0] = 0;
        rejects([&]{ f.log(); });
        // Each partition has a unique block containing the least element.
        std::vector<V> dp(n,V(k+1)); dp[0][0] = 1;
        for (int s = 1; s < n; ++s) for (int t = s; t; t = (t-1)&s) if(t&(s&-s))
            for (int j = 1; j <= k; ++j) dp[s][j] += f[t]*dp[s^t][j-1];
        require(f.partitions()==dp.back());
        require(f.exp().log()==f);
        M total = 0; for (M x : dp.back()) total += x;
        require(total==f.exp()[n-1]);
    }
}
int main() {
    std::mt19937 gen(31);
    for (int n : {0,1,2,3,4,5,31,32,33,63,76,127}) {
        std::vector<mint> xs(n); for (int i = 0; i < n; ++i) xs[i] = i*i;
        Poly f(n); for (auto &x : f) x = gen();
        ProductTree<> tree(xs);
        auto ys = f.eval(xs);
        require(tree.eval(f)==ys && Poly::interpolate(xs,ys)==f);
        require(Evaluation<>(xs).interpolate(ys)==f);
        f.resize(141);
        for (auto &x : f) x = gen();
        auto other = tree.eval(f);
        for (int i = 0; i < n; ++i) require(other[i]==f.eval(xs[i]));
    }
    require(Poly{}.eval(2)==0 && Poly{1,2}.eval({4})==Poly{9});
    require(Poly{1,2}.eval({}).empty() && Poly::interpolate({},{}).empty());
    Poly x(80,7), f(99,1);
    require(f.eval(x)==Poly(80,f.eval(7)));
    rejects([&]{ Poly::interpolate(x,x); });
    rejects([]{ Poly::interpolate({1},{2,3}); });
    require(Evaluation<>::to_ordinary(Evaluation<>::to_falling(f))==f);
    set_checks<mint>();
    set_checks<ModInt<2>>();
    set_checks<ModInt<8>>();
    using S = SetFPS<>;
    rejects([]{ S a(-1); });
    rejects([]{ S a(31); });
    rejects([]{ S::from_coeffs({}); });
    rejects([]{ S::from_coeffs({1,2,3}); });
    rejects([]{ (void)(S(2)+S(3)); });
    rejects([]{ (void)(S(2)*S(3)); });
    rejects([]{ S(2).pow(-1); });
    rejects([]{ S(2).project({0},4); });
    RookBoard<> board({3,2,4});
    require(board.rooks()==Poly({1,4,4,1}) && board.distribution()==Poly({1,3,1,1}));
    require(board.hits(-1)==0 && board.hits(4)==0);
    require(RookBoard<ModInt<2>>({3,2,4}).hits(1)==1);
    require(RookBoard<>({}).hits()==1);
    rejects([]{ RookBoard<> bad({2}); });
    YoungDiagram<> y({3,2});
    require(y.tableaux()==5 && y.hook(0,0)==4 && y.hook(1,1)==1);
    require(y.transpose()==std::vector<int>({2,2,1}) && y.schur(1)==0);
    require(YoungDiagram<>(y.transpose()).tableaux()==5 && YoungDiagram<>({}).tableaux()==1);
    require(YoungDiagram<>({2,1}).schur(3)==8);
    rejects([]{ YoungDiagram<> bad({1,2}); });
    rejects([]{ YoungDiagram<> bad({1,-1}); });
    rejects<std::out_of_range>([&]{ y.hook(1,2); });
}
