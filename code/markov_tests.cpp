#include <algorithm>
#include <cassert>
#include <iostream>

#include "markov.h"

std::string Run(const std::string& word, const std::string& rules) {
  return RunMarkov(word, ParseRules(rules)).word;
}

// Двійкове число з рядка (для перевірки збільшення на одиницю).
unsigned long ToNumber(const std::string& bits) {
  unsigned long value = 0;
  for (char c : bits) {
    value = value * 2 + (c == '1');
  }
  return value;
}

int main() {
  const std::string subtraction = "1-1 -> -\n-1 -> -\n- ->.\n";
  for (int a = 0; a <= 7; ++a) {
    for (int b = 0; b <= 7; ++b) {
      std::string word = std::string(a, '1') + "-" + std::string(b, '1');
      int expected = a > b ? a - b : 0;
      assert(Run(word, subtraction) == std::string(expected, '1'));
    }
  }

  const std::string increment =
      "*0 -> 0*\n*1 -> 1*\n* -> |\n0| ->. 1\n1| -> |0\n| ->. 1\n-> *\n";
  for (unsigned long n = 1; n < 200; ++n) {
    std::string bits;
    for (unsigned long m = n; m > 0; m /= 2) {
      bits.insert(bits.begin(), (m % 2) ? '1' : '0');
    }
    assert(ToNumber(Run(bits, increment)) == n + 1);
  }

  const std::string doubling = "*1 -> 11*\n* ->.\n-> *\n";
  for (int n = 0; n <= 10; ++n) {
    assert(Run(std::string(n, '1'), doubling) == std::string(2 * n, '1'));
  }

  assert(Run("aabb", "ab -> b\nb ->. a\n") == "ab");
  assert(Run("bbaba", "ba -> c\n") == "bcc");

  MarkovResult loop = RunMarkov("a", ParseRules("a -> aa\n"), false, 50);
  assert(!loop.halted);
  assert(loop.word.size() == 51);


  // Обернення та паліндром: усі слова над {a, b} довжини до 8.
  const std::string reverse_rules =
      "aA -> Aa\nbA -> Ab\naB -> Ba\nbB -> Bb\n^A -> ^a\n^B -> ^b\n"
      "|a -> A|\n|b -> B|\n| ->\n^ ->.\n-> ^|\n";
  const std::string palindrome_rules =
      "Aa -> aA\nAb -> bA\nBa -> aB\nBb -> bB\nLA ->. 1\nLB ->. 1\n"
      "aA ->\nbB ->\nbA -> N\naB -> N\naN -> N\nbN -> N\nLN ->. 0\n"
      "La -> LA\nLb -> LB\nL ->. 1\n-> L\n";
  for (int length = 0; length <= 8; ++length) {
    for (int mask = 0; mask < (1 << length); ++mask) {
      std::string word;
      for (int i = 0; i < length; ++i) {
        word += ((mask >> i) & 1) ? 'b' : 'a';
      }
      std::string reversed(word.rbegin(), word.rend());
      assert(Run(word, reverse_rules) == reversed);
      assert(Run(word, palindrome_rules) == (word == reversed ? "1" : "0"));
    }
  }

  // Граматика беззнакового цілого: усі слова над {0, 1, a} довжини до 6.
  std::string grammar_rules;
  for (char digit = '0'; digit <= '9'; ++digit) {
    grammar_rules += std::string(1, digit) + " -> D\n";
  }
  grammar_rules += "CD -> C\nD -> C\nC -> N\n";
  const char kAlphabet[] = {'0', '1', 'a'};
  for (int length = 0; length <= 6; ++length) {
    int total = 1;
    for (int i = 0; i < length; ++i) {
      total *= 3;
    }
    for (int code = 0; code < total; ++code) {
      std::string word;
      int rest = code;
      for (int i = 0; i < length; ++i) {
        word += kAlphabet[rest % 3];
        rest /= 3;
      }
      bool is_number = !word.empty() && word.find('a') == std::string::npos;
      assert((Run(word, grammar_rules) == "N") == is_number);
    }
  }

  std::cout << "All tests passed" << std::endl;
  return 0;
}