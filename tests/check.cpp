#include "aho_corasick.hpp"
#include "bitset_match.hpp"
#include "brackets.hpp"
#include "de_bruijn.hpp"
#include "dynamic_hash.hpp"
#include "eertree.hpp"
#include "kmp.hpp"
#include "kmp_dfa.hpp"
#include "lyndon.hpp"
#include "manacher.hpp"
#include "rle.hpp"
#include "rolling_hash.hpp"
#include "runs.hpp"
#include "sam.hpp"
#include "sam_lct_hook.hpp"
#include "sequence_dp.hpp"
#include "subsequence_automaton.hpp"
#include "suffix_array.hpp"
#include "suffix_stats.hpp"
#include "trie.hpp"
#include "xor_trie.hpp"
#include "z_function.hpp"
#include <bits/stdc++.h>
using namespace std;
using namespace cp;
int main() {
  mt19937 rng(35);
  for (int rep = 0; rep < 3000; ++rep) {
    int n = rng() % 24;
    string s;
    for (int i = 0; i < n; ++i)
      s += char('a' + rng() % 3);
    string rev(s.rbegin(), s.rend());
    SuffixArray a(s, true), b(rev, true);
    Manacher man(s);
    Eertree<> e(s);
    DynamicHash d(s);
    RollingHash h(s);
    auto z = z_function(s);
    samlib::suffix_automaton<> sam;
    auto prefix_ids = sam.insert(s);
    samlib::substring_order distinct(sam), weighted(sam, prefix_ids);
    vector<string> sorted;
    for (int i = 0; i < n; ++i)
      for (int j = i; j < n; ++j)
        sorted.push_back(s.substr(i, j - i + 1));
    sort(sorted.begin(), sorted.end());
    for (int i = 0; i < (int)sorted.size(); ++i)
      assert(weighted.kth(i + 1) == sorted[i]);
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    for (int i = 0; i < (int)sorted.size(); ++i)
      assert(distinct.kth(i + 1) == sorted[i]);
    assert(distinct.kth(sorted.size() + 1).empty());
    set<string> sub, pals;
    vector<int> dp(n + 1, n);
    dp[0] = 0;
    vector<array<int, 3>> rr;
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
      if (i)
        assert(s.substr(a.sa[i - 1]) < s.substr(a.sa[i]));
      for (int j = i; j <= n; ++j) {
        int k = 0;
        while (j + k < n && s[i + k] == s[j + k])
          ++k;
        assert(a.lcp(i, j) == k && h.lcp(i, h, j) == k);
        if (i == 0 && j < n)
          assert(z[j] == k);
        if (i != j)
          sum += k;
        bool pal = s.substr(i, j - i) == rev.substr(n - j, j - i);
        assert(pal == man.is_pal(i, j) && pal == d.is_pal(i, j));
        if (i == j)
          continue;
        sub.insert(s.substr(i, j - i));
        if (pal) {
          pals.insert(s.substr(i, j - i));
          dp[j] = min(dp[j], dp[i] + 1);
        }
        for (int p = 1; 2 * p <= j - i; ++p)
          if (s.substr(i, j - i - p) == s.substr(i + p, j - i - p)) {
            if ((i == 0 || s[i - 1] != s[i + p - 1]) &&
                (j == n || s[j] != s[j - p]))
              rr.push_back({i, j, p});
            break;
          }
      }
    }
    assert(rr == runs(s, a, b));
    assert(sum == lcp_sum(a.height));
    assert(a.distinct() == (long long)sub.size());
    assert(pals.size() + 2 == e.t.size() && dp[n] == e.min_parts(s));
    string best = s;
    for (int i = 0; i < n; ++i)
      best = min(best, (s + s).substr(i, n));
    assert((s + s).substr(min_rotation(s), n) == best);
    string prev;
    int pos = 0;
    for (auto [l, r] : lyndon(s)) {
      string w = s.substr(l, r - l);
      assert(l == pos && (prev.empty() || prev >= w));
      pos = r;
      prev = w;
      for (int j = 1; j < r - l; ++j)
        assert(w < w.substr(j));
    }
    assert(pos == n);
    AhoCorasick<> ac;
    Trie<> tr;
    BitsetMatch<32> bm(s);
    vector<int> ids;
    vector<string> pats;
    for (int i = 0; i < 8; ++i) {
      string p = s.substr(rng() % (n + 1), rng() % 6);
      pats.push_back(p);
      ids.push_back(ac.insert(p));
      tr.insert(p);
    }
    ac.build();
    auto f = ac.counts(s);
    for (int i = 0; i < 8; ++i) {
      auto p = pats[i];
      vector<int> expected;
      for (int j = 0; j + (int)p.size() <= n; ++j)
        if (s.substr(j, p.size()) == p)
          expected.push_back(j);
      KMP kmp(p);
      KmpDfa<> dfa(p);
      assert(kmp.find_all(s) == expected && f[ids[i]] == (int)expected.size());
      int v = 0;
      for (char c : s) {
        assert(kmp.step(v, c) == dfa.step(v, c));
        v = dfa.step(v, c);
      }
      assert(tr.count(p) == count(pats.begin(), pats.end(), p));
      if (p.size())
        assert(bm.match(p).count() == expected.size());
    }
    if (n) {
      s[0] = 'a';
      d.set(0, 'a');
      bm.set(0, 'a');
      assert(d.is_pal(0, n) == (s == string(s.rbegin(), s.rend())));
      assert(bm.match("?").count() == s.size());
    }
    XorTrie xt;
    vector<unsigned> values;
    for (int i = 0; i < 10; ++i) {
      unsigned x = rng();
      xt.push(x);
      values.push_back(x);
    }
    unsigned mask = rng();
    for (auto &x : values)
      x ^= mask;
    sort(values.begin() + 1, values.end());
    for (int i = 1; i < 10; ++i)
      assert(xt.kth(1, 10, mask, i - 1) == values[i]);
  }
  for (int k = 2; k <= 4; ++k)
    for (int n = 1; n <= 6; ++n) {
      auto v = de_bruijn(k, n);
      int m = v.size();
      assert(m == pow(k, n));
      set<vector<int>> words;
      for (int i = 0; i < n; ++i)
        v.push_back(v[i]);
      for (int i = 0; i < m; ++i)
        words.emplace(v.begin() + i, v.begin() + i + n);
      assert((int)words.size() == m);
    }
  assert(Brackets::scan("()()").valid() && rle("aaabb").size() == 2);
  assert(edit_distance("kitten", "sitting") == 3 &&
         lcs_length("ab", "ba") == 1);
  assert(subsequence_automaton<>("abc").is_subsequence(string("ac")));
  cout << "String checks OK\n";
}
