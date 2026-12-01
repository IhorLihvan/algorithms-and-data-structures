// == letters ==
#include <iostream>
#include <string>

#include "bit_set.h"

int main() {
  // Множина малих латинських літер: 26 бітів, літера c має номер c - 'a'.
  BitSet letters(26);
  for (char c : std::string("duka")) {
    letters.Insert(static_cast<std::size_t>(c - 'a'));
  }
  std::cout << "bits    = " << letters.Bits() << std::endl;
  std::cout << "letters =";
  for (std::size_t x : letters.Elements()) {
    std::cout << " " << static_cast<char>('a' + x);
  }
  std::cout << std::endl;
  std::cout << "bytes   = " << (26 + 63) / 64 * 8 << std::endl;
  return 0;
}