#include "sam.hpp"
#include "document_index.hpp"
#include "range_successor.hpp"
#include <random>
using namespace std;

int occurrences(const string &s, const string &x) {
  int ans = 0;
  for (int i = 0; i + x.size() <= s.size(); ++i) ans += !s.compare(i, x.size(), x);
  return ans;
}

// 直接按子串长度做 DAG 最长路，不限制前一项必须是后缀。
void check_chain(const string &s) {
  cp::suffix_automaton<3> sam;
  auto ids = sam.insert(s);
  cp::EndposIndex index(sam, ids, cp::endpos_tree(s.size()));
  auto path = index.repetition_chain();
  string last;
  for (auto [l, r] : path) {
    assert(0 <= l && l < r && r <= (int)s.size());
    auto x = s.substr(l, r - l);
    assert(last.empty() || occurrences(x, last) >= 2);
    last = x;
  }
  int best = 0;
  vector<pair<string, int>> dp;
  for (int d = 1; d <= (int)s.size(); ++d)
    for (int j = 0; j + d <= (int)s.size(); ++j) {
      string x = s.substr(j, d);
      int f = 1;
      for (auto &[y, cost] : dp) if (cost >= f && occurrences(x, y) >= 2) f = cost + 1;
      dp.emplace_back(x, f);
      best = max(best, f);
    }
  assert((int)path.size() == best);
}

int maximum(int a, int b) { return max(a, b); }

int main() {
  cp::merge_segtree<int, maximum, cp::count_zero, cp::count_sum> seg(4);
  int x = 0, y = 0;
  seg.add(x, 1, 1); seg.add(x, 1, 2); seg.add(x, 2, 4);
  seg.add(y, 1, 2);
  assert(seg.all_prod(x) == 4 && seg.get(x, 1) == 3);
  int z = seg.merge_destructive(x, y);
  assert(seg.all_prod(z) == 5 && seg.get(z, 2) == 4);
  for (int n = 0; n <= 11; ++n)
    for (int mask = 0; mask < (1 << n); ++mask) {
      string s(n, 'a');
      for (int i = 0; i < n; ++i) s[i] += (mask >> i) & 1;
      check_chain(s);
    }
  mt19937 rng(666700);
  auto word = [&](int n) {
    string s(n, 'a');
    for (char &c : s) c += rng() % 3;
    return s;
  };
  for (int it = 0; it < 1000; ++it) {
    check_chain(word(rng() % 16));
    int m = 1 + rng() % 8;
    vector<string> docs(m);
    for (auto &s : docs) s = word(rng() % 11);
    if (it % 3 == 0) docs.back() = docs[0];
    cp::DocumentIndex<cp::suffix_automaton<3>> index(docs);
    for (int t = 0; t < 2; ++t) {
      string s = word(15);
      index.scan(s);
      for (int q = 0; q < 50; ++q) {
        int l = rng() % 15, r = l + 1 + rng() % (15 - l);
        int L = rng() % m, R = L + 1 + rng() % (m - L);
        int id = L, cnt = 0;
        for (int j = L; j < R; ++j) {
          int x = occurrences(docs[j], s.substr(l, r - l));
          if (x > cnt) { id = j; cnt = x; }
        }
        auto ans = index.query(l, r, L, R);
        assert(ans.id == id && ans.count == cnt);
      }
    }
  }
}
