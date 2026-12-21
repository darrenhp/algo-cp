#include "suffix_array.hpp"
#include "wavelet_matrix.hpp"
#include "bidirectional_lce.hpp"
#include "rollback_kmp.hpp"
#include "bitset_lcs.hpp"
#include <random>
#include <string>
#include <climits>
using namespace std;

int main() {
  mt19937 rng(13);
  for (int n : {0,1,2,3,4,10,31,32,63,64,65,127,128,129,256,513})
    for (int sigma : {1,2,6,256}) {
      string s(n, 0);
      vector<int> v(n);
      for (int i = 0; i < n; ++i) s[i] = rng() % sigma, v[i] = int(rng() % sigma) - 8;
      if (n && sigma == 256) v[0] = INT_MIN, v.back() = INT_MAX;
      cp::StringWaveletMatrix w(v);
      cp::BidirectionalLCE<cp::SA> d(s);
      cp::StringWaveletMatrix index(d.fwd.sa);
      cp::SA ref(s, true);
      for (int i = 0; i <= n; ++i)
        for (int j = i; j <= n; ++j) {
          assert(d.lcp(i,j) == ref.lcp(i,j));
          int k = 0;
          while (k < i && s[i-k-1] == s[j-k-1]) ++k;
          assert(d.lcs(i,j) == k);
          if (i < j) {
            auto [a,b] = d.extend(i,j);
            assert(a == i-k && b == j+ref.lcp(i,j) && d.period(a,b,j-i));
          }
        }
      ref.build_linear_rmq();
      ref.build_rmq();
      for (int q = 0; q < 200; ++q) {
        int L = rng() % (n+1), R = rng() % (n+1);
        if (L > R) swap(L,R);
        vector<int> z(v.begin()+L, v.begin()+R);
        sort(z.begin(),z.end());
        assert(w.range_freq(L,R,INT_MIN,INT_MAX+1LL) == R-L);
        for (int k = 0; k < R-L; ++k) {
          assert(w.kth(L,R,k) == z[k]);
          assert(w.count_less(L,R,z[k]) == lower_bound(z.begin(),z.end(),z[k])-z.begin());
        }
        if (!n) continue;
        int l = rng()%n, r = l+1+rng()%(n-l), k = 0;
        assert(d.fwd.interval(l,r) == ref.interval(l,r));
        for (int i = L; i+r-l <= R; ++i) if (!s.compare(i,r-l,s,l,r-l))
          assert(index.kth_occurrence(d.fwd,l,r,L,R,k++) == i);
        assert(index.count(d.fwd,l,r,L,R) == k);
        assert(index.kth_occurrence(d.fwd,l,r,L,R,k) == -1);
      }
      cp::BitsetLCS dp(s);
      vector<int> f(n+1);
      for (int j = 0; j < 200; ++j) {
        unsigned char c = rng()%sigma;
        dp.push(c);
        for (int i = 0, last = 0; i < n; ++i) {
          int old = f[i+1];
          f[i+1] = max({f[i],old,last+(c == (unsigned char)s[i])});
          last = old;
        }
        assert(dp.prefix_lengths() == f && dp.length() == f[n]);
      }
      assert(dp.solve(s) == n && !dp.solve(""));
    }
  cp::RollbackKMP<3> kmp;
  string s;
  for (int q = 0; q < 20000; ++q) {
    if (!s.empty() && rng()%5 == 0) {
      s.resize(rng()%s.size());
      kmp.rollback(s.size());
    } else if (!s.empty() && rng()%4 == 0) s.pop_back(), kmp.pop();
    else s += char('a'+rng()%3), kmp.push(s.back());
    int n = s.size(), p = 1;
    while (p < n && s.substr(p) != s.substr(0,n-p)) ++p;
    assert(kmp.period() == min(n,p) && kmp.checkpoint() == n);
    for (int i = 0; i <= n; ++i)
      for (char c : {'a','b','c'}) {
        auto t = s.substr(0,i)+c;
        int j = min(i+1,n);
        while (s.substr(0,j) != t.substr(i+1-j)) --j;
        assert(kmp.step(i,c) == j);
      }
  }
}
