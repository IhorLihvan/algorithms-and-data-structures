// == types ==
#ifndef MARKOV_H_
#define MARKOV_H_

#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Одна підстановка: from -> to (або from ->. to, якщо terminal == true).
struct Rule {
  std::string from;  // ліва частина (антицедент)
  std::string to;    // права частина (консеквент)
  bool terminal;     // чи є підстановка заключною
};

// Результат роботи алгоритму.
struct MarkovResult {
  std::string word;   // останнє слово
  std::size_t steps;  // кількість виконаних кроків
  bool halted;        // true, якщо алгоритм зупинився сам, а не через ліміт
};

// Обмеження кількості кроків: алгоритм Маркова може не зупинитися.
constexpr std::size_t kMaxSteps = 100000;

// == parse ==
// Прибирає пробіли з обох кінців рядка.
inline std::string Trim(const std::string& text) {
  std::size_t begin = text.find_first_not_of(' ');
  if (begin == std::string::npos) {
    return "";
  }
  std::size_t end = text.find_last_not_of(' ');
  return text.substr(begin, end - begin + 1);
}

// Розбирає рядок виду "1-1 -> -" або "- ->." . Порожня сторона пишеться
// як порожнє місце: "-> *" (порожній антицедент), "- ->." (порожній консеквент).
inline Rule ParseRule(const std::string& line) {
  std::size_t arrow = line.find("->");
  Rule rule;
  rule.from = Trim(line.substr(0, arrow));
  rule.terminal = line.size() > arrow + 2 && line[arrow + 2] == '.';
  rule.to = Trim(line.substr(arrow + (rule.terminal ? 3 : 2)));
  return rule;
}

// Розбирає кілька підстановок, по одній у рядку; порожні рядки пропускає.
inline std::vector<Rule> ParseRules(const std::string& text) {
  std::vector<Rule> rules;
  std::istringstream input(text);
  std::string line;
  while (std::getline(input, line)) {
    if (!Trim(line).empty()) {
      rules.push_back(ParseRule(line));
    }
  }
  return rules;
}

// == interpreter ==
// Виконує нормальний алгоритм Маркова над словом word.
// Якщо trace == true, кожен крок друкується у форматі «номер: слово (правило)».
inline MarkovResult RunMarkov(std::string word, const std::vector<Rule>& rules,
                              bool trace = false,
                              std::size_t max_steps = kMaxSteps) {
  if (trace) {
    std::cout << "Start: '" << word << "'" << std::endl;
  }
  for (std::size_t step = 1; step <= max_steps; ++step) {
    bool applied = false;
    for (std::size_t i = 0; i < rules.size(); ++i) {
      // find повертає найлівіше входження. Для порожнього from це позиція 0.
      std::size_t pos = word.find(rules[i].from);
      if (pos == std::string::npos) {
        continue;
      }
      word.replace(pos, rules[i].from.size(), rules[i].to);
      if (trace) {
        std::cout << "Step " << step << ": '" << word << "' (rule " << i + 1
                  << ")" << std::endl;
      }
      applied = true;
      if (rules[i].terminal) {
        return {word, step, true};
      }
      break;  // після заміни знову починаємо з першого правила
    }
    if (!applied) {
      return {word, step - 1, true};  // жодна підстановка не підійшла
    }
  }
  return {word, max_steps, false};  // перевищено ліміт кроків
}

#endif  // MARKOV_H_