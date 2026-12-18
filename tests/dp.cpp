#include "aho_corasick.hpp"
#include "border_tree.hpp"
#include "eertree.hpp"
#include "kmp.hpp"
#include "kmp_dfa.hpp"
#include "manacher.hpp"
#include "sam.hpp"
#include "subsequence_automaton.hpp"
#include "trie.hpp"
#include <bits/stdc++.h>
using namespace std;

string word(int n, int mask) {
  string s(n, 'a');
  for (int i = 0; i < n; ++i)
    if (mask >> i & 1)
      s[i] = 'b';
  return s;
}
int main() {
  for (int n = 0; n <= 9; ++n)
    for (int mask = 0; mask < (1 << n); ++mask) {
      string s = word(n, mask);
      cp::BorderTree bt(s, true), plain(cp::prefix_function(s));
      assert(plain.parent == bt.parent);
      vector<int> depth(n + 1, 1);
      depth[0] = 0;
      bt.fold_down(depth, plus<int>());
      assert(depth == bt.depth);
      auto count = bt.counts();
      for (int i = 0; i <= n; ++i) {
        int cnt = 0;
        for (int j = 0; j + i <= n; ++j)
          cnt += s.compare(j, i, s, 0, i) == 0;
        assert(cnt == count[i]);
        auto is = [&](int x, int k) {
          return s.compare(x - k, k, s, 0, k) == 0;
        };
        vector<int> borders;
        for (int k = i; k > 0; --k)
          if (is(i, k))
            borders.push_back(k);
        assert(bt.borders(i, true) == borders);
        for (int k = 0; k <= i; ++k)
          assert(bt.jump(i, k) == (k < (int)borders.size() ? borders[k] : 0));
        for (int j = 0; j <= i; ++j) {
          int k = j;
          while (k && (!is(i, k) || !is(j, k)))
            --k;
          assert(bt.lca(i, j) == k && plain.lca(i, j) == k);
          k = max(j - 1, 0);
          while (k && (!is(i, k) || !is(j, k)))
            --k;
          assert(bt.common_border(i, j) == k);
        }
      }
      set<string> seq, sub;
      for (int m = 0; m < (1 << n); ++m) {
        string x;
        for (int i = 0; i < n; ++i)
          if (m >> i & 1)
            x += s[i];
        seq.insert(x);
      }
      subsequence_automaton<2> a(s);
      assert(a.distinct_count() == (int)seq.size() - 1);
      assert(a.distinct_count(7, true) == int(seq.size() % 7));
      samlib::suffix_automaton<2> sam;
      sam.insert(s);
      vector<long long> ways(sam.size(), 1);
      sam.dag_dp(ways,
                 [](int, int, int, long long &x, long long y) { x += y; });
      for (int l = 0; l < n; ++l)
        for (int r = l + 1; r <= n; ++r)
          sub.insert(s.substr(l, r - l));
      assert(ways[0] == 1 + (long long)sub.size());
      cp::Trie<2> trie;
      for (auto x : sub)
        trie.insert(x);
      vector<int> f(trie.t.size());
      for (int i = 0; i < (int)f.size(); ++i)
        f[i] = trie.t[i].end;
      trie.tree_dp(f, [](int, int, int, int &x, int y) { x += y; });
      assert(f[0] == (int)sub.size());
      vector<int> parts(n + 1);
      parts[0] = 1;
      for (int r = 1; r <= n; ++r)
        for (int l = 0; l < r; ++l) {
          auto t = s.substr(l, r - l);
          if (t == string(t.rbegin(), t.rend()))
            parts[r] += parts[l];
        }
      assert(cp::Manacher(s).partition_dp(
                 1, 0, [](int, int, int x, int &y) { y += x; }) == parts);
      assert(cp::Eertree<2>::count_parts(s) == parts[n]);
      assert(cp::Eertree<2>::count_parts(s, 3) == parts[n] % 3);
    }
  for (int m = 0; m <= 4; ++m)
    for (int mask = 0; mask < (1 << m); ++mask) {
      auto p = word(m, mask);
      cp::KmpDfa<2> dfa(p);
      cp::AhoCorasick<2> ac;
      int v = ac.insert(p), w = ac.insert("ba");
      ac.insert("aaab");
      ac.build();
      for (int n = 0; n <= 7; ++n) {
        string text(n, '?');
        if (n)
          text[n / 2] = 'a';
        int best = 0, good = 0;
        for (int b = 0; b < (1 << n); ++b) {
          string x = word(n, b);
          good += x.find(p) == string::npos && x.find("ba") == string::npos;
          if (n && x[n / 2] != 'a')
            continue;
          int score = 0;
          for (int i = 0; i + m <= n; ++i)
            score += x.compare(i, m, p) == 0;
          best = max(best, score);
        }
        assert(dfa.max_matches(text) == best);
        assert(ac.count_avoiding(n, {v, w}, 7) == good % 7);
      }
      vector<int> a(ac.t.size(), 1);
      ac.fold_up(a, plus<int>());
      assert(a[0] == (int)ac.t.size());
    }
  cout << "DP and border tree checks OK\n";
}
