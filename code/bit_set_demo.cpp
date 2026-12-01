// == basic ==
#include <iostream>

#include "bit_set.h"

int main() {
  BitSet s(16);
  for (std::size_t x : {1, 3, 4, 9, 12}) {
    s.Insert(x);
  }
  std::cout << "S          = " << s.Bits() << ", Size = " << s.Size()
            << std::endl;

  std::cout << std::boolalpha;
  std::cout << "Search(9)  = " << s.Search(9) << std::endl;
  std::cout << "Search(8)  = " << s.Search(8) << std::endl;

  s.Insert(4);
  std::cout << "Insert(4)  -> Size = " << s.Size() << std::endl;

  s.Delete(3);
  std::cout << "Delete(3)  -> " << s.Bits() << std::endl;

  std::cout << "Minimum    = " << *s.Minimum() << std::endl;
  std::cout << "Maximum    = " << *s.Maximum() << std::endl;
  std::cout << "Successor(4) = " << *s.Successor(4) << std::endl;
  std::cout << "Successor(12) has value: " << s.Successor(12).has_value()
            << std::endl;

  s.Clear();
  std::cout << "IsEmpty()  = " << s.IsEmpty() << std::endl;
  return 0;
}
