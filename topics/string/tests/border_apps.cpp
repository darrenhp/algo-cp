#include "border_tree.hpp"
#include "kmp_dfa.hpp"
#include <random>
#include <string>
using namespace std;

int main() {
  for (int mask = 1; mask < (1<<15); ++mask) {
    string s;
    for (int x = mask; x > 1; x >>= 1) s += char('a'+x%2);
    auto cover = cp::BorderTree(s).shortest_covers();
    assert(!cover[0]);
    for (int n = 1; n <= (int)s.size(); ++n) {
      for (int k = 1; k <= n; ++k) {
        int end = 0;
        for (int i = 0; i <= end && i+k <= n; ++i)
          if (!s.compare(i,k,s,0,k)) end = i+k;
        if (end == n) {
          assert(cover[n] == k);
          break;
        }
      }
    }
  }
  mt19937 rng(18);
  auto word = [&](int m) {
    string s;
    for (int k = 1+rng()%m; k; --k) s += char('a'+rng()%2);
    return s;
  };
  for (int q = 0; q < 1200; ++q) {
    string p = word(6);
    int mod = 1+rng()%11;
    cp::KmpChoiceDP dp(cp::KmpDfa<2>(p),cp::BorderTree(p).depth,mod);
    vector<string> options{""};
    for (int i = 0; i < 6; ++i) {
      string a = word(4), b = word(4);
      dp.push({a,b});
      vector<string> next;
      for (auto &s : options) {
        next.push_back(s+a);
        next.push_back(s+b);
      }
      options.swap(next);
      long long best = -1;
      int ways = 0;
      for (auto &s : options) {
        long long value = 0;
        for (int j = 0; j < (int)s.size(); ++j)
          for (int k = 1; k <= (int)p.size(); ++k) value += !s.compare(j,k,p,0,k);
        if (value > best) {
          best = value;
          ways = 0;
        }
        if (value == best) ++ways;
      }
      assert(dp.best() == make_pair(best,ways%mod));
    }
  }
}
