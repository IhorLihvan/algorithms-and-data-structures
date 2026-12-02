// == steps ==
#include <iostream>

#include "markov.h"

int main() {
  const std::vector<Rule> increment = ParseRules(
      "*0 -> 0*\n"
      "*1 -> 1*\n"
      "* -> |\n"
      "0| ->. 1\n"
      "1| -> |0\n"
      "| ->. 1\n"
      "-> *\n");
  std::cout << "n  best (10..0)  worst (11..1)" << std::endl;
  for (std::size_t n = 1; n <= 8; ++n) {
    std::string best = "1" + std::string(n - 1, '0');
    // Для n = 1 слова "1" і "0" дають різні результати; беремо "0" як найкращий.
    if (n == 1) {
      best = "0";
    }
    std::string worst(n, '1');
    std::cout << n << "  " << RunMarkov(best, increment).steps << "  "
              << RunMarkov(worst, increment).steps << std::endl;
  }
  return 0;
}