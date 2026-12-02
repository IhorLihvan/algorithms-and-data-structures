// == laws ==
#include <iostream>

#include "bit_set.h"

BitSet Make(std::size_t universe_size, std::initializer_list<std::size_t> xs) {
  BitSet result(universe_size);
  for (std::size_t x : xs) {
    result.Insert(x);
  }
  return result;
}

int main() {
  std::cout << std::boolalpha;
  BitSet a = Make(16, {1, 2, 3, 4});
  BitSet b = Make(16, {3, 4, 5});
  BitSet c = Make(16, {4, 5, 6, 7});

  std::cout << "A          = " << a.Bits() << std::endl;
  std::cout << "B          = " << b.Bits() << std::endl;
  std::cout << "A u B      = " << Union(a, b).Bits() << std::endl;
  std::cout << "A n B      = " << Intersection(a, b).Bits() << std::endl;
  std::cout << "A \\ B      = " << Difference(a, b).Bits() << std::endl;
  std::cout << "A xor B    = " << SymmetricDifference(a, b).Bits()
            << std::endl;
  std::cout << "not A      = " << Complement(a).Bits() << std::endl;
  std::cout << "A in A u B = " << IsSubset(a, Union(a, b)) << std::endl;
  std::cout << "A in B     = " << IsSubset(a, b) << std::endl;

  // Тотожність |A u B| = |A| + |B| - |A n B|.
  std::cout << "|A u B| = " << Union(a, b).Size() << ", |A| + |B| - |A n B| = "
            << a.Size() + b.Size() - Intersection(a, b).Size() << std::endl;

  // Закон де Моргана: не (B u C) = (не B) n (не C).
  BitSet left = Complement(Union(b, c));
  BitSet right = Intersection(Complement(b), Complement(c));
  std::cout << "De Morgan  = " << (left.Bits() == right.Bits()) << std::endl;

  // Дистрибутивність: A n (B u C) = (A n B) u (A n C).
  BitSet d1 = Intersection(a, Union(b, c));
  BitSet d2 = Union(Intersection(a, b), Intersection(a, c));
  std::cout << "Distrib.   = " << (d1.Bits() == d2.Bits()) << std::endl;

  // Універсум із 70 елементів займає два слова; зайві біти не мають
  // потрапляти в доповнення.
  BitSet big(70);
  std::cout << "|not empty set over 70| = " << Complement(big).Size()
            << std::endl;
  return 0;
}