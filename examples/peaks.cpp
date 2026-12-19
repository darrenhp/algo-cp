#include "counting.hpp"
using namespace cp;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::cout << Counting<>::catalan(n) << ' '
              << Counting<>::narayana(n, k) << std::endl;
}
