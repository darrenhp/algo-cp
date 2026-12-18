#include "dp.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::cout << DP<>::inversions(n, k)[k] << std::endl;
}
