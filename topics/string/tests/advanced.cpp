#include "aho_corasick.hpp"
#include "fail_index.hpp"
#include "sparse_ac.hpp"
#include "eertree.hpp"
#include "paired_palindrome.hpp"
#include <random>
using namespace std;
using Solver = cp::PairedPalindrome<cp::Eertree<2>>;

string binary(int n, int mask) {
  string s(n, 'a');
  for (int i = 0; i < n; ++i) s[i] += mask >> i & 1;
  return s;
}

// 直接枚举原串两端的等长块，不使用交错串。
int partitions(const string &s, int l, int r) {
  if (l == r) return 1;
  int ans = 0;
  for (int d = 1; 2 * d <= r - l; ++d) if (!s.compare(l, d, s, r - d, d))
    ans += partitions(s, l + d, r - d);
  return ans;
}
void check_reverse(const string &a, string b) {
  int n = a.size();
  vector<int> f(n + 1, n + 1); f[0] = 0;
  for (int l = 0; l < n; ++l) {
    if (a[l] == b[l]) f[l + 1] = min(f[l + 1], f[l]);
    for (int r = l + 2; r <= n; ++r) {
      auto x = b.substr(l, r - l);
      reverse(x.begin(), x.end());
      if (!a.compare(l, r - l, x)) f[r] = min(f[r], f[l] + 1);
    }
  }
  auto plan = Solver::reversals(a, b);
  assert(bool(plan) == (f[n] <= n));
  if (!plan) return;
  assert((int)plan->size() == f[n]);
  int last = 0;
  for (auto [l, r] : *plan) {
    assert(last <= l && l < r && r <= n);
    reverse(b.begin() + l, b.begin() + r);
    last = r;
  }
  assert(a == b);
}

template <class AC> void check_ac(mt19937 &rng) {
  for (int it = 0; it < 200; ++it) {
    AC ac;
    vector<int> end;
    vector<string> words;
    for (int j = 0; j < 12; ++j) {
      words.push_back(binary(rng() % 6, rng()));
      end.push_back(ac.insert(words.back()));
    }
    ac.build();
    cp::ActivePatterns live(ac);
    vector<int> weights(12);
    for (int i = 0; i < 50; ++i) {
      int j = rng() % 12, d = int(rng() % 7) - 3;
      weights[j] += d; live.add(end[j], d);
      string text = binary(rng() % 15, rng());
      int v = 0;
      for (int k = 0; k <= (int)text.size(); ++k) {
        if (k) v = ac.step(v, text[k - 1]);
        int ans = 0;
        for (int w = 0; w < 12; ++w) {
          int m = words[w].size();
          if (m <= k && !text.compare(k - m, m, words[w])) ans += weights[w];
        }
        assert(live.query(v) == ans);
      }
    }
    vector<int> parent(51);
    string label = " " + binary(25, rng()) + binary(25, rng());
    vector<string> s(51);
    for (int i = 1; i <= 50; ++i) {
      parent[i] = rng() % i;
      s[i] = s[parent[i]] + label[i];
    }
    vector<pair<int, int>> queries;
    vector<int> answers;
    for (int i = 0; i < 100; ++i) {
      int v = rng() % 51, j = rng() % 12, cnt = 0;
      queries.emplace_back(v, end[j]);
      for (int l = 0; l + words[j].size() <= s[v].size(); ++l)
        cnt += !s[v].compare(l, words[j].size(), words[j]);
      answers.push_back(cnt);
    }
    assert(cp::version_counts(ac, parent, label, queries) == answers);
  }
}

int main() {
  assert(!Solver::reversals("a", ""));
  for (int n = 0; n <= 12; ++n)
    for (int i = 0; i < (1 << n); ++i) {
      string a = binary(n, i);
      int expected = partitions(a, 0, n);
      for (int mod : {1, 6, 1000000007}) assert(Solver::count_mirrored(a, mod) == expected % mod);
      if (n <= 7) for (int j = 0; j < (1 << n); ++j) check_reverse(a, binary(n, j));
    }
  mt19937 rng(923);
  check_ac<cp::AhoCorasick<2>>(rng);
  check_ac<cp::SparseAC<char>>(rng);
}
