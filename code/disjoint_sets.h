// == class ==
#ifndef DISJOINT_SETS_H_
#define DISJOINT_SETS_H_

#include <cstddef>
#include <numeric>
#include <vector>

// Система неперетинних множин: ліс із об'єднанням за рангом
// і стисненням шляху (Кормен, розд. 19.3).
class DisjointSets {
 public:
  explicit DisjointSets(std::size_t n) : parent_(n), rank_(n, 0), count_(n) {
    std::iota(parent_.begin(), parent_.end(), 0);  // MAKE-SET для кожного
  }

  // FIND-SET: повертає представника множини, стискає шлях.
  std::size_t Find(std::size_t x) {
    if (parent_[x] != x) {
      parent_[x] = Find(parent_[x]);
    }
    return parent_[x];
  }

  // UNION: об'єднує множини з x та y. Повертає false, якщо вони вже збігаються.
  bool Union(std::size_t x, std::size_t y) {
    std::size_t root_x = Find(x);
    std::size_t root_y = Find(y);
    if (root_x == root_y) {
      return false;
    }
    Link(root_x, root_y);
    --count_;
    return true;
  }

  bool SameSet(std::size_t x, std::size_t y) {
    return Find(x) == Find(y);
  }

  std::size_t Count() const {
    return count_;
  }

 private:
  // LINK: менший за рангом корінь підвішується під більший.
  void Link(std::size_t x, std::size_t y) {
    if (rank_[x] > rank_[y]) {
      parent_[y] = x;
    } else {
      parent_[x] = y;
      if (rank_[x] == rank_[y]) {
        ++rank_[y];
      }
    }
  }

  std::vector<std::size_t> parent_;
  std::vector<std::size_t> rank_;
  std::size_t count_;
};

#endif  // DISJOINT_SETS_H_