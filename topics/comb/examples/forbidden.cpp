#include "automaton.hpp"
using namespace cp;

int main() {
    long long n;
    int m;
    std::cin >> n >> m;
    std::vector<std::string> words(m); for (auto &w : words) std::cin >> w;
    AvoidWords<> language("01",words);
    auto r = language.recurrence();
    std::cout << r.nth(n) << '\n';
}
