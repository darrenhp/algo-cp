#include "coefficients.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    using C = Coefficients<>;
    Poly a{0, 1, mint(1)/2};
    mint scale = mint::fac(n);
    std::cout << C::seq(a,n+1)[n]*scale << ' '
              << C::set(a,n+1)[n]*scale << ' '
              << C::cycle(a,n+1)[n]*scale << std::endl;
}
