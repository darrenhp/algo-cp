#include "sam.hpp"
#include "wavelet_matrix.hpp"
#include "border_tree.hpp"
#include "suffix_array.hpp"
#include "rollback_sam.hpp"
#include "aho_corasick.hpp"
#include "sparse_ac.hpp"
#include "eertree.hpp"
#include "fail_index.hpp"
#include <iostream>
#include <set>
using namespace std;
#define CHECK(x) do { if (!(x)) { cerr << "failure at " << __LINE__ << endl; abort(); } } while (0)

template <class AC> void check_ac() {
  AC a;
  int x = a.insert("a"), y = a.insert("ba");
  CHECK(!a.built());
  auto f = a.counts("baa");
  CHECK(a.built() && f[x] == 2 && f[y] == 1);
  bool caught = false;
  try { a.insert("a"); } catch (const logic_error &) { caught = true; }
  CHECK(caught);
  a.clear();
  a.insert("bbb");
  cp::LinkTree t = cp::LinkTree::from_ac(a);
  CHECK(a.built() && t.par[3] == 2);
  a.clear();
  a.insert("a");
  cp::FailIndex<true> ix(a);
  CHECK(a.built());
}

int main() {
  check_ac<cp::AC<>>();
  check_ac<cp::SparseAC<char>>();
  const cp::SAMIndex<> sample("abb");
  CHECK(sample.longest_common_substring("ab#bb") == 2);
  CHECK(sample.first_pos("b") == 1 && sample.last_pos("b") == 2);
  auto copy = sample;
  CHECK(copy.kth_substring(1) == "a");
  cp::SAM<> core("abb");
  auto initial = core.order();
  core.build("baa");
  CHECK(core.order() == cp::SAM<>("baa").order());
  CHECK(initial == cp::SAM<>("abb").order());
  const cp::SA sa0("banana");
  CHECK(!sa0.has_rmq() && sa0.compare(1, 4, 3, 6) == 0 && sa0.has_rmq());
  sa0.build_rmq();
  CHECK(sa0.lcp(1, 3) == 3);
  sa0.build_linear_rmq();
  CHECK(sa0.lcp(1, 3) == 3);
  cp::RollbackSAM<cp::SAM<>> r;
  for (char c : string("abbaba")) r.push(c);
  auto old = r.index().order();
  r.rollback(2);
  CHECK(r.index().order_view().size() == 3);
  for (char c : string("aaab")) r.push(c);
  CHECK(r.index().order() == cp::SAM<>("abaaab").order());
  cp::Eertree<> pam;
  for (char c : string("abcabcabaa")) {
    pam.push(c);
    CHECK(pam.counts_view() == cp::Eertree<>(pam.s).counts());
    CHECK(pam.count(pam.last) > 0);
  }
  pam.clear();
  CHECK(pam.counts_view().size() == 2);
  for (int mask = 1; mask < 256; ++mask) {
    string s;
    for (int k = mask; k > 1; k /= 2) s += char('a' + k % 2);
    int n = s.size();
    const cp::BorderTree b(s);
    CHECK(!b.has_lifting());
    for (int i = 0; i <= n; ++i) {
      auto borders = b.borders(i);
      CHECK(b.border_count(i) == (int)borders.size());
      for (int j = 0; j <= n; ++j) {
        int ans = 0, limit = 0;
        for (int v : b.borders(i, true)) {
          if (v <= j) limit = max(limit, v);
          if (s.substr(0,j).ends_with(s.substr(0,v))) ans = max(ans, v);
        }
        CHECK(b.lca(i,j) == ans && b.longest_at_most(i,j) == limit);
        CHECK(b.is_border(j,i) == (j && j < i && ans == j));
        CHECK(b.kth_border(i,j+1) == (j < (int)borders.size() ? borders[j] : 0));
      }
      int k = 0;
      for (int d = 1; d <= i; ++d) if (i % d == 0) {
        string t;
        for (int j = 0; j < i; j += d) t += s.substr(0,d);
        if (t == s.substr(0,i)) k = max(k, i/d);
      }
      CHECK(b.exponent(i) == k);
    }
    const auto sa = cp::SA::sais(s);
    CHECK(!sa.has_rmq());
    cp::SAMIndex<> a(s);
    cp::SAMRange<cp::StringWaveletMatrix> range(a);
    set<string> subs;
    CHECK(a.count("") == n+1 && a.last_pos("") == n && a.locate(n,n) == 0);
    CHECK(!a.contains("z") && !a.count("z") && a.first_pos("z") == -1);
    CHECK(a.longest_common_substring("z"+s) == n);
    for (int l = 0; l < n; ++l) {
      for (int h = l+1; h <= n; ++h) {
        string t = s.substr(l,h-l);
        subs.insert(t);
        CHECK(a.locate(l,h) == a.core().find(t));
        CHECK(a.first_pos(t) == (int)s.find(t) && a.last_pos(t) == (int)s.rfind(t));
        auto [lo,hi] = sa.interval(l,h);
        CHECK(hi-lo == a.count(t));
        for (int L = 0; L <= n; ++L) {
          for (int R = L; R <= n; ++R) {
            int k = 0;
            for (int j = L; j+h-l <= R; ++j) if (s.substr(j,h-l) == t)
              CHECK(range.kth_occurrence(l,h,L,R,k++) == j);
            CHECK(range.count(l,h,L,R) == k);
            CHECK(range.kth_occurrence(l,h,L,R,k) == -1);
          }
        }
      }
    }
    int rank = 0;
    for (auto &t : subs) CHECK(a.kth_substring(++rank) == t);
    CHECK(a.distinct_substrings() == rank && a.kth_substring(rank+1).empty());
    for (int k = 1; k <= n+1; ++k) {
      int want = 0;
      for (int x : b.borders(n)) if (a.count(s.substr(0,x)) >= k) want = max(want,x);
      CHECK(b.frequent_border(k) == want);
    }
  }
  const int n = 200000;
  const cp::BorderTree bo(string(n,'a'));
  long long sum = 0;
  for (int i = 1; i <= n; ++i) sum += bo.lca(bo.parent[n], bo.parent[i]);
  CHECK(bo.has_lifting() && sum == 1LL*n*(n-1)/2);
}
