#include "probability.hpp"
using namespace comb;

int main() {
    int a, b;
    std::cin >> a >> b;
    mint p = mint(a) / b;
    std::cout << Probability<>::collect({p, 1 - p}, 2) << std::endl;
}
