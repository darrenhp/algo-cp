#include "sequences.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    Poly a(n + 1);
    for (auto &x : a) std::cin >> x;
    auto print = [&](const Poly &row) {
        for (int k = 0; k <= n; ++k) std::cout << (k ? " " : "") << row[k];
        std::cout << std::endl;
    };
    print(Sequences<>::binomial(a, true, true));
    print(Sequences<>::at_least(a));
}
