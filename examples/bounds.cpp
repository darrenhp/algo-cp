#include "counting.hpp"
using namespace comb;

int main() {
    int n;
    long long s;
    std::cin >> n >> s;
    std::vector<int> lo(n); for (int &x : lo) std::cin >> x;
    std::vector<int> hi(n); for (int &x : hi) std::cin >> x;
    std::cout << Counting<>::ranges_auto(s, lo, hi) << std::endl;
}
