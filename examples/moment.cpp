#include "counting.hpp"
using namespace cp;

int main() {
    long long n;
    int d;
    std::cin >> n >> d;
    std::cout << Counting<>::moment(n, d) << std::endl;
}
