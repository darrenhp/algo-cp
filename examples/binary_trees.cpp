#include "lagrange.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    // 非空树 T = x(1+T)²。
    mint ans = n ? Lagrange<>::coefficient({1, 2, 1}, n) : mint(1);
    std::cout << ans << std::endl;
}
