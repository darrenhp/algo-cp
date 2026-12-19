#include "mobius.hpp"
using namespace cp;

int main() {
    int n, c;
    std::cin >> n >> c;
    std::cout << Mobius(n).primitive_words(n, mint(c)) << std::endl;
}
