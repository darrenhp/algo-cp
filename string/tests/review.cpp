#include <climits>
#include "subsequence_automaton.hpp"
#include "kmp.hpp"
#include "kmp_dfa.hpp"
#include "bitset_match.hpp"
#include "lyndon.hpp"
#include "lz_parse.hpp"
#include "substring_index.hpp"
#include "suffix_array.hpp"
#include "suffix_tree.hpp"
#include "manacher.hpp"
#include "xor_trie.hpp"
#include "rolling_hash.hpp"
#include "dynamic_hash.hpp"
#include "counting_dp.hpp"
#include <random>
using namespace std;
int main() {
  cp::subsequence_automaton<> sub("abc");
  assert(sub.is_subsequence("ac"));
  string b{char(255), 0, char(128)};
  assert(cp::min_rotation(b) == 1);
  assert(cp::lyndon(b).size() == 2);
  cp::subsequence_automaton<256, 0> raw(b);
  assert(raw.is_subsequence(b) && raw.next(0, b[0]) == 1);
  cp::KmpDfa<256, 0> dfa(b);
  assert(dfa.step(0, b[0]) == 1 && dfa.max_matches(b) == 1);
  cp::BitsetMatch<8, 256, 0> bits(b);
  assert(bits.match(b)[0]);
  cp::subsequence_automaton<256, 0> zeros("a\0b");
  assert(zeros.size() == 3 && zeros.is_subsequence("\0b"));
  sub.build("ab");
  assert(sub.size() == 2 && sub.is_subsequence("") && !sub.is_subsequence("ac"));
  assert(cp::distinct_subsequences("aba") == 6);
  assert(!cp::bounded_words({1, 2}, 100000000));
  cp::LZParse extreme(2, [](int i, auto emit) { emit(0, 1, i ? 0 : LLONG_MAX); });
  assert(extreme.reachable() && extreme.tokens().size() == 2 && extreme.dp.back() == LLONG_MAX);
  assert(!cp::LZParse(1, [](int, auto) {}).reachable());
  assert(cp::LZParse(0, [](int, auto) {}).reachable());
  cp::BitsetMatch<8, 256, 0> literal("ab?");
  assert(literal.match("?", -1).count() == 1 && literal.match("?").count() == 3);
  mt19937 rng(8848);
  cp::XorTrie xt; xt.reserve(24);
  for (int it = 0; it < 500; ++it) {
    int n = rng() % 21, m = rng() % 8;
    string s(n, 'a'), p(m, 'a');
    for (auto &c : s) c += rng() % 3;
    for (auto &c : p) c += rng() % 3;
    cp::KMP kmp(p);
    auto cnt = kmp.counts(s);
    for (int i = 0; i <= m; ++i) {
      int expected = 0;
      for (int j = 0; j + i <= n; ++j) expected += s.compare(j, i, p, 0, i) == 0;
      assert(cnt[i] == expected);
    }
    int cut = rng() % (n + 1), hits = p.empty();
    auto add = [&](int j) { hits += j == m; };
    kmp.scan(s.substr(cut), add, kmp.scan(s.substr(0, cut), add));
    assert(hits == cnt.back());
    cp::KmpDfa<3> d(p);
    assert(d.max_matches(s) == hits);
    string wild(m, '?');
    vector<int> f(d.size()); f[0] = 1;
    f = d.layers(wild, f, 0, [](int, int, int, int, int x, int &y) { y += x; });
    assert(f[m] == 1);
    cp::subsequence_automaton<3> a(s);
    assert(a.distinct_count(97) == cp::distinct_subsequences(s, 97));
    cp::SuffixArray sa(s, true);
    cp::SubstringIndex idx(sa.sa);
    cp::SuffixTree tree(sa.sa, sa.height);
    vector<int> depth(tree.size());
    tree.fold_down(depth, [&](int u, int v, int x, int &y) { y = x + tree.depth[v] - tree.depth[u]; });
    assert(depth == tree.depth);
    cp::DynamicHash dyn(s);
    cp::RollingHash hash(s);
    for (int i = n; i; --i) hash.pop();
    for (char c : s) hash.push(c);
    xt.clear();
    vector<uint32_t> nums(n);
    for (auto &x : nums) xt.push(x = rng());
    string edited = s;
    for (int q = 0; q < 35; ++q) {
      int l = rng() % (n + 1), r = rng() % (n + 1);
      if (l > r) swap(l, r);
      uint32_t mask = rng();
      uint64_t limit = q == 0 ? 1ULL << 32 : rng();
      vector<uint32_t> vals;
      for (int j = l; j < r; ++j) vals.push_back(nums[j] ^ mask);
      sort(vals.begin(), vals.end());
      assert(xt.count_less(l, r, mask, limit) == lower_bound(vals.begin(), vals.end(), limit) - vals.begin());
      if (l != r) {
        assert(xt.min_xor(l, r, mask) == vals.front());
        int L = rng() % (n + 1), R = rng() % (n + 1);
        if (L > R) swap(L, R);
        vector<int> match;
        for (int j = L; j + r - l <= R; ++j) if (s.compare(j, r - l, s, l, r - l) == 0) match.push_back(j);
        assert(idx.count(sa, l, r, L, R) == (int)match.size());
        assert(idx.first(sa, l, r, L, R) == (match.empty() ? -1 : match[0]));
        assert(idx.occurrences(sa, l, r, L, R) == match);
      }
      assert(hash.lcp(l, hash, r) == sa.lcp(l, r));
      if (n) {
        int j = rng() % n;
        dyn.set(j, edited[j] = 'a' + rng() % 3);
      }
      int len = 0;
      while (r + len < n && edited[l + len] == edited[r + len]) ++len;
      assert(dyn.lcp(l, r) == len && dyn.lcp(l, r, m) == min(len, m));
    }
  }
}
