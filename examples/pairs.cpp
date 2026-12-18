#include "min25.hpp"
using namespace comb;

int main() {
    long long n;
    std::cin >> n;
    Min25<> sieve(n);
    // 对每个 p^e，互素要求全部指数给同一侧。
    mint coprime = sieve.sum(2, 0, [](long long, int, long long) { return mint(2); });
    std::cout << sieve.divisors() << ' ' << coprime << std::endl;
}
