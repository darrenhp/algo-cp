#include "structures.hpp"
using namespace comb;

int main() {
    int n;
    std::cin >> n;
    std::vector<int> counts(n);
    for (int &c : counts) std::cin >> c;
    std::cout << Structures<>::separated(counts) << std::endl;
}
