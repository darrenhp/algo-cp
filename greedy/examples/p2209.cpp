#include "../../../include/greedy/fuel.hpp"
#include <iostream>

int main() {
  int n;
  long long cap, initial, goal;
  std::cin >> n >> cap >> initial >> goal;
  std::vector<std::pair<long long, long long>> stations(n);
  for (auto &[pos, p] : stations)
    std::cin >> pos >> p;
  std::cout << cp::roadFuel(goal, cap, initial, stations) << '\n';
}
