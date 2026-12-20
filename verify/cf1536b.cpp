#include "../modules/sam_core.hpp"
#include <iostream>

int main() {
  int tests;
  std::cin >> tests;
  while (tests--) {
    int n;
    std::string s;
    std::cin >> n >> s;
    std::cout << cp::SAM<>(s).shortest_absent() << '\n';
  }
}
