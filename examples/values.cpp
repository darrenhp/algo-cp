#include "dp.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;
    std::cout << DP<>::knapsack(a, 1)[1] << ' ' << DP<>::distinct(a) << std::endl;
}
