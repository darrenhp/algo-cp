#include "../../../include/comb/classic.hpp"
#include "../../../include/comb/evaluation.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/structures.hpp"
#include "../../../include/comb/recurrence.hpp"
#include "../../../include/comb/runtime_mod.hpp"
#include <climits>
#include <random>
#include <stdexcept>

using namespace cp;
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
template <int P> void rows() {
    using M = ModInt<P>;
    for (int pass = 0; pass < 2; ++pass) {
        if(pass) M::reserve(P-1);
        std::vector<M> row{1};
        for (int n = 0; n < 4*P; ++n) {
            for (int l = 0; l < P; ++l) for (int r = l; r < P; ++r) {
                auto part = M::binomial_range(n,l,r);
                require(int(part.size()) == r-l+1);
                for (int k = l; k <= r; ++k) require(part[k-l] == (k <= n ? row[k] : M(0)));
            }
            for (int k = 0; k <= n; ++k) if(std::min(k,n-k)<P) require(M::C_large(n,k)==row[k]);
            row.push_back(0);
            for (int k = n+1; k > 0; --k) row[k] += row[k-1];
        }
    }
    rejects([]{ M::binomial_range(5,0,P); });
    rejects<std::out_of_range>([]{ M::reserve(P); });
    require(M::binomial_range(3,2,1).empty());
}

void algebra_checks() {
    rows<2>(); rows<7>(); rows<17>();
    auto end = mint::binomial_range(10000000,9999998,10000000);
    require(end == Poly({930091289,10000000,1}));
    require(mint::binomial_range(LLONG_MAX,0,2)[2]*2==mint(LLONG_MAX)*(LLONG_MAX-1));
    using D = RuntimeMod<6>;
    D::set_mod(12);
    require(D::batch_inv({1,5,7,11})==std::vector<D>({1,5,7,11}));
    rejects<std::bad_optional_access>([]{ D::batch_inv({1,6}); });
    D::set_mod(INT_MAX);
    using S = ModInt<INT_MAX>;
    static_assert(S(INT_MAX-1)+S(INT_MAX-1)==INT_MAX-2);
    for (int a : {INT_MIN,-2,-1,1,2,INT_MAX-1}) {
        require(D(a).pow(LLONG_MIN).val()==S(a).pow(LLONG_MIN).val());
        require(D(a)*D(a).inv()==1);
        require((D(a)+D(a)-D(a)).val()==D(a).val());
    }
    Poly f{0,2,3,0}, h = f;
    require(f.ord()==1 && f.deg()==2 && Poly(4).ord()==4 && Poly{}.deg()==-1);
    h += h; h /= 2; h <<= 3; h >>= 3;
    require(h==f && 3*h==h*3 && (h>>10).empty());
    h *= h; require(h==f*f);
    h -= h; require(h.deg()==-1 && h.len()==7);
    h.trim(); require(h.empty());
    rejects([&]{ h <<= -1; });
    auto fib = LinearRecurrence<>::infer({0,1,1,2,3,5});
    require(fib.coefficients()==Poly({1,1}) && fib.nth(10)==55);
    require(fib.nth(LLONG_MAX)==fib.kitamasa(LLONG_MAX));
    require(LinearRecurrence<>::infer({0,0,0}).nth(1000)==0);
    rejects([]{ LinearRecurrence<> r({1},{1,2}); });
    rejects([&]{ fib.nth(-1); });
    std::mt19937 gen(187);
    for (int d : {1,2,3,10,25,37,64}) {
        Poly c(d), a(d);
        for (auto &x : a) x = gen();
        for (auto &x : c) x = gen();
        LinearRecurrence<> rec(a,c);
        for (int i = d; i < 512; ++i) {
            mint v = 0;
            for (int j = 0; j < d; ++j) v += c[j]*a[i-j-1];
            a.push_back(v);
        }
        for (int i : {0,1,101,511,29,256,4,85}) {
            require(rec.nth(i)==a[i] && rec.kitamasa(i)==a[i]);
            require(Recurrence<>::nth(a,c,i)==a[i]);
        }
    }
}

int main() {
    algebra_checks();
    std::mt19937 gen(31);
    for (int n : {0,1,2,3,4,5,31,32,33,63,76,127}) {
        std::vector<mint> xs(n); for (int i = 0; i < n; ++i) xs[i] = i*i;
        Poly f(n); for (auto &x : f) x = gen();
        ProductTree<> tree(xs);
        auto ys = f.eval(xs);
        require(tree.eval(f)==ys && Poly::interpolate(xs,ys)==f);
        require(Evaluation<>(xs).interpolate(ys)==f);
        require(tree.interpolate(ys)==f);
        for (auto &x : f) x += 5;
        require(tree.interpolate(tree.eval(f))==f);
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
