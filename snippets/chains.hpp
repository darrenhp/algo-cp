#pragma once
#include <queue>
#include <utility>
#include <vector>
namespace cp {
// 多队列依次取队首。任务 (耗时>0,权重>=0)，最小化带权完成时间和。
inline long long
chains(const std::vector<std::vector<std::pair<long long, long long>>> &q) {
  struct Block {
    long long t, w, c;
    int id;
  };
  auto lower = [](Block a, Block b) {
    return (__int128)a.w * b.t < (__int128)b.w * a.t;
  };
  std::priority_queue<Block, std::vector<Block>, decltype(lower)> ready(lower);
  std::vector<std::vector<Block>> blocks(q.size());
  for (int i = 0; i < (int)q.size(); ++i) {
    auto &v = blocks[i];
    for (auto [t, w] : q[i]) {
      Block b{t, w, t * w, i};
      while (!v.empty() && lower(v.back(), b)) {
        auto a = v.back();
        v.pop_back();
        b.c += a.c + a.t * b.w;
        b.t += a.t;
        b.w += a.w;
      }
      v.push_back(b);
    }
    if (!v.empty())
      ready.push(v.front());
  }
  long long time = 0, res = 0;
  std::vector<int> at(q.size());
  while (!ready.empty()) {
    auto b = ready.top();
    ready.pop();
    res += time * b.w + b.c;
    time += b.t;
    int i = b.id;
    if (++at[i] < (int)blocks[i].size())
      ready.push(blocks[i][at[i]]);
  }
  return res;
}
} // namespace cp
