#include "aho_corasick.hpp"
#include "bitset_match.hpp"
#include "counting_dp.hpp"
#include "hamming_ntt.hpp"
#include "lz_parse.hpp"
#include "online_ac.hpp"
#include "palindrome_dp.hpp"
#include "sequence_dp.hpp"
#include "substring_index.hpp"
#include "suffix_array.hpp"
#include "suffix_tree.hpp"
#include "xor_trie.hpp"
#include "z_function.hpp"
#include <bits/stdc++.h>

using namespace std;
using namespace cp;

int main() {
  mt19937 rng(82371);
  auto word = [&](int k) {
    string s;
    while (k--)
      s += char('a' + rng() % 3);
    return s;
  };
  assert(bounded_words({2, 1}, 2) == 3);
  assert(bounded_words({1, 1, 1}, 2, 4) == 2);
  assert(bounded_words({}, 0, 1) == 0);
  for (int rep = 0; rep < 1200; ++rep) {
    string s = word(rng() % 11), p = word(rng() % 9);
    int n = s.size(), m = p.size();
    auto l = lcs(s, p);
    assert(int(l.size()) == lcs_length(s, p));
    for (auto &str : {s, p}) {
      int i = 0;
      for (char c : str)
        if (i < (int)l.size() && l[i] == c)
          ++i;
      assert(i == (int)l.size());
    }
    int d = edit_distance(s, p);
    for (int k = 0; k <= 10; ++k)
      assert(bounded_edit_distance(s, p, k) == min(d, k + 1));
    auto [need, pal] = complete_palindrome(s);
    assert(need == n - lcs_length(s, string(s.rbegin(), s.rend())));
    assert(pal == string(pal.rbegin(), pal.rend()) &&
           (int)pal.size() == n + need);
    int j = 0;
    for (char c : pal)
      if (j < n && c == s[j])
        ++j;
    assert(j == n);
    SuffixArray sa(s, true);
    SuffixTree tree(sa.sa, sa.height);
    SubstringIndex idx(sa.sa);
    PalindromeCounts pc(s);
    vector<int> longest(n + 2);
    int pairs = 0;
    for (int a = 0; a <= n; ++a)
      for (int b = a; b <= n; ++b) {
        int cnt = 0;
        for (int i = a; i < b; ++i)
          for (int r = i + 1; r <= b; ++r) {
            string x = s.substr(i, r - i);
            cnt += x == string(x.rbegin(), x.rend());
          }
        assert(cnt == pc.count(a, b));
        if (a == b)
          continue;
        int odd = 0;
        for (int i = a; i < b; ++i)
          odd ^= 1 << (s[i] - 'a');
        pairs += __builtin_popcount(odd) <= 1;
        int L = rng() % (n + 1), R = L + rng() % (n + 1 - L);
        vector<int> exp;
        int occ = 0;
        for (int i = 0; i + b - a <= n; ++i)
          if (s.compare(i, b - a, s, a, b - a) == 0) {
            ++occ;
            if (i >= L && i + b - a <= R)
              exp.push_back(i);
          }
        assert(idx.occurrences(sa, a, b, L, R) == exp);
        for (int k = 1; k <= occ; ++k)
          longest[k] = max(longest[k], b - a);
      }
    for (int k = 1; k <= n + 1; ++k)
      assert(tree.longest_repeated(k) == longest[k]);
    assert(pairs == palindrome_permutations<3>(s));
    set<string> seq;
    int ways = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      string x;
      for (int i = 0; i < n; ++i)
        if (mask >> i & 1)
          x += s[i];
      seq.insert(x);
      ways += x == p;
    }
    assert(subsequence_count(s, p) == ways);
    assert(distinct_subsequences(s) == int(seq.size()) - 1);
    vector<int> f(n + 1), g(n + 1);
    f[0] = g[0] = 1;
    int k = rng() % 4;
    for (int r = 1; r <= n; ++r)
      for (int i = 0; i < r; ++i) {
        if (s.substr(i, r - i) == p.substr(0, r - i))
          f[r] += f[i];
        if (count(s.begin() + i, s.begin() + r, 'b') <= k)
          g[r] += g[i];
      }
    assert(prefix_splits(s, p, 11) == f[n] % 11);
    assert(count_splits(s, k, [](char c) { return c == 'b'; }, 7) == g[n] % 7);
    vector<int> dist, ends, wild;
    for (int i = 0; i + m <= n; ++i) {
      int e = 0, h = 0;
      for (int r = 0; r < m; ++r)
        if (s[i + r] != p[r]) {
          ++e;
          h += p[r] != 'b';
        }
      dist.push_back(e);
      wild.push_back(h);
      if (e <= k)
        ends.push_back(i + m - 1);
    }
    assert(dist == hamming_distances(s, p));
    assert(wild == hamming_distances(s, p, 'b'));
    if (m)
      assert(ends == hamming_ends<16>(s, p, k));
    XorTrie xt;
    vector<unsigned> nums;
    for (int i = 0; i < 10; ++i) {
      nums.push_back(rng() % 64);
      xt.push(nums.back());
    }
    int a = rng() % 10, b = a + 1 + rng() % (10 - a);
    auto [res, x] = xt.minimax(a, b);
    auto score = [&](unsigned v) {
      unsigned y = 0;
      for (int i = a; i < b; ++i)
        y = max(y, nums[i] ^ v);
      return y;
    };
    assert(res == score(x));
    for (unsigned z = 0; z < 64; ++z)
      assert(res <= score(z));
    auto parse = LZParse::window(s, 5, 2, 8, [](int, int) { return 11; });
    string ans;
    int total = 0;
    for (auto [offset, len, price] : parse.tokens()) {
      total += price;
      while (len--)
        ans += offset ? ans[ans.size() - offset] : s[ans.size()];
    }
    assert(ans == s && total == parse.dp.back());
  }
  OnlineAC<AhoCorasick<3>> ac;
  map<string, int> freq;
  for (int rep = 0; rep < 500; ++rep) {
    string p = word(1 + rng() % 4), s = word(15);
    int del = freq[p] && rng() % 2 ? -1 : 1;
    freq[p] += del;
    ac.add(p, del);
    long long ans = 0;
    for (auto &[q, v] : freq)
      for (int i = 0; i < (int)s.size(); ++i)
        if (!s.compare(i, q.size(), q))
          ans += v;
    assert(ac.query(s) == ans);
  }
  cout << "Extended DP checks OK\n";
}
