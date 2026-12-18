#include "dp.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    std::string signs;
    if (n > 1) std::cin >> signs;
    std::cout << DP<>::inequalities(signs) << std::endl;
}
