#include "series.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    Poly tiles = Poly{1, -1, -1}.inv(n + 1);
    // G = exp(x+x²/2)，所以 G' = (1+x)G 且 G(0)=1。
    Poly groups = Series<>::ode({1, 1}, {}, 1, n + 1);
    std::cout << tiles[n] << ' ' << groups[n] * mint::fac(n) << std::endl;
}
