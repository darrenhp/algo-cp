#pragma once
#include <algorithm>
#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cp {
// 每轮比较前两项，较大者留队首，较小者放队尾。查询轮次从 1 开始。
struct Duel {
  std::vector<std::pair<int, int>> first;
  int champion;
  std::vector<int> tail;
  explicit Duel(const std::vector<int> &a) {
    if (a.size() < 2)
      throw std::invalid_argument("need two players");
    std::deque<int> q(a.begin(), a.end());
    champion = *std::max_element(a.begin(), a.end());
    while (q.front() != champion) {
      int x = q.front();
      q.pop_front();
      int y = q.front();
      q.pop_front();
      first.emplace_back(x, y);
      q.push_front(std::max(x, y));
      q.push_back(std::min(x, y));
    }
    q.pop_front();
    tail.assign(q.begin(), q.end());
  }
  std::pair<int, int> at(long long t) const {
    if (t < 1)
      throw std::invalid_argument("round starts at 1");
    if ((unsigned long long)t <= first.size())
      return first[t - 1];
    return {champion, tail[(t - 1 - first.size()) % tail.size()]};
  }
};
} // namespace cp
