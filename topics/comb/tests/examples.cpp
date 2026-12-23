#include "../../../include/comb/arithmetic.hpp"
#include "../../../include/comb/automaton.hpp"
#include "../../../include/comb/burnside.hpp"
#include "../../../include/comb/classic.hpp"
#include "../../../include/comb/coefficients.hpp"
#include "../../../include/comb/composition.hpp"
#include "../../../include/comb/convolution.hpp"
#include "../../../include/comb/counting.hpp"
#include "../../../include/comb/dp.hpp"
#include "../../../include/comb/evaluation.hpp"
#include "../../../include/comb/fft.hpp"
#include "../../../include/comb/fps.hpp"
#include "../../../include/comb/gosper.hpp"
#include "../../../include/comb/graph_count.hpp"
#include "../../../include/comb/holonomic.hpp"
#include "../../../include/comb/interpolation.hpp"
#include "../../../include/comb/lagrange.hpp"
#include "../../../include/comb/min25.hpp"
#include "../../../include/comb/mobius.hpp"
#include "../../../include/comb/modint.hpp"
#include "../../../include/comb/multivariate.hpp"
#include "../../../include/comb/ntt.hpp"
#include "../../../include/comb/online.hpp"
#include "../../../include/comb/order.hpp"
#include "../../../include/comb/paths.hpp"
#include "../../../include/comb/permutation.hpp"
#include "../../../include/comb/permutation_group.hpp"
#include "../../../include/comb/permutation_rank.hpp"
#include "../../../include/comb/permutation_series.hpp"
#include "../../../include/comb/prime_power.hpp"
#include "../../../include/comb/probability.hpp"
#include "../../../include/comb/recurrence.hpp"
#include "../../../include/comb/rook.hpp"
#include "../../../include/comb/runtime_mod.hpp"
#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/series.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/sieve.hpp"
#include "../../../include/comb/structures.hpp"
#include "../../../include/comb/subgraphs.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/twelvefold.hpp"
#include "../../../include/comb/young.hpp"
using namespace cp;
int main(){
    assert((mint::C(5, 2) == 10 && mint::perm(5, 2) == 20));
    assert((Counting<>::bounded(5, 3, 2) == 3));
    assert((mint::multinomial({2, 2, 1}) == 30));
    assert((Counting<>::fixed_points(5, 2) == 20));
    assert((Counting<>::catalan(3) == 5 && Counting<>::ballot(3, 2) == 5));
    assert((Counting<>::narayana(4, 2) == 6));
    assert((Paths<>::avoid({2, 2}, {{1, 1}}) == 2));
    assert((Sequences<>::stirling1(4)[2] == 11));
    assert((Sequences<>::stirling2(5)[2] == 15));
    assert((Sequences<>::bell(5)[5] == 52));
    assert((Sequences<>::partitions(6)[6] == 11));
    assert((Counting<>::exactly({6, 6, 3, 1}, 1) == 3));
    assert((Sets<>::convolve({1,2}, {3,4}, Sets<>::XOR)[1] == 10));
    assert((Sets<>::subset({1,1,1,1}, {1,1,1,1})[3] == 4));
    assert((NTT<>::multiply({1,2,1}, {1,1})[2] == 3));
    assert((Poly{1,-1,-1}.inv(8)[7] == 21));
    assert((Poly{0,1}.exp(6)[5] * mint::fac(5) == 1));
    assert((Poly{0,1,1}.pow(3,7)[4] == 3));
    assert((Poly{1,0,1}.divmod(Poly{-1,1}).second == Poly{2}));
    assert((Poly{1,2,1}.shift(2) == Poly{9,6,1}));
    assert((Lagrange<>::coefficient({1,2,1}, 4) == 14));
    assert((Recurrence<>::infer({0,1,1,2,3,5}) == Poly{1,1}));
    assert((Recurrence<>::nth({0,1}, {1,1}, 10) == 55));
    assert((Interpolation<>::power_sum(10, 2) == 385));
    assert((Trees<>::degrees({2,2,1,1}) == 2));
    assert(([] { Trees<> g(3); g.edge(0,1); g.edge(1,2); g.edge(2,0); return g.count(); }() == 3));
    assert((Trees<>::det({{2,3},{1,2}}) == 1));
    assert((Burnside<>::necklaces(6,2,true) == 13));
    assert((mint(2).pow(-3) * 8 == 1 && !ModInt<12>(6).try_inv()));
    assert((ModInt<7>::lucas(100, 2) == 1));
    assert((PrimePower<2,8>().C(10,4) == 2));
    assert((Mobius(5).pairs(5,5) == 19));
    assert((Classic<ModInt<8>>::pascal(6)[2] == 7));
    assert((mint::C(2,2)+2*mint::C(3,2) == 7));
    assert((mint::C(7,3) == mint::C(4,3)+3*mint::C(4,2)+3*4+1));
    assert((Counting<>::circular(5) == 24));
    assert((Counting<>::cycle_lemma({1,-1,1,1}) == 2));
    assert((Classic<>::eulerian(4)[1] == 11));
    assert((Classic<>::lah(4,2) == 36));
    assert((Classic<>::paths(4)[4] == 9 && Classic<>::paths(3,true)[3] == 22));
    assert((Counting<>::avoid_events(2,{10,5,3,1}) == 3));
    assert((Counting<>::onto(4,3) == 36));
    assert((SetFPS<>::from_coeffs({0,2,3,5}).exp()[3] == 11));
    assert((Order::invert<int>({{},{0},{0},{0,1,2}},{1,3,4,10})[3] == 4));
    assert((Series<>::bernoulli(6)[6]*42 == 1));
    assert((Series<>::connected(3)[3] == 4 && Series<>::forests(3)[3] == 7));
    assert((Series<>::implicit(1,6,[](Poly g,int){ Poly x{0,1}; return std::make_pair(g-Poly{1}-x*g*g,Poly{1}-x*g*2); })[5] == 42));
    assert((Series<>::ode({1,1},{},1,5)[4]*24 == 10));
    assert((DP<>::power({{1,1},{1,0}},5)[0][0] == 8));
    assert((Recurrence<ModInt<1000>>::kitamasa({0,1},{1,1},20) == 765));
    assert((Recurrence<>::polynomial({1},{{1,1},{2,-4}},7)[6] == 132));
    assert((Burnside<>::binary(6,2) == 3));
    assert((Burnside<>::graphs(4) == 11));
    assert((GraphCount<>::best(2,{{0,1},{0,1},{1,0},{1,0}}) == 2));
    assert((GraphCount<>::even(3,{{0,1},{1,2},{2,0}}) == 2));
    assert((Series<>::tournaments(3)[3] == 2));
    assert((Series<>::bipartite(3)[3] == 7));
    assert((!GraphCount<>::tutte(4,{{0,1},{0,2},{0,3}},7)));
    assert((GraphCount<>::tutte_value(3,[](int s){return std::min(2,__builtin_popcount(s));},1,1) == 3));
    assert((Arithmetic::dirichlet<int>({0,1,1,1,1},{0,1,1,1,1})[4] == 3));
    assert((Arithmetic(5).totient_sum(10) == 32));
    assert((Arithmetic::prime_count(100) == 25));
    assert((PrimePower<2,8>::valuation(8)-2*PrimePower<2,8>::valuation(4) == 1));
    assert((DP<>::knapsack({1,2,3},3)[3] == 2));
    assert((DP<>::inversions(4,3)[3] == 6));
    assert((DP<>::digits("20",3)[0] == 7));
    assert((DP<>::connected({-1,0,0,0})[3] == 3));
    assert((DP<>::tree_colors(3,3) == 6));
    assert((Probability<>::mean({mint(1)/6,mint(2)/6,mint(2)/6,mint(1)/6})*2 == 3));
    assert((Probability<>::successes({mint(1)/2,mint(1)/3})[1] == mint(1)/2));
    assert((Probability<>::collect({mint(1)/2,mint(1)/2},2) == 3));
    assert((Probability<>::walk(2,5,mint(1)/2).second == 6));
    assert((Order::matching({{0,1},{0},{1,2}},3) == 3));
    assert((Order::width({{1,2,3},{3},{3},{}}) == 2));
    assert((Order::lis({3,1,4,2,5}) == 3));
    assert((PermutationRank::rank({2,0,1}) == 4));
    assert((Classic<>::gaussian(4,2,-1) == 2));
    assert((YoungDiagram<>({3,2}).tableaux()==5));
    assert((YoungDiagram<>::shape({3,1,4,2}) == std::vector<int>({2,2})));
    assert((YoungDiagram<>({2,1}).schur(3) == 8));
    assert((Online<>::cdq({1,0,0,0,0},{0,1,1})[4] == 5));
    assert(([] { Online<> z; z.push(1,3); return z.push(2,4); }() == 10));
    assert((Poly::interpolate({0,1,3},{1,2,10}) == Poly({1,0,1})));
    assert((Evaluation<>::geometric({1,2},3,2,3) == Poly({7,13,25})));
    assert((Convolution::any({-1,2},{3,4},10) == std::vector<int>({7,2,8})));
    assert((Convolution::bivariate({{1,1},{1,0}},{{1,1},{1,0}})[1][1] == 2));
    assert((Composition<>::project({1},{0,1,1},5) == Poly({0,0,1,3,1})));
    assert((Composition<>::compose({1,2,1},{0,1,1},5) == Poly({1,2,3,2,1})));
    assert((Composition<>::revert({0,1,-1},6) == Poly({0,1,1,2,5,14})));
    assert((mint::generalized(-3,4) == 15 && mint::generalized(mint(1)/2,2)*8 == -1));
    assert((mint::H(3,4)*mint(2).pow(4) == 240));
    assert((mint::C(8,5)*mint::C(5,2) == mint::C(8,2)*mint::C(6,3)));
    assert((mint::generalized(mint(1)/2+mint(3)/2,2) == 1));
    assert((mint::C(8,3)-mint::C(3,3) == 55));
    assert((Counting<>::differences({0,1,4,9}) == std::vector<mint>({0,1,2,0})));
    assert((Counting<>::moment(4,2) == 80));
    assert((Evaluation<>::to_falling({0,0,0,1}) == Poly({0,1,3,1})));
    assert((Counting<>::ranges(6,{1,0,2},{3,2,4}) == 7));
    assert((ExLucas<PrimePower<2,8>,PrimePower<3,9>>().C(10,4) == 66));
    assert((Trees<>::degree_distribution(3,{{0,1},{1,2},{0,2}})[1] == 2));
    assert((std::abs(FFT<>::multiply({0.5,0.5},{0.5,0.5})[1]-0.5) < 1e-9));
    assert((Counting<>::residue(6,4,1) == 12));
    assert((Counting<>::spaced(7,3,2) == 10));
    assert((Mobius(4).primitive_words(4,mint(2)) == 12));
    assert((Recurrence<>::coeff({1},{1,-4,4},5) == 192));
    assert((mint::binomial_series(mint(1)/2,4)[3]*16 == 1));
    assert(([] { Min25<> s(100); auto g=s.affine(0,1); return s.at(g,10); }() == 17));
    assert((Min25<>(10).sum(2,0,[](long long,int e,long long){return e+1;}) == 27));
    assert((2*Min25<>(10).totient()-1 == 63));
    assert(([] { BinomialMod b(72); return b.C(10,4)==66 && b.C(1000000000000000000LL,1)==64; }()));
    assert((DivisorTransform(3).gcd_convolution<int>({0,1,1,1},{0,1,1,1}) == std::vector<int>({0,7,1,1})));
    assert((DivisorTransform(3).lcm_convolution<int>({0,1,1,1},{0,1,1,1}) == std::vector<int>({0,1,3,3})));
    assert((Sequences<>::binomial_transform({1,1,1,1}) == Poly({1,2,4,8})));
    assert((Sequences<>::at_least({24,24,12,4,1}) == Poly({24,15,7,1,1})));
    assert((DP<>::distinct({1,2,1}) == 6));
    assert((Sequences<>::subset_sum({0,1,1,2},4) == Poly({2,4,4,4,2})));
    assert(([] { Sets<>::V a{1,2,3,4}; Sets<>::subset_zeta(a); return a==Sets<>::V{1,3,4,10}; }()));
    assert(([] { Sets<>::V a{0,1,1,8}; Sets<>::subset_mobius(a); return a==Sets<>::V{0,1,1,6}; }()));
    assert(([] { Sets<>::V g{10,6,7,4}; Sets<>::superset_mobius(g); return g==Sets<>::V{1,2,3,4}; }()));
    assert((Sets<>::selections({0,1,1,1},Sets<>::OR)==Sets<>::V({0,1,1,5})));
    assert((Sets<>::ranked_zeta({1,2,3,4})[1][3] == 5));
    assert(([] { auto a=SetFPS<>::from_coeffs({1,1,1,1}); return a.pow(3)[3]==9 && a*a.inv()==SetFPS<>::one(2); }()));
    assert((SetFPS<>::from_coeffs({0,1,1,1}).compose({0,1,mint(1)/2})[3] == 2));
    assert((SetFPS<>::from_coeffs({0,1,1,1}).project({0,0,0,1},4)==std::vector<mint>({0,1,2,0})));
    assert((DP<>::ranges(2999999998LL,{0,0,0},{1000000000,1000000000,1000000000}) == 6));
    assert((DP<>::inequalities("<><") == 5));
    assert((Counting<>::interval_sum({1,2,3}) == 20));
    assert((mint::falling(4,2)*mint(2).pow(2) == 48));
    assert((mint::batch_inv({2,3})[1]*3==1));
    assert((Counting<>::ranges_auto(6,{1,0,2},{3,2,4})==7));
    assert((RookBoard<>({3,2,4}).distribution()==std::vector<mint>({1,3,1,1})));
    assert((Structures<>::records(3,2,2)==2));
    assert((Structures<>::separated({2,2,1})==12));
    assert((Coefficients<>::increasing_runs({0,1,1},3)[3]==5));
    assert((Structures<>::cluster(4,2,"00")[4]==8));
    assert((Sets<>::subset_compact({1,1,1,1},{1,1,1,1})[3]==4));
    assert((Structures<>::runs(3,2,{1,2})[3]==6));
    assert((Counting<>::raney(2,3,2)==7));
    assert((Structures<>::dyck(Structures<>::parents("(()())"))=="(()())"));
    assert((Paths<>::corridor(2,{0,0,0},{0,1,2})==2));
    assert(((RuntimeMod<1>::set_mod(12),RuntimeMod<1>(5).pow(-1)==5 && !RuntimeMod<1>(6).try_inv())));
    assert((mint::generalized(-2,3)/mint::generalized(-3,3)==mint(2)/5));
    assert((mint(5).pow(2)==mint(3).pow(2)+2*mint(2)*2+mint(2)*4));
    assert((mint::generalized(4,2)+mint(2)*mint::generalized(2,1)+mint::generalized(5,1)==mint::C(6,2)));
    assert((Classic<>::eulerian(3)[1]*mint::C(3,3)+mint::C(4,3)==8));
    assert((Burnside<>::inventory({2,2,2})==16));
    assert((Structures<>::rooted(5)[5]==9));
    assert((Structures<>::unrooted(6)[6]==6));
    assert((Paths<>::lgv({{0,0},{1,0}},{{1,1},{2,1}})==1));
    assert((Coefficients<>::cycle({0,1},5)[4]*mint::fac(4)==6));
    assert((Coefficients<>::riordan({1,1,1,1,1},{0,1,1,1,1},4,2)==6));
    assert((Coefficients<>::diagonal({{1,-1},{-1}},4)[4]==70));
    assert((Coefficients<>::macmahon({{1,2},{3,4}},{1,1})==10));
    assert((Coefficients<>::good({1,1},{1,1},3,2,1,0)==1));
    assert((Poly({1,2,3}).mul_pre({1,2,3},3)==Poly({1,4,10})));
    assert((Probability<>::exit_moments({{mint(1)/2}},2)[2][0]==6));
    assert((Structures<>::occurrence(3,2,"00",true)==std::vector<mint>({5,1,2,0})));
    assert((Trees<>::pencil({{1,0},{0,2}},{{1,0},{0,0}})==std::vector<mint>({2,2,0})));
    assert((SetFPS<ModInt<2>>::from_coeffs({0,1,1,1}).partitions()[2]==1));
    assert(([] { ProductTree<> p({0,2,3}); return p.eval({1,1})==Poly({1,3,4}) && p.interpolate({1,5,10})==Poly({1,0,1}); }()));
    assert((DivisorTransform(6).gcd_subsets({0,0,2,1,0,0,1},2)==std::vector<mint>({0,2,3,1,0,0,0})));
    assert(([] { Trees<> g(3,1); g.arc(0,1,2); g.arc(0,2,3); g.arc(2,1,5); g.arc(2,0,7); return g.count(); }()==39));
    assert((GraphCount<>::trails(2,{{0,1},{0,1},{1,0}},0,1)==2));
    assert((Poly{1,-1}.inv(129)==Poly(129,1)));
    assert((ModInt<13>::binomial_range(23,8,12)==std::vector<ModInt<13>>({6,10,1,0,0})));
    assert(([] { Poly f{0,0,3,1,0}; auto g=f; g>>=2; return f.ord()==2 && f.deg()==3 && g==Poly({3,1,0}) && (g<<2)==f; }()));
    assert(([] { LinearRecurrence<> r({0,1},{1,1}); return r.nth(10)==55 && r.nth(12)==144 && r.kitamasa(12)==144; }()));
    assert((NTT<>::middle_product({2,1},{3,4,5,6})==std::vector<mint>({11,14,17})));
    assert((Poly{0,1,0,mint(1)/6}.exp(5)[4]*mint::fac(4)==5));
    assert(([] { Poly f(34,1); f[0]=0; auto g=f.exp(34); return g.log(34)==f; }()));
    assert((Poly{2,0,-2}.gcd({-3,3})==Poly({-1,1})));
    assert(([] { Poly a{1,1}, d{-1,0,0,1}; auto [g,u,v]=a.xgcd(d); auto t=a*u+d*v; t.trim(); return g==Poly{1} && t==g && a.inv_mod(d)==Poly({1,-1,1})/2; }()));
    assert(([] { Poly p{1,2,1}, q{1,0,-1}; auto g=p.gcd(q); return Recurrence<>::coeff(p.divmod(g).first,q.divmod(g).first,100)==2; }()));
    assert(([] { RootedForests<> g(3); g.edge(0,1,2); g.edge(1,2,3); return g.fixed({0,2})==5; }()));
    assert(([] { RootedForests<> g(3); g.edge(0,1); g.edge(1,2); return g.distribution()==std::vector<mint>({0,3,4,1}) && g.distribution({1,0,1})[2]==2; }()));
    assert((BinomialMod(1073741824,0).C(1000000000005LL,6)==823187456));
    assert(([] { cp::Poly a{1,0,1}, b{0,1}; auto [g,u,v]=a.xgcd(b); auto t=u*a+v*b; t.trim(); return t==g && g==cp::Poly{1}; }()));
    assert(([] { auto r=cp::Poly{1,2,3,5}.pade(); return r && r->first==cp::Poly({1,1}) && r->second==cp::Poly({1,-1,-1}); }()));
    assert(([] { auto a=Twelvefold<>::count(4,3); return a[0][2]==36 && a[1][2]==3 && a[2][2]==6 && a[3][2]==1; }()));
    assert((Twelvefold<>::count(6,3)[3][2]==3));
    assert((ModInt<7>::choose(100,2,0)==1 && mint::decimal("998244354")==1));
    assert((ModInt<7>::multinomial_lucas({7,1,1})==2 && ModInt<7>::multinomial_lucas({6,1})==0));
    assert((ModInt<2>::nonzero_count(10)==4));
    assert((Sieve(12).multiplicative<int>([](int,int e,int){return e+1;})[12]==6));
    assert(([] { long long s=0; Sieve::blocks(6,[&](auto l,auto r,auto q){ s+=(r-l+1)*q; }); return s==14; }()));
    assert((Counting<>::discrete_sum({0,1,4},5)==30));
    assert(([] { auto r=Gosper<>::solve({2,2},{0,1},2,1); return r && r->first.eval(3)==r->second.eval(3)/3; }()));
    assert((Counting<>::residue_pair(2,{{0,0},{1,1}},2,2,1,1)==2));
    assert((Coefficients<>::bounded({2,2},{{{1,0},0,2},{{0,1},0,2},{{1,1},0,2}})==3));
    assert((Sequences<>::sieve({3,3,1},{0,1,4})==5));
    assert(([] { SetFPS<>::Workspace w; auto a=SetFPS<>::from_coeffs({1,2}); return a.multiply(a,w)[1]==4; }()));
    assert((Poly::product({{1,1},{1,0,1},{1,1}},4)==Poly({1,2,2,2})));
    assert((Poly{1}.div_sparse({{0,1},{1,-1},{2,-1}},6)==Poly({1,1,2,3,5,8})));
    assert((Poly{0,1}.pow_mod(5,{-1,-1,1})==Poly({3,5})));
    assert(([] { auto f=Series<>::egf({1,1,1,1}); return Series<>::counts(f.diff()<<1)==Poly({0,1,2,3}); }()));
    assert((Series<>::ode({1},{1},0,6)[5]*mint::fac(5)==1));
    assert(([] { std::vector<mint> a{1,2}; NTT<>::transform(a); auto b=NTT<>::doubling(a); return b[0]==3 && b[2]==-1; }()));
    assert(([] { Online<>::Fixed z({2,3}); z.push(4); auto x=z.push(5); z.reset(); return x==22 && z.push(1)==2; }()));
    assert((LinearRecurrence<>({0,1},{1,1}).sum(2,6)==11));
    assert((LinearRecurrence<>({0,1},{1,1}).stride(1,2,4)==Poly({1,2,5,13})));
    assert((AvoidWords<>("01",{"11"}).recurrence().nth(5)==13));
    assert((Burnside<>::bracelets({2,2,2})==11));
    assert(([] { Trees<> t(3); t.edge(0,1,2); t.edge(1,2); t.edge(2,0); return t.through(0,1,2)==4 && t.count()==5; }()));
    assert(([] { RootedForests<> g(3); g.edge(0,1); g.edge(1,2); return g.minor({0},{1})==-1; }()));
    assert(([] { Subgraphs<> g(3); g.edge(0,1); g.edge(1,2); g.edge(2,0); return g.connected()[7]==4; }()));
    assert(([] { Subgraphs<> g(3); g.edge(0,1); g.edge(1,2); return g.components()==Poly({0,1,2,1}); }()));
    assert(([] { Subgraphs<> g(3); g.edge(0,1); g.edge(1,2); return g.independence()==Poly({1,3,1,0}); }()));
    assert(([] { Subgraphs<> g(3); g.edge(0,1); g.edge(1,2); return g.matching_polynomial()==Poly({0,-2,0,1}); }()));
    assert(([] { Subgraphs<> g(3); g.edge(0,1); g.edge(1,2); return g.chromatic().eval(3)==12; }()));
    assert((Series<>::blocks(4)==Poly({0,0,1,1,10})));
    assert((Poly{1,1,1}.pow(3,4)==Poly({1,3,6,7})));
    assert(([] { MultiFPS<> b({2,2}); return b.multiply({0,1,1,0},{0,1,1,0})==Poly({0,0,0,2}); }()));
    assert(([] { MultiFPS<> b({4,3}); Poly q(12); q[0]=1; q[1]=q[4]=q[5]=-1; return b.inv(q)[b.index({3,2})]==25; }()));
    assert((MultiBostan<>::coeff({{{0,0},1}},{{{0,0},1},{{1,0},-1},{{0,1},-1}},{5,2})==21));
    assert((Recurrence<>::coeff({1},{1,-1,-1},10)==89));
    assert((Holonomic<>::block({{{0,1}}},4)[0][0].eval(2)==120));
    assert((Holonomic<>::nth({1,1},{{1},{-1},{1,-1}},6)==76));
}
