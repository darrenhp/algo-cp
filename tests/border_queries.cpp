#include "border_tree.hpp"
#include "fail_index.hpp"
#include <string>
#include <random>

int main() {
  std::mt19937 rng(123);
  for (int mask = 1; mask < 512; ++mask) {
    std::string s;
    for (int k = mask; k > 1; k /= 2) s += char('a' + k % 2);
    cp::BorderTree tree(s);
    cp::ActivePatterns active(tree);
    cp::PrefixVisits visits(tree);
    int n = s.size();
    std::vector<int> w(n + 1);
    for (int step = 0; step < 40; ++step) {
      int i = rng() % (n + 1), x = int(rng() % 21) - 10;
      w[i] += x;
      active.add(i, x);
      visits.add(i, x);
      for (int v = 0; v <= n; ++v) {
        int path = 0, subtree = 0;
        for (int u = 0; u <= n; ++u) {
          if (s.substr(0, v).ends_with(s.substr(0, u))) path += w[u];
          if (s.substr(0, u).ends_with(s.substr(0, v))) subtree += w[u];
        }
        assert(active.query(v) == path && visits.query(v) == subtree);
      }
    }
    std::vector<std::array<int, 3>> qs;
    std::vector<int> ans;
    for (int d = 0; d <= n; ++d) {
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          int cnt = 0;
          for (int j = l; j + d <= r; ++j) cnt += s.compare(j,d,s,0,d) == 0;
          qs.push_back({d,l,r});
          ans.push_back(cnt);
        }
      }
    }
    assert(cp::prefix_occurrences(tree, qs) == ans);
    assert(!tree.has_lifting());
  }
}
