// == sieve ==
#include <iostream>

#include "bit_set.h"

// Решето Ератосфена: у множині primes лишаються тільки прості числа.
BitSet Sieve(std::size_t n) {
  BitSet primes(n + 1);
  for (std::size_t x = 2; x <= n; ++x) {
    primes.Insert(x);
  }
  for (std::size_t p = 2; p * p <= n; ++p) {
    if (!primes.Search(p)) {
      continue;
    }
    for (std::size_t multiple = p * p; multiple <= n; multiple += p) {
      primes.Delete(multiple);
    }
  }
  return primes;
}

int main() {
  BitSet small = Sieve(50);
  std::cout << "Primes up to 50:";
  for (std::size_t p : small.Elements()) {
    std::cout << " " << p;
  }
  std::cout << std::endl;

  std::cout << "Count up to 100:       " << Sieve(100).Size() << std::endl;
  std::cout << "Count up to 1000000:   " << Sieve(1000000).Size() << std::endl;
  return 0;
}