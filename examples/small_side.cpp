#include "prime_power.hpp"
using namespace comb;

int main() {
    long long n, k;
    int m;
    std::cin >> n >> k >> m;
    BinomialMod combs(m,0);
    std::cout << combs.C(n,k) << '\n';
}
