#pragma once
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// 多队列依次取队首。任务 (耗时>0,权重>=0)，最小化带权完成时间和。
inline long long
chains(const std::vector<std::vector<std::pair<long long, long long>>> &queues) {
  struct Block {
    long long duration, weight, cost;
    int id;
  };

  auto lowerDensity = [](Block a, Block b) {
    return (__int128)a.weight * b.duration < (__int128)b.weight * a.duration;
  };
  std::priority_queue<Block, std::vector<Block>, decltype(lowerDensity)> ready(
      lowerDensity);
  std::vector<std::vector<Block>> blocks(queues.size());
  for (int i = 0; i < (int)queues.size(); ++i) {
    auto &stack = blocks[i];
    for (auto [duration, weight] : queues[i]) {
      Block b{duration, weight, duration * weight, i};
      while (!stack.empty() && lowerDensity(stack.back(), b)) {
        auto a = stack.back();
        stack.pop_back();
        b.cost += a.cost + a.duration * b.weight;
        b.duration += a.duration;
        b.weight += a.weight;
      }
      stack.push_back(b);
    }
    if (!stack.empty())
      ready.push(stack.front());
  }
  long long time = 0, res = 0;
  std::vector<int> at(queues.size());
  while (!ready.empty()) {
    auto b = ready.top();
    ready.pop();
    res += time * b.weight + b.cost;
    time += b.duration;
    int i = b.id;
    if (++at[i] < (int)blocks[i].size())
      ready.push(blocks[i][at[i]]);
  }
  return res;
}
} // namespace cp
