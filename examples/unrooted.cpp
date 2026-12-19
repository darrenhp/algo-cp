#include "structures.hpp"
using namespace cp;

int main() {
    int n;
    std::cin >> n;
    std::cout << Structures<>::rooted(n)[n] << ' '
              << Structures<>::unrooted(n)[n] << std::endl;
}
