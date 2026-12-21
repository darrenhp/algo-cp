#include "aho_corasick.hpp"
#include "border_tree.hpp"
#include "eertree.hpp"
#include "sam.hpp"
#include "suffix_array.hpp"
#include "trie.hpp"
#include <random>
#include <set>

using namespace std;

int main() {
  string bytes{char(255), 0, char(255)};
  cp::Trie<256, 0> trie;
  cp::AhoCorasick<256, 0> ac;
  cp::Eertree<256, 0> pam;
  cp::suffix_automaton<256, 0> sam;
  trie.reserve(3); ac.reserve(3); pam.reserve(3);
  for (int round = 0; round < 2; ++round) {
    assert(trie.size() == 1 && ac.size() == 1 && pam.size() == 2 && sam.size() == 1);
    int u = trie.insert(bytes);
    assert(trie.count(bytes) == 1 && trie.erase(bytes));
    trie.for_each_edge(0, [](int, int) { assert(false); });
    assert(trie.insert(bytes) == u);
    int v = ac.insert(bytes); ac.build();
    assert(ac.counts(bytes)[v] == 1 && ac.step_code(0, 255) == 1);
    for (char c : bytes) pam.push(c);
    assert(pam.t[pam.last].len == 3);
    sam.insert(bytes);
    assert(sam.go(0, bytes[0]) > 0 && sam.match(bytes).back().second == 3);
    trie.clear(); ac.clear(); pam.clear(); sam.clear();
  }

  mt19937 rng(12345);
  for (int it = 0; it < 500; ++it) {
    int n = rng() % 13;
    string s;
    vector<int> a, b;
    for (int i = 0; i < n; ++i) {
      int x = rng() % 3;
      s += char('a' + x); a.push_back(x * 1000000000); b.push_back(x);
    }
    auto sa = cp::SuffixArray::compressed(a, true);
    assert(sa.has_rmq() && sa.sa == cp::SuffixArray(s).sa);
    for (int k = 0; k < 100; ++k) {
      auto pos = [&]() { return int(rng() % (n + 1)); };
      int l = pos(), r = pos(), x = pos(), y = pos();
      if (l > r) swap(l, r);
      if (x > y) swap(x, y);
      int c = s.compare(l, r - l, s, x, y - x);
      assert(sa.compare(l, r, x, y) == (c > 0) - (c < 0));
    }
    for (bool lift : {false, true}) {
      auto t = cp::BorderTree::from_sequence(a, lift);
      for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= i; ++j) {
          int k = j;
          while (s.substr(0, k) != s.substr(i - k, k)) --k;
          assert(t.longest_at_most(i, j) == k);
        }
    }
    using P = cp::Eertree<3, 0, int>;
    P p(b);
    assert(P::min_parts(b) == cp::Eertree<>::min_parts(s));
    auto f = p.counts();
    vector<int> d(p.size(), 1); d[1] = 0;
    p.fold_down(d, plus<int>());
    int total = 0;
    for (int i = 2; i < p.size(); ++i) total += d[i] * p.t[i].hits;
    assert(total == accumulate(f.begin() + 2, f.end(), 0));

    cp::sparse_suffix_automaton sp;
    auto ids = sp.insert(a), cnt = sp.counts(ids);
    multiset<vector<int>> words;
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j <= n; ++j)
        words.emplace(a.begin() + i, a.begin() + j);
    set<vector<int>> unique(words.begin(), words.end());
    cp::substring_order all(sp, ids), one(sp);
    assert(sp.distinct() == (long long)unique.size() && one.size() == sp.distinct());
    int k = 0;
    for (auto &w : words) assert(all.kth_codes(++k) == w);
    assert(all.kth_codes(k + 1).empty());
    k = 0;
    for (auto &w : unique) {
      assert(one.kth_codes(++k) == w);
      int v = 0;
      for (int c : w) v = sp.next(v, c);
      assert(cnt[v] == (int)words.count(w));
    }
    cp::suffix_automaton<> dense;
    dense.insert(s);
    cp::AhoCorasick<> m;
    m.insert("ab"); m.insert("bab"); m.insert(s); m.build();
    string text = "cab" + s + "baba";
    vector<int> hits(m.size()); hits[0] = 1;
    auto add = [&](int v) { ++hits[v]; };
    int cut = rng() % (text.size() + 1);
    auto x = text.substr(0, cut), y = text.substr(cut);
    m.scan(y, add, m.scan(x, add));
    m.fold_up(hits, plus<int>());
    assert(hits == m.counts(text));
    vector<int> lengths;
    auto save = [&](int, int l) { lengths.push_back(l); };
    dense.scan(y, save, dense.scan(x, save));
    decltype(sp)::Match state{};
    for (int i = 0; i < (int)text.size(); ++i) {
      state = sp.advance(state, (text[i] - 'a') * 1000000000);
      int len = i + 1;
      while (s.find(text.substr(i + 1 - len, len)) == string::npos) --len;
      assert(state.second == len && lengths[i] == len);
    }
  }
}
