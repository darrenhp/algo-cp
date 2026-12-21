#include "suffix_array.hpp"
#include <iostream>
#include <random>
#include <string>

using cp::SuffixArray;
void check(const std::string &s) {
  int n = s.size();
  auto a = SuffixArray::sais(s, true);
  SuffixArray b(s, true);
  std::vector<int> text;
  for (unsigned char c : s)
    text.push_back(c);
  auto c = SuffixArray::sais(text, 255);
  std::vector<int> expected(n);
  std::iota(expected.begin(), expected.end(), 0);
  std::sort(expected.begin(), expected.end(), [&](int i, int j) {
    return std::lexicographical_compare(text.begin() + i, text.end(),
                                        text.begin() + j, text.end());
  });
  assert(a.sa == expected && a.sa == b.sa && a.sa == c.sa);
  assert(a.rank == b.rank && a.rank == c.rank);
  assert(a.height == b.height && a.height == c.height);
  assert(a.distinct() == b.distinct() && a.lcp(n, n) == 0);
  for (int i = 0; i < n; ++i) {
    int j = (i * 13 + 7) % n;
    int l = 0;
    while (i + l < n && j + l < n && s[i + l] == s[j + l])
      ++l;
    assert(a.lcp(i, j) == l);
    int r = i + 1 + (j % (n - i));
    assert(a.interval(i, r) == b.interval(i, r));
  }
}
int main() {
  for (int n = 0, m = 1; n <= 9; ++n, m *= 3)
    for (int mask = 0; mask < m; ++mask) {
      std::string s;
      for (int x = mask, i = 0; i < n; ++i, x /= 3)
        s += char('a' + x % 3);
      check(s);
    }
  for (std::string s :
       {"banana", "mississippi", "abababababa", "mmiissiissiippii"})
    check(s);
  std::mt19937 rng(9207);
  for (int base : {1, 2, 3, 10, 256})
    for (int rep = 0; rep < 300; ++rep) {
      std::string s(rng() % 200, 0);
      for (char &x : s)
        x = char(rng() % base);
      check(s);
    }
  auto wide = SuffixArray::sais(std::vector<int>{500, 0, 500, 0}, 500, true);
  assert(wide.sa == std::vector<int>({3, 1, 2, 0}) && wide.lcp(0, 2) == 2);
  std::string s(200000, 'a');
  auto a = SuffixArray::sais(s);
  assert(a.sa.front() == 199999 && a.height.back() == 199999 &&
         a.distinct() == 200000);
  for (char &x : s)
    x = char(rng() % 4);
  auto b = SuffixArray::sais(s);
  auto c = SuffixArray(s);
  assert(b.sa == c.sa && b.height == c.height);
  std::cout << "SA-IS checks OK\n";
}
