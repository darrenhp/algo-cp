#include "online.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    Poly seed(n), kernel(n);
    seed[0] = 1;
    for (int i = 1; i < n; ++i) std::cin >> kernel[i];
    auto f = Online<>::cdq(seed, kernel);
    // 也可直接求 F = 1/(1-K)。
    assert(f == (Poly{1} - kernel).inv(n));
    for (int i = 0; i < n; ++i)
        std::cout << (i ? " " : "") << f[i];
    std::cout << std::endl;
}
