#include "persistent_string.hpp"
#include "brackets.hpp"
#include "sparse_ac.hpp"
#include "sam.hpp"
#include "range_successor.hpp"
#include <set>
using namespace std;

int main() {
  mt19937 rng(885);
  auto rnd = [&](int n) { return int(rng() % (n + 1)); };
  auto word = [&](int n) {
    string s(n, 'a');
    for (char &c : s) c += rnd(2);
    return s;
  };
  auto lift = [](char c) { return cp::Brackets::scan(string_view(&c, 1)); };
  cp::PersistentString tree(cp::Brackets{}, lift, plus<cp::Brackets>{}, 12);
  vector<int> root{tree.build("(()())")};
  vector<string> ref{"(()())"};
  for (int i = 0; i < 5000; ++i) {
    int j = rnd(i), v = root[j];
    string s = ref[j], x(rnd(10), '(');
    for (char &c : x) if (rnd(1)) c = ')';
    int l = rnd(s.size()), r = rnd(s.size());
    if (l > r) swap(l, r);
    switch (rnd(4)) {
      case 0: v = tree.insert(v, l, x); s.insert(l, x); break;
      case 1: v = tree.erase(v, l, r); s.erase(l, r - l); break;
      case 2: v = tree.replace(v, l, r, x); s.replace(l, r - l, x); break;
      case 3: v = tree.reverse(v, l, r); reverse(s.begin() + l, s.begin() + r); break;
      default: v = tree.reverse(v, 0, s.size()); reverse(s.begin(), s.end());
    }
    ref.push_back(s); root.push_back(v);
    int before = tree.nodes();
    assert(tree.str(v) == s && tree.str(root[j]) == ref[j]);
    l = rnd(s.size()); r = rnd(s.size());
    if (l > r) swap(l, r);
    auto a = tree.prod(v, l, r), b = cp::Brackets::scan(s.substr(l, r - l));
    assert(a.open == b.open && a.close == b.close && a.pairs == b.pairs);
    assert(tree.nodes() == before);
  }
  for (int j = 0; j < (int)root.size(); ++j) assert(tree.str(root[j]) == ref[j]);

  cp::SparseAC<char> bytes;
  int terminal = bytes.insert("a\0b");
  bytes.build();
  assert(bytes.counts("a\0ba\0b")[terminal] == 2);
  cp::SparseAC<long long> ac;
  for (int it = 0; it < 500; ++it) {
    ac.clear();
    vector<vector<long long>> p(rnd(12));
    vector<int> id;
    for (auto &w : p) {
      w.resize(rnd(6));
      for (auto &c : w) c = (rnd(3) - 2) * 10000000000LL;
      id.push_back(ac.insert(w));
    }
    ac.build(); ac.build();
    vector<long long> text(rnd(25));
    for (auto &c : text) c = (rnd(4) - 2) * 10000000000LL;
    vector<int> score(ac.size());
    for (int v : id) ++score[v];
    ac.fold_down(score, plus<int>());
    auto f = ac.counts(text);
    int sum = score[0];
    ac.scan(text, [&](int v) { sum += score[v]; });
    for (int i = 0; i < (int)p.size(); ++i) {
      int cnt = 0;
      for (int j = 0; j + p[i].size() <= text.size(); ++j)
        cnt += equal(p[i].begin(), p[i].end(), text.begin() + j);
      assert(f[id[i]] == cnt);
      sum -= cnt;
    }
    assert(!sum);

    int n = rnd(13);
    string s = word(n);
    cp::suffix_automaton<3> sam;
    auto ids = sam.insert(s);
    cp::RangeSuccessor idx(sam, ids, cp::endpos_tree(n));
    for (int q = 0; q < 40; ++q) {
      int l = rnd(n), r = rnd(n);
      if (l > r) swap(l, r);
      set<string> all;
      for (int i = l; i < r; ++i)
        for (int j = i + 1; j <= r; ++j)
          all.insert(s.substr(i, j - i));
      auto x = word(rnd(10));
      auto pos = all.upper_bound(x);
      assert(idx.next(l, r, x) == (pos == all.end() ? "" : *pos));
    }
  }
}
