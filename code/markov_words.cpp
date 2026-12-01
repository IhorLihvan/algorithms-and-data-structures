#include <iostream>
#include <string>

#include "markov.h"

// Обернення слова над {a, b} та перевірка на паліндром (маркерна техніка).
void Reverse(const std::string& word) {
  const std::string rules =
      "aA -> Aa\n"
      "bA -> Ab\n"
      "aB -> Ba\n"
      "bB -> Bb\n"
      "^A -> ^a\n"
      "^B -> ^b\n"
      "|a -> A|\n"
      "|b -> B|\n"
      "| ->\n"
      "^ ->.\n"
      "-> ^|\n";
  MarkovResult result = RunMarkov(word, ParseRules(rules));
  std::cout << "Reverse('" << word << "') = '" << result.word << "' in "
            << result.steps << " steps" << std::endl;
}

void Palindrome(const std::string& word) {
  const std::string rules =
      "Aa -> aA\n"
      "Ab -> bA\n"
      "Ba -> aB\n"
      "Bb -> bB\n"
      "LA ->. 1\n"
      "LB ->. 1\n"
      "aA ->\n"
      "bB ->\n"
      "bA -> N\n"
      "aB -> N\n"
      "aN -> N\n"
      "bN -> N\n"
      "LN ->. 0\n"
      "La -> LA\n"
      "Lb -> LB\n"
      "L ->. 1\n"
      "-> L\n";
  MarkovResult result = RunMarkov(word, ParseRules(rules));
  std::cout << "Palindrome('" << word << "') = " << result.word << " in "
            << result.steps << " steps" << std::endl;
}

int main() {
  Reverse("abb");
  Reverse("aabab");
  Palindrome("abba");
  Palindrome("abaab");
  Palindrome("ababa");
  return 0;
}