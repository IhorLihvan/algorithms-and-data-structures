#include <chrono>
#include <cstdint>
#include <iostream>
#include <set>
#include <unordered_set>
#include <vector>

#include "bit_set.h"

// Простий лінійний конгруентний генератор, щоб послідовність була однаковою.
class Random {
 public:
  explicit Random(std::uint64_t seed) : state_(seed) {}

  std::size_t Next(std::size_t bound) {
    state_ = state_ * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<std::size_t>((state_ >> 33) % bound);
  }

 private:
  std::uint64_t state_;
};

// Виконує n операцій INSERT, потім n операцій SEARCH над множиною типу Set.
// Повертає час у мілісекундах; sink не дає компілятору викинути цикл.
template <typename Set, typename InsertFn, typename SearchFn>
double Measure(Set& set, const std::vector<std::size_t>& keys, InsertFn insert,
               SearchFn search, std::size_t& sink) {
  auto start = std::chrono::steady_clock::now();
  for (std::size_t key : keys) {
    insert(set, key);
  }
  for (std::size_t key : keys) {
    sink += search(set, key) ? 1 : 0;
  }
  auto finish = std::chrono::steady_clock::now();
  return std::chrono::duration<double, std::milli>(finish - start).count();
}

int main() {
  const std::size_t kUniverse = 1000000;
  const std::size_t kOperations = 1000000;
  Random random(42);
  std::vector<std::size_t> keys(kOperations);
  for (std::size_t& key : keys) {
    key = random.Next(kUniverse);
  }
  std::size_t sink = 0;

  BitSet bits(kUniverse);
  std::set<std::size_t> tree;
  std::unordered_set<std::size_t> hash;
  double bit_ms = Measure(
      bits, keys, [](BitSet& s, std::size_t k) { s.Insert(k); },
      [](BitSet& s, std::size_t k) { return s.Search(k); }, sink);
  double tree_ms = Measure(
      tree, keys, [](std::set<std::size_t>& s, std::size_t k) { s.insert(k); },
      [](std::set<std::size_t>& s, std::size_t k) { return s.count(k) > 0; },
      sink);
  double hash_ms = Measure(
      hash, keys,
      [](std::unordered_set<std::size_t>& s, std::size_t k) { s.insert(k); },
      [](std::unordered_set<std::size_t>& s, std::size_t k) {
        return s.count(k) > 0;
      },
      sink);

  std::cout << "Universe: " << kUniverse << ", operations: " << kOperations
            << " INSERT + " << kOperations << " SEARCH" << std::endl;
  std::cout << "BitSet:              " << bit_ms << " ms" << std::endl;
  std::cout << "std::set:            " << tree_ms << " ms" << std::endl;
  std::cout << "std::unordered_set:  " << hash_ms << " ms" << std::endl;
  std::cout << "Sizes: " << bits.Size() << " " << tree.size() << " "
            << hash.size() << " (check " << sink << ")" << std::endl;
  return 0;
}