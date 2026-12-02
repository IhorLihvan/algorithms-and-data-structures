#include <cassert>
#include <iostream>
#include <vector>

#include "disjoint_sets.h"

// Порівняння з наївним масивом міток компонент на випадкових об'єднаннях.
int main() {
  const std::size_t kSize = 300;
  DisjointSets sets(kSize);
  std::vector<std::size_t> label(kSize);
  for (std::size_t i = 0; i < kSize; ++i) {
    label[i] = i;
  }
  unsigned state = 2024;
  for (int step = 0; step < 5000; ++step) {
    state = state * 1103515245u + 12345u;
    std::size_t x = (state >> 8) % kSize;
    state = state * 1103515245u + 12345u;
    std::size_t y = (state >> 8) % kSize;
    sets.Union(x, y);
    std::size_t from = label[x];
    std::size_t to = label[y];
    for (std::size_t i = 0; i < kSize; ++i) {
      if (label[i] == from) {
        label[i] = to;
      }
    }
    if (step % 50 == 0) {
      for (std::size_t i = 0; i < kSize; i += 7) {
        for (std::size_t j = 0; j < kSize; j += 11) {
          assert(sets.SameSet(i, j) == (label[i] == label[j]));
        }
      }
    }
  }
  std::size_t distinct = 0;
  for (std::size_t i = 0; i < kSize; ++i) {
    distinct += (sets.Find(i) == i) ? 1 : 0;
  }
  assert(distinct == sets.Count());
  std::cout << "All tests passed" << std::endl;
  return 0;
}