#pragma once
#include <cassert>
#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
// AC 为 cp::AhoCorasick<Sigma,Base>。空桶不参与查询。
// 一个桶内可同时保留增删事件；调用者保证净重数符合题意。
template <class AC> struct OnlineAC {
  using Event = std::pair<std::string, long long>;
  struct Bucket {
    AC ac;
    std::vector<Event> events;
    std::vector<long long> score;
    void build() {
      std::vector<int> ids;
      for (auto &e : events)
        ids.push_back(ac.insert(e.first));
      ac.build();
      score.assign(ac.t.size(), 0);
      for (int i = 0; i < (int)ids.size(); ++i)
        score[ids[i]] += events[i].second;
      ac.fold_down(score, std::plus<long long>());
    }
  };
  std::vector<Bucket> buckets;
  void add(std::string pattern, long long weight = 1) {
    assert(!pattern.empty());
    std::vector<Event> carry;
    carry.emplace_back(std::move(pattern), weight);
    int i = 0;
    while (i < (int)buckets.size() && !buckets[i].events.empty()) {
      for (auto &e : buckets[i].events)
        carry.push_back(std::move(e));
      buckets[i] = Bucket{};
      ++i;
    }
    if (i == (int)buckets.size())
      buckets.emplace_back();
    buckets[i].events = std::move(carry);
    buckets[i].build();
  }
  long long query(std::string_view text) const {
    long long ans = 0;
    for (auto &b : buckets)
      if (!b.events.empty()) {
        int v = 0;
        for (char ch : text) {
          v = b.ac.step(v, ch);
          ans += b.score[v];
        }
      }
    return ans;
  }
};
} // namespace cp
