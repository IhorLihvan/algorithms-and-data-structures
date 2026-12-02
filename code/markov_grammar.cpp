#include <iostream>
#include <string>

#include "markov.h"

// Розпізнавання беззнакового цілого за граматикою Костіва (с. 50).
// Підстановки виконують виведення навпаки (згортку):
// D = <цифра>, C = <чс>, N = <число>.
int main() {
  std::string rules;
  for (char digit = '0'; digit <= '9'; ++digit) {
    rules += std::string(1, digit) + " -> D\n";
  }
  rules +=
      "CD -> C\n"
      "D -> C\n"
      "C -> N\n";
  const std::vector<Rule> parsed = ParseRules(rules);
  RunMarkov("648", parsed, true);
  for (const std::string word : {"7", "0120", "12a3", ""}) {
    MarkovResult result = RunMarkov(word, parsed);
    std::cout << "'" << word << "' -> '" << result.word << "' : "
              << (result.word == "N" ? "число" : "не число") << std::endl;
  }
  return 0;
}