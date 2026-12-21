#include "sam.hpp"
#include "border_tree.hpp"
#include "kmp_dfa.hpp"
#include "aho_corasick.hpp"
#include "eertree.hpp"
#include <string>
#include <random>
using namespace std;

int main() {
  mt19937 rng(20261221);
  auto word = [&](int n) {
    string s(n, 'a');
    for (auto &c : s) c += rng() % 3;
    return s;
  };
  for (int it = 0; it < 500; ++it) {
    string s = word(1 + rng() % 26), b = word(rng() % 6);
    cp::BorderTree tree(s);
    for (int v = 0; v <= tree.n; ++v) {
      for (bool self : {false, true}) {
        vector<int> flat;
        for (auto g : tree.groups(v, self)) {
          for (int x = g.first; x >= g.last(); x -= g.step) flat.push_back(x);
        }
        assert(flat == tree.borders(v, self));
      }
    }
    cp::KmpDfa<> a(s);
    cp::BlockJump<> jump(a, b, [&](int v) { return v == tree.n; });
    for (int x = 0; x < a.states(); ++x) {
      int v = x, score = 0;
      for (int k = 0; k <= 20; ++k) {
        assert(jump.apply(k, x) == make_pair(v, 1LL * score));
        for (char c : b) {
          v = a.step(v, c);
          score += v == tree.n;
        }
      }
    }
    auto f = cp::Eertree<>::partition_dp(s, 1LL, 0LL, plus<>(), [](long long x, int) { return x; });
    for (int i = 1; i <= tree.n; ++i) {
      long long sum = 0;
      for (int j = 0; j < i; ++j) {
        if (equal(s.begin()+j, s.begin()+i, make_reverse_iterator(s.begin()+i))) sum += f[j];
      }
      assert(f[i] == sum);
    }
    cp::SAM<> sam;
    vector<vector<int>> ids;
    vector<string> docs;
    for (int j = 0; j < 6; ++j) {
      docs.push_back(word(rng() % 12));
      ids.push_back(sam.insert(docs.back()));
    }
    cp::LinkTree t(sam);
    auto cnt = t.path_union_counts(ids);
    assert(cnt[0] == 6);
    for (auto &d : docs) {
      for (int i = 0; i < (int)d.size(); ++i) {
        int v = 0;
        for (int j = i; j < (int)d.size(); ++j) {
          v = sam.go(v, d[j]);
          string sub = d.substr(i, j-i+1);
          assert(cnt[v] == ranges::count_if(docs, [&](auto &w) { return w.contains(sub); }));
        }
      }
    }
    cp::AC<> ac;
    vector<int> terminals;
    for (auto &d : docs) terminals.push_back(ac.insert(d));
    ac.build();
    vector<int> score(ac.size()), keys;
    for (int v : terminals) ++score[v];
    ac.fold_down(score, plus<>());
    ac.scan(s, [&](int v) { keys.push_back(v); });
    int total = 0;
    for (auto [v,p] : cp::LinkTree::from_ac(ac).virtual_tree(keys))
      total += score[v] - (p < 0 ? 0 : score[p]);
    assert(total == ranges::count_if(docs, [&](auto &w) { return s.contains(w); }));
  }
  cp::KmpDfa<> a("a");
  cp::BlockJump<unsigned long long> jump(a, "a", [](int v) { return v; });
  assert(jump.apply(~0ULL).second == ~0ULL);
  auto t = cp::LinkTree::from_parent({-1,0,1,1,-1});
  assert(t.path_union_counts({{2,2,3},{}}, 1) == vector<int>({0,2,1,1,0}));
}
