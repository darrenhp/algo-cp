#include "dp.hpp"
using namespace comb;

int main() {
    std::string bound;
    int d;
    std::cin >> bound >> d;
    std::cout << DP<>::digits(bound, d)[0] << std::endl;
}
