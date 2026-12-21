#include "counting.hpp"
using namespace cp;

int main() {
    int n, k, gap;
    std::cin >> n >> k >> gap;
    std::cout << Counting<>::spaced(n, k, gap) << std::endl;
}
