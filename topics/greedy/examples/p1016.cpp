#include "../../../include/greedy/fuel.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>

// 输入至多两位小数。用 10^-4 千米作容量单位，百分之一元作单价单位。
long long readScaled() {
  long double x;
  std::cin >> x;
  return std::llround(x * 100);
}

int main() {
  auto goal = readScaled() * 100;
  auto cap = readScaled();
  auto mileage = readScaled();
  auto p = readScaled();
  int n;
  std::cin >> n;
  std::vector<std::pair<long long, long long>> stations{{0, p}};
  for (int i = 0; i < n; i++) {
    auto x = readScaled() * 100;
    auto price = readScaled();
    stations.emplace_back(x, price);
  }
  if (!goal) {
    std::cout << "0.00\n";
    return 0;
  }
  auto val = cp::roadFuel(goal, cap * mileage, 0, stations);
  if (val < 0 || !mileage) {
    std::cout << "No Solution\n";
    return 0;
  }
  long long cents = (val + 50 * mileage) / (100 * mileage);
  std::cout << cents / 100 << '.' << std::setw(2) << std::setfill('0') << cents % 100
            << '\n';
}
