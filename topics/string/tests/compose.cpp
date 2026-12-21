#include "sam.hpp"
#include "aho_corasick.hpp"
#include "border_tree.hpp"
#include "eertree.hpp"
#include "kmp_dfa.hpp"
#include "rolling_hash.hpp"
#include "dynamic_hash.hpp"
#include "subsequence_automaton.hpp"
#include "suffix_array.hpp"
#include <random>
#include <set>
using namespace std;

void check_tree(const cp::LinkTree &t) {
  cp::LinkTreeLifting lift(t);
  for (int v = 0; v < t.size(); ++v) {
    auto [l, r] = t.subtree(v);
    int x = v;
    for (int k = 0; k <= t.dep[v] + 1; ++k) {
      assert(t.jump(v, k) == x && lift.kth_ancestor(v, k) == x);
      if (x >= 0) x = t.par[x];
    }
    for (int u = 0; u < t.size(); ++u) {
      set<int> ancestors;
      for (int i = u; i >= 0; i = t.par[i]) ancestors.insert(i);
      assert(bool(ancestors.count(v)) == (l <= t.tin[u] && t.tin[u] < r));
      int z = v;
      while (z >= 0 && !ancestors.count(z)) z = t.par[z];
      assert(t.lca(u, v) == z);
    }
  }
}

int main() {
  cp::SAM<> sam("ababa");
  assert(sam.distinct() == 9);
  sam.build("ab");
  assert(sam.distinct() == 3);
  sam.for_each_edge(0, [&](int c, int v) { assert(sam.next(0, c) == v); });
  int prev = 3;
  sam.for_each_desc([&](int v) { assert(sam.len(v) <= prev); prev = sam.len(v); });
  vector<int> a(sam.size(), 1);
  sam.fold_up(a, plus<int>());
  assert(a[0] == sam.size());
  a.assign(sam.size(), 1);
  sam.fold_down(a, plus<int>());
  assert(a == vector<int>({1, 2, 2}));
  cp::AC<2> ac;
  for (auto s : {"ab", "bab", "aba", "abb", "bba"}) ac.insert(s);
  ac.build();
  check_tree(cp::LinkTree::from_ac(ac));
  check_tree(cp::LinkTree::from_border(cp::BorderTree("ababababa")));
  cp::PAM<> pam("abacaba");
  check_tree(cp::LinkTree::from_pam(pam));
  int groups = 0;
  pam.for_each_series(pam.last, [&](int v) { ++groups; assert(v > 1); });
  assert(groups == 3);
  cp::SA sa = cp::SA::with_rmq("ababa");
  cp::RH h("ababa");
  cp::DRH d("ababa");
  assert(sa.lcp(0, 2) == 3 && h.lcp(0, 2) == 3 && d.lcp(0, 2) == 3);
  assert(cp::longest_common_substring({}).empty());
  mt19937 rng(112);
  auto word = [&]() {
    string s(rng() % 9, 'a');
    for (char &c : s) c += rng() % 2;
    return s;
  };
  for (int it = 0; it < 500; ++it) {
    string x = word(), y = word(), z = word();
    auto common = cp::longest_common_substring<2>({x, y, z});
    for (auto &s : {x, y, z}) assert(s.find(common) != string::npos);
    set<string> all;
    for (int l = 0; l < (int)x.size(); ++l)
      for (int r = l + 1; r <= (int)x.size(); ++r) {
        auto w = x.substr(l, r - l);
        all.insert(w);
        if (y.find(w) != string::npos && z.find(w) != string::npos) assert(w.size() <= common.size());
      }
    cp::Subseq<2> first(x), second(y);
    auto f = cp::product_dp(first, second, [](int, int) { return 1; },
      [](int, int, int, int, int, int &v, int u) { v += u; });
    set<string> distinct;
    for (int mask = 0; mask < (1 << x.size()); ++mask) {
      string sub;
      for (int i = 0; i < (int)x.size(); ++i) if ((mask >> i) & 1) sub += x[i];
      if (second.is_subsequence(sub)) distinct.insert(sub);
    }
    assert(f[0][0] == (int)distinct.size());
    cp::SAM<2> index(x);
    cp::KmpDfa<2> kmp("ab");
    auto g = cp::product_dp(index, kmp, [](int, int q) { return int(q < 2); },
      [](int, int q, int, int, int, int &a, int b) { if (q != 2) a += b; });
    int valid = 1;
    for (const auto &w : all) valid += w.find("ab") == string::npos;
    assert(valid == g[0][0]);
  }
}
