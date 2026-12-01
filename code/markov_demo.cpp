// == demo ==
#include <iostream>

#include "markov.h"

// Запускає алгоритм із трасуванням і друкує результат.
void Demo(const std::string& word, const std::string& rules_text,
          std::size_t max_steps = kMaxSteps) {
  MarkovResult result = RunMarkov(word, ParseRules(rules_text), true, max_steps);
  std::cout << "Result: '" << result.word << "', steps = " << result.steps
            << (result.halted ? "" : " (limit reached)") << std::endl;
}

int main() {
  // Віднімання в унарній системі: 11111-11 дає 111 (5 - 2 = 3).
  const std::string subtraction =
      "1-1 -> -\n"
      "-1 -> -\n"
      "- ->.\n";
  Demo("11111-11", subtraction);
  Demo("11-1111", subtraction);

  // Приклад Костіва: видалення символів 'a', окрім останніх.
  Demo("bacaabaa",
       "ab -> b\n"
       "ac -> c\n"
       "aa -> a\n");

  // Алгоритм, що не зупиняється: a -> aa. Зупиняє лише ліміт кроків.
  Demo("a", "a -> aa\n", 5);
  return 0;
}