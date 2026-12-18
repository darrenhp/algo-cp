#include "fps.hpp"
using namespace comb;

// Square a polynomial of n ones under a non-NTT-friendly prime.
int main() {
    int n;
    std::cin >> n;
    FPS<ModInt<1000000007>> a(n,1);
    auto c = a * a;
    std::cout << c.front() << ' ' << c[n-1] << ' ' << c.back() << '\n';
}
