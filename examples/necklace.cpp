#include "burnside.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::cout << Burnside<>::necklaces(n, 2) << ' '
              << Burnside<>::binary(n, k) << std::endl;
}
