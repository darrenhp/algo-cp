#include "counting.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::cout << Counting<>::catalan(n) << ' '
              << Counting<>::narayana(n, k) << std::endl;
}
