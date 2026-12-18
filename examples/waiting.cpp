#include "probability.hpp"
using namespace comb;

int main() {
    int a, b;
    std::cin >> a >> b;
    auto f = Probability<>::exit_moments({{mint(a)/b}}, 2);
    mint e = f[1][0], m = f[2][0];
    std::cout << e << ' ' << m << ' ' << m-e*e << std::endl;
}
