#include "border_tree.hpp"
#include "eertree.hpp"
#include "sam.hpp"
#include "suffix_array.hpp"
#include "suffix_tree.hpp"
#include <map>
#include <random>

using namespace std;

int degree(string_view s) {
  if (s.empty() || !ranges::equal(s, s | views::reverse)) return 0;
  return 1 + degree(s.substr(0, s.size()/2));
}

string binary(int x) {
  string s;
  for (; x > 1; x >>= 1) s += char('a'+x%2);
  ranges::reverse(s);
  return s;
}

int main() {
  mt19937 rng(19);
  for (int mask = 1; mask < (1<<13); ++mask) {
    string s = binary(mask);
    int n = s.size(), disjoint = 0;
    vector<long long> hist(n+1);
    vector<int> weight(n);
    for (int &x : weight) x = rng()%4;
    map<string, vector<int>> positions;
    for (int i = 0; i < n; ++i) {
      for (int j = i+1; j <= n; ++j) {
        auto part = s.substr(i,j-i);
        positions[part].push_back(i);
        for (int k = degree(part); k; --k) ++hist[k];
      }
    }
    assert(cp::Eertree<2>(s).characteristics() == hist);
    long long product = 0;
    for (const auto &[part, starts] : positions) {
      int len = part.size();
      long long total = 0;
      for (int i : starts) total += weight[i];
      product = max(product, total * len);
      if (starts.back()-starts.front() >= len) disjoint = max(disjoint, len);
    }
    auto a = cp::SA::sais(s);
    cp::SuffixTree tree(a.sa, a.height);
    assert(tree.max_weighted_product(weight) == product);
    assert(tree.longest_disjoint() == disjoint);
    cp::BorderTree borders(s);
    for (int k = 1; k <= n+1; ++k) {
      int ans = 0;
      for (int len = 1; len < n; ++len) {
        auto prefix = s.substr(0,len);
        if (s.ends_with(prefix) && (int)positions.at(prefix).size() >= k) ans = len;
      }
      assert(borders.frequent_border(k) == ans);
    }
    int x = 2;
    while (positions.contains(binary(x))) ++x;
    assert(cp::SAM<2>(s).shortest_absent() == binary(x));
  }
  assert(cp::SAM<1>("aaa").shortest_absent() == "aaaa");
}
