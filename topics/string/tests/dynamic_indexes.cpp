#include "aho_corasick.hpp"
#include "deque_eertree.hpp"
#include "sam.hpp"
#include "rollback_sam.hpp"
#include "wavelet_matrix.hpp"
#include "suffix_array.hpp"
#include "persistent_string.hpp"
#include "kmp_dfa.hpp"
#include <set>
#include <random>
using namespace std;

void check(const cp::DequeEertree<3> &d, const string &s) {
  int n = s.size(), cnt = 0, pre = 0, suf = 0, a = 0, b = 0;
  set<string> seen;
  for (int i = 0; i < n; ++i)
    for (int j = i+1; j <= n; ++j) {
      if (!equal(s.begin()+i, s.begin()+j, s.rbegin()+n-j)) continue;
      ++cnt;
      seen.insert(s.substr(i,j-i));
      if (!i) ++a, pre = j;
      if (j == n) ++b, suf = max(suf,j-i);
    }
  assert(d.size() == n && d.distinct() == (int)seen.size() && d.occurrences() == cnt);
  assert(d.longest_prefix() == pre && d.longest_suffix() == suf);
  assert(d.prefix_count() == a && d.suffix_count() == b);
}

template <class Core> void check_sam(mt19937 &rng) {
  cp::RollbackSAM<Core> d;
  string s;
  for (int q = 0; q < 5000; ++q) {
    if (s.size() > 64 || rng()%9 == 0) {
      s.resize(rng()%(s.size()+1));
      d.rollback(s.size());
    } else if (!s.empty() && rng()%4 == 0) d.pop(), s.pop_back();
    else s += char('a'+rng()%3), d.push(s.back());
    Core ref(s);
    auto &a = d.index();
    assert(a.links() == ref.links() && a.lens() == ref.lens() && d.distinct() == ref.distinct());
    assert(a.len(d.last()) == (int)s.size());
    for (int i = 0; i < a.size(); ++i)
      for (char c : {'a','b','c'})
        assert(a.go(i,c) == ref.go(i,c));
  }
}

void check_periods(const string &s) {
  int n = s.size();
  auto a = cp::SA::sais(s);
  a.build_linear_rmq();
  cp::StringWaveletMatrix w(a.sa);
  for (int l = 0; l <= n; ++l)
    for (int r = l; r <= n; ++r) {
      int p = l == r ? 0 : 1;
      while (p < r-l && s.compare(l,r-l-p,s,l+p,r-l-p)) ++p;
      assert(w.min_period(a,l,r) == p);
      for (int m = (r-l)/2+1; m <= r-l; ++m) {
        int i = (l+r)%(n-m+1), count = 0;
        auto g = w.ipm(a,i,i+m,l,r);
        for (int j = l; j+m <= r; ++j) if (!s.compare(i,m,s,j,m)) {
          assert(j == g.first + count*g.step);
          ++count;
        }
        assert(count == g.count);
      }
    }
}

int main() {
  mt19937 rng(740);
  cp::AhoCorasick<2> ac;
  int x = ac.insert("a"), y = ac.insert("aba");
  ac.build();
  vector<int> score(ac.states());
  score[x] = 1;
  score[y] = 2;
  ac.fold_down(score, plus<int>());
  auto multi = cp::indexed_string(ac, [score](int, char, int u) { return score[u]; });
  int a = multi.build("ababa"), b = multi.reverse(a,0,2);
  assert(multi.prod(a,0,5)[0].second == 7 && multi.prod(b,0,5)[0].second == 5);
  for (int i = 0; i <= 5; ++i) {
    auto [u, sum] = multi.prod(a,0,i)[0];
    assert(sum + multi.prod(a,i,5)[u].second == 7);
  }
  for (int sigma : {1,2,3}) {
    cp::DequeEertree<3> d;
    string s;
    for (int q = 0; q < 15000; ++q) {
      char c = 'a'+rng()%sigma;
      if (s.empty() || (s.size() < 24 && rng()%2)) {
        if (rng()%2) s += c, d.push_back(c);
        else s = c+s, d.push_front(c);
      } else if (rng()%2) s.pop_back(), d.pop_back();
      else s.erase(0,1), d.pop_front();
      check(d,s);
    }
  }
  check_sam<cp::SAM<3>>(rng);
  check_sam<cp::SparseSuffixAutomaton>(rng);
  for (int mask = 1; mask < 4096; ++mask) {
    string s;
    for (int x = mask; x > 1; x >>= 1) s += char('a'+x%2);
    check_periods(s);
  }
  check_periods(string(64,'a'));
  check_periods("abcabcabcabcabcdabcabcabcabcabcabcabc");
  auto t = cp::indexed_string(cp::KmpDfa<3>("aba"), [](int, char, int u) { return u == 3; });
  vector<pair<int,string>> hist{{0,""}};
  for (int q = 0; q < 4000; ++q) {
    auto [v,s] = hist[rng()%hist.size()];
    int l = rng()%(s.size()+1), r = rng()%(s.size()+1);
    if (l > r) swap(l,r);
    auto f = t.prod(v,l,r);
    int cnt = 0;
    for (int i = l; i+3 <= r; ++i) cnt += !s.compare(i,3,"aba");
    assert(f[0].second == cnt);
    if (rng()%2) v = t.reverse(v,l,r), reverse(s.begin()+l,s.begin()+r);
    else {
      string x = rng()%3 ? "ababa" : "";
      v = t.replace(v,l,r,x);
      s.replace(l,r-l,x);
    }
    hist.emplace_back(v,s);
  }
}
