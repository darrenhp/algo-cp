#include "counting.hpp"
using namespace comb;

int main() {
    int n, s;
    std::cin >> n >> s;
    std::vector<int> lo(n), hi(n);
    for (int &x : lo) std::cin >> x;
    for (int &x : hi) std::cin >> x;
    std::cout << Counting<>::ranges(s, lo, hi) << std::endl;
}
