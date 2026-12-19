#include "arithmetic.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    std::vector<mint> a(n + 1); for (int i = 1; i <= n; ++i) std::cin >> a[i];
    std::vector<mint> b(n + 1); for (int i = 1; i <= n; ++i) std::cin >> b[i];
    auto print = [&](const std::vector<mint> &row) {
        for (int i = 1; i <= n; ++i) std::cout << (i > 1 ? " " : "") << row[i];
        std::cout << std::endl;
    };
    print(Arithmetic::dirichlet(a, b));
    print(Arithmetic::lattice(a, b, true));
    print(Arithmetic::lattice(a, b, false));
}
