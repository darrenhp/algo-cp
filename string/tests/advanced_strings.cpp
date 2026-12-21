#include "hamming_ntt.hpp"
#include "aho_corasick.hpp"
#include "bidirectional_lce.hpp"
#include "linear_recurrence.hpp"
#include "lyndon.hpp"
#include "lyndon_tree.hpp"
#include "runs.hpp"
#include "suffix_array.hpp"
#include "wavelet_matrix.hpp"
#include "z_function.hpp"
#include <map>
#include <random>
using namespace std;

void check(const string &s) {
  int n = s.size();
  cp::BidirectionalLCE<cp::SA> d(s);
  auto &a = d.fwd;
  cp::MinSuffixIndex index(a);
  cp::LyndonTree tree(a.rank);
  auto roots = cp::lyndon(s);
  assert(roots.size() == tree.roots.size());
  for (int i = 0; i < (int)roots.size(); ++i) {
    auto v = tree.t[tree.roots[i]];
    assert(roots[i] == make_pair(v.l,v.r));
  }
  auto lengths = tree.fold<int>([](int) { return 1; }, [](auto &, int x, int y) { return x+y; });
  for (int i = 0; i < tree.size(); ++i) {
    auto v = tree.t[i];
    assert(lengths[i] == v.r-v.l);
    if (!v.leaf()) {
      assert(tree.t[v.left].parent == i && tree.t[v.right].parent == i);
      assert(index.query(a,v.l+1,v.r) == tree.t[v.right].l);
    }
  }
  map<pair<int,int>,int> squares;
  for (int l = 0; l <= n; ++l) {
    assert(index.query(a,l,l) == l);
    int longest = 0;
    for (int r = l+1; r <= n; ++r) {
      int best = r-1;
      for (int i = r-2; i >= l; --i) if (s.compare(i,r-i,s,best,r-best) < 0) best = i;
      assert(index.query(a,l,r) == best);
      if (best == l) longest = r-l;
      int h = (r-l)/2;
      if (2*h == r-l && !s.compare(l,h,s,l+h,h)) ++squares[{l,h}];
    }
    if (l < n) assert(tree.length(l) == longest);
  }
  auto ranges = cp::runs(s,d.fwd,d.rev);
  assert(cp::count_squares(ranges) == (long long)squares.size());
  cp::square_groups(ranges,[&](int l, int r, int h) {
    for (int i = l; i < r; ++i) assert(squares.erase({i,h}) == 1);
  });
  assert(squares.empty());
}

int main() {
  mt19937 rng(15);
  using R = cp::LinearRecurrence<>;
  for (int mask = 1; mask < 4096; ++mask) {
    string s;
    for (int i = mask; i > 1; i >>= 1) s += char('a'+i%2);
    check(s);
    cp::AC<2> ac;
    int u = ac.insert(s);
    ac.build();
    auto [p,q] = R::avoiding_fraction(cp::z_function(s),2);
    int n = rng()%200;
    assert(R::coefficient(p,q,n) == ac.count_avoiding(n,{u},998244353));
  }
  check(string(70,'a'));
  check(string("a\0\xff" "a\0\xff",6));
  for (int it = 0; it < 200; ++it) {
    string s;
    for (int j = 0; j < 30; ++j) s += char(rng()%5);
    check(s);
    cp::AC<3> ac;
    vector<int> ends;
    for (int i = rng()%7; i; --i) {
      string p;
      for (int j = rng()%6; j; --j) p += char('a'+rng()%3);
      ends.push_back(ac.insert(p));
    }
    ac.build();
    int n = rng()%400;
    assert(R::avoiding(ac,ends,n) == ac.count_avoiding(n,ends,998244353));
    using M = cp::LinearRecurrence<7>;
    assert(M::avoiding(ac,ends,n) == ac.count_avoiding(n,ends,7));
  }
  for (int d : {1, 2, 3, 31, 32, 63, 64, 129, 513}) {
    vector<int> a(d), c(d);
    for (int &x : a) x = rng()%998244353;
    for (int &x : c) x = rng()%998244353;
    c.back() = 0;
    auto n = (1ULL<<61)+rng();
    assert(cp::convolution998(a,c) == R::Multiply{}(a,c));
    assert(R::nth(a,c,n,cp::convolution998) == R::nth(a,c,n));
  }
  assert(R::nth({0,1},{1,1},50) == 607336789);
  assert(R::nth({1},{1},~0ULL) == 1);
}
