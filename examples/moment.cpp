#include "counting.hpp"
using namespace comb;

int main() {
    long long n;
    int d;
    std::cin >> n >> d;
    std::cout << Counting<>::moment(n, d) << std::endl;
}
