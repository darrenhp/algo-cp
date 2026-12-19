#include "dp.hpp"
using namespace cp;

int main() {
    std::string bound;
    int d;
    std::cin >> bound >> d;
    std::cout << DP<>::digits(bound, d)[0] << std::endl;
}
