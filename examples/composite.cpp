#include "prime_power.hpp"
using namespace comb;

int main() {
    long long n;
    int k, m;
    std::cin >> n >> k >> m;
    std::cout << BinomialMod(m).C(n + (k - 1), k - 1) << std::endl;
}
