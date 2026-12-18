#include "structures.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    std::cout << Structures<>::rooted(n)[n] << ' '
              << Structures<>::unrooted(n)[n] << std::endl;
}
