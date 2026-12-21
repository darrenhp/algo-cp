#include "bitset_lcs.hpp"
#include "counting_dp.hpp"
#include "rle.hpp"
#include "sam.hpp"
#include "subsequence_automaton.hpp"
#include <cassert>
#include <sstream>

int main() {
  char literal[] = "aba";
  assert(cp::distinct_subsequences(literal) == 6);
  assert(cp::Subseq<>("abba").is_subsequence(literal));
  assert(std::ranges::distance(cp::rle_view(literal)) == 3);
  std::string text = "a-b-a";
  auto letters = text | std::views::filter([](char c) { return c != '-'; });
  cp::SAM<> sam;
  auto ids = sam.insert(letters);
  assert(ids.size() == 3 && sam.distinct() == 5);
  assert(cp::distinct_subsequences(letters) == 6);
  assert(cp::distinct_subsequences("aba") == 6);
  assert(cp::Subseq<>("abba").is_subsequence(letters));

  std::istringstream input("0 1 0");
  auto stream = std::views::istream<int>(input);
  cp::SAM<2> codes;
  assert(codes.insert(stream).size() == 3 && codes.distinct() == 5);
  cp::SAM<256,0> bytes;
  std::string raw("a\0\xff",3);
  assert(bytes.insert("a\0b").size() == 3);
  bytes.clear();
  assert(bytes.insert(raw | std::views::reverse).size() == 3);
  assert(bytes.go(0,char(255)) > 0 && bytes.go(0,0) > 0);
  cp::SAM<> reversed;
  std::string s = "abc";
  auto states = reversed.insert(s | std::views::reverse);
  assert(states.front() == reversed.go(0,'c'));

  auto groups = cp::rle_view(std::string("aaabb"));
  assert(std::ranges::equal(groups, cp::rle("aaabb")));
  assert(cp::rle("").empty());
  assert(std::ranges::distance(cp::rle_view("a\0\0b")) == 3);
  auto ints = std::views::iota(0,7) | std::views::transform([](int i) { return i/3; });
  auto runs = cp::rle_view(ints) | std::ranges::to<std::vector>();
  assert((runs == std::vector<std::pair<int,int>>{{0,3},{1,3},{2,1}}));
  cp::BitsetLCS dp(std::string(129,'a'));
  assert(dp.solve(std::string(100,'a')) == 100);
}
