#include "structures.hpp"
using namespace cp;

int main() {
    int n, q;
    std::string pattern;
    std::cin >> n >> q >> pattern;
    std::cout << Structures<>::cluster(n, q, pattern)[n] << std::endl;
}
