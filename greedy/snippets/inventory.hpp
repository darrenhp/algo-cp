#pragma once
#include <algorithm>
#include <map>
#include <stdexcept>
#include <vector>

namespace cp {

// 每天上午限购 supply[i]，下午消耗 demand[i]。非负价格、数量和容量。
// 虚拟库存只在消耗时付款。返回最小总成本，无解返回 -1。
inline long long inventoryCost(const std::vector<long long> &price,
                               const std::vector<long long> &demand,
                               const std::vector<long long> &supply, long long capacity) {
  if (price.size() != demand.size() || price.size() != supply.size() || capacity < 0)
    throw std::invalid_argument("bad sizes");
  std::map<long long, long long> stock;
  long long total = 0, cost = 0;
  for (int i = 0; i < (int)price.size(); ++i) {
    long long add = std::min(capacity, supply[i]);
    if (add) {
      stock[price[i]] += add;
      total += add;
    }
    auto remove = [&](auto it, long long want) {
      long long take = std::min(it->second, want);
      total -= take;
      it->second -= take;
      if (!it->second)
        stock.erase(it);
      return take;
    };
    while (total > capacity)
      remove(std::prev(stock.end()), total - capacity);
    if (total < demand[i])
      return -1;
    long long need = demand[i];
    while (need) {
      auto it = stock.begin();
      auto unitPrice = it->first;
      auto take = remove(it, need);
      cost += unitPrice * take;
      need -= take;
    }
  }
  return cost;
}
} // namespace cp
