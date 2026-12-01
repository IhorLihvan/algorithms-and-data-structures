// == demo ==
#include <iostream>

#include "markov.h"

void Demo(const std::string& word, const std::string& rules_text) {
  MarkovResult result = RunMarkov(word, ParseRules(rules_text), true);
  std::cout << "Result: '" << result.word << "', steps = " << result.steps
            << std::endl;
}

int main() {
  // Збільшення двійкового числа на одиницю. Маркер '*' доходить до кінця
  // слова, перетворюється на маркер переносу '|', який рухається ліворуч.
  const std::string increment =
      "*0 -> 0*\n"
      "*1 -> 1*\n"
      "* -> |\n"
      "0| ->. 1\n"
      "1| -> |0\n"
      "| ->. 1\n"
      "-> *\n";
  Demo("1011", increment);
  Demo("11", increment);

  // Подвоєння унарного числа: кожна одиниця дає дві.
  const std::string doubling =
      "*1 -> 11*\n"
      "* ->.\n"
      "-> *\n";
  Demo("111", doubling);
  return 0;
}