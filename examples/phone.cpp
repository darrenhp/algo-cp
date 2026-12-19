#include "holonomic.hpp"
using namespace cp;

int main() {
    int n;
    std::cin >> n;
    mint older = 1, last = 1;
    for (int i = 2; i <= n; ++i) {
        mint cur = last+(i-1)*older;
        older = last; last = cur;
    }
    mint pairs = 1, sum = 1;
    for (int j = 1; 2*j <= n; ++j) {
        pairs *= 2*j-1;
        sum += mint::C(n,2*j)*pairs;
    }
    auto block = Holonomic<>::nth({1,1},{{1},{-1},{1,-1}},n);
    std::cout << last << ' ' << sum << ' ' << block << '\n';
}
