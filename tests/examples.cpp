#include "../snippets/burnside.hpp"
#include "../snippets/counting.hpp"
#include "../snippets/fps.hpp"
#include "../snippets/interpolation.hpp"
#include "../snippets/lagrange.hpp"
#include "../snippets/mobius.hpp"
#include "../snippets/modint.hpp"
#include "../snippets/ntt.hpp"
#include "../snippets/paths.hpp"
#include "../snippets/prime_power.hpp"
#include "../snippets/recurrence.hpp"
#include "../snippets/sequences.hpp"
#include "../snippets/sets.hpp"
#include "../snippets/trees.hpp"
using namespace comb;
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
}
