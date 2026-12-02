#include <cassert>
#include <iostream>
#include <set>
#include <vector>

#include "bit_set.h"

// Порівнюємо BitSet зі std::set на випадковій послідовності операцій.
void RandomTest() {
  const std::size_t kUniverse = 200;
  BitSet bits(kUniverse);
  std::set<std::size_t> reference;
  unsigned state = 12345;
  for (int step = 0; step < 20000; ++step) {
    state = state * 1103515245u + 12345u;
    std::size_t x = (state >> 8) % kUniverse;
    if ((state >> 4) % 3 == 0) {
      bits.Delete(x);
      reference.erase(x);
    } else {
      bits.Insert(x);
      reference.insert(x);
    }
    assert(bits.Search(x) == (reference.count(x) > 0));
    assert(bits.Size() == reference.size());
  }
  std::vector<std::size_t> expected(reference.begin(), reference.end());
  assert(bits.Elements() == expected);
  assert(*bits.Minimum() == *reference.begin());
  assert(*bits.Maximum() == *reference.rbegin());
}

void BoundaryTest() {
  BitSet s(130);
  for (std::size_t x : {0, 63, 64, 127, 129}) {
    s.Insert(x);
  }
  assert(s.Size() == 5);
  assert(*s.Successor(63) == 64);
  assert(*s.Successor(64) == 127);
  assert(*s.Successor(127) == 129);
  assert(!s.Successor(129).has_value());
  assert(Complement(s).Size() == 125);
  assert(IsSubset(s, s));
  assert(Intersection(s, Complement(s)).IsEmpty());
  assert(Union(s, Complement(s)).Size() == 130);
}

int main() {
  RandomTest();
  BoundaryTest();
  std::cout << "All tests passed" << std::endl;
  return 0;
}
