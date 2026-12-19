#include "dp.hpp"
using namespace cp;

int main() {
    int n;
    long long k;
    std::cin >> n >> k;
    std::cout << DP<>::inversion_count(n, k) << std::endl;
}
