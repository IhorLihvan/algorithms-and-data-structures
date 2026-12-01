// == class ==
#ifndef BIT_SET_H_
#define BIT_SET_H_

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

// Множина цілих чисел 0, 1, ..., N - 1 у вигляді бітової маски:
// біт x дорівнює 1 тоді й лише тоді, коли x належить множині.
class BitSet {
 public:
  // Порожня множина над універсумом {0, ..., universe_size - 1}.
  explicit BitSet(std::size_t universe_size)
      : universe_size_(universe_size),
        words_((universe_size + kWordBits - 1) / kWordBits, 0) {
  }

  // INSERT(x): вмикає біт x. Повторна вставка нічого не змінює.
  void Insert(std::size_t x) {
    assert(x < universe_size_);
    words_[x / kWordBits] |= Mask(x);
  }

  // DELETE(k): вимикає біт k.
  void Delete(std::size_t k) {
    assert(k < universe_size_);
    words_[k / kWordBits] &= ~Mask(k);
  }

  // SEARCH(k): чи ввімкнено біт k.
  bool Search(std::size_t k) const {
    assert(k < universe_size_);
    return (words_[k / kWordBits] & Mask(k)) != 0;
  }

  // IS-EMPTY(): чи не ввімкнено жодного біта.
  bool IsEmpty() const {
    for (std::uint64_t word : words_) {
      if (word != 0) {
        return false;
      }
    }
    return true;
  }

  // SIZE(): кількість елементів. Для кожного слова скидаємо наймолодший
  // одиничний біт (word &= word - 1), доки слово не стане нульовим.
  std::size_t Size() const {
    std::size_t count = 0;
    for (std::uint64_t word : words_) {
      while (word != 0) {
        word &= word - 1;
        ++count;
      }
    }
    return count;
  }

  // CLEAR(): видаляє всі елементи.
  void Clear() {
    for (std::uint64_t& word : words_) {
      word = 0;
    }
  }

  // MINIMUM(): найменший елемент або std::nullopt, якщо множина порожня.
  std::optional<std::size_t> Minimum() const {
    return FindFrom(0);
  }

  // MAXIMUM(): найбільший елемент або std::nullopt.
  std::optional<std::size_t> Maximum() const {
    for (std::size_t i = words_.size(); i > 0; --i) {
      if (words_[i - 1] != 0) {
        return (i - 1) * kWordBits + HighestBit(words_[i - 1]);
      }
    }
    return std::nullopt;
  }

  // SUCCESSOR(k): найменший елемент, більший за k, або std::nullopt.
  std::optional<std::size_t> Successor(std::size_t k) const {
    return FindFrom(k + 1);
  }

  // Усі елементи за зростанням.
  std::vector<std::size_t> Elements() const {
    std::vector<std::size_t> result;
    for (std::optional<std::size_t> x = Minimum(); x.has_value();
         x = Successor(*x)) {
      result.push_back(*x);
    }
    return result;
  }

  // Бітовий рядок довжини N: символ з номером i дорівнює '1', якщо i в множині.
  std::string Bits() const {
    std::string result;
    for (std::size_t i = 0; i < universe_size_; ++i) {
      result += Search(i) ? '1' : '0';
    }
    return result;
  }

  friend BitSet Union(const BitSet& a, const BitSet& b);
  friend BitSet Intersection(const BitSet& a, const BitSet& b);
  friend BitSet Difference(const BitSet& a, const BitSet& b);
  friend BitSet SymmetricDifference(const BitSet& a, const BitSet& b);
  friend BitSet Complement(const BitSet& a);
  friend bool IsSubset(const BitSet& a, const BitSet& b);

 private:
  static constexpr std::size_t kWordBits = 64;

  // Слово, у якому ввімкнено лише біт, що відповідає числу x.
  static std::uint64_t Mask(std::size_t x) {
    return std::uint64_t{1} << (x % kWordBits);
  }

  // Номер наймолодшого одиничного біта (word != 0).
  static std::size_t LowestBit(std::uint64_t word) {
    std::size_t index = 0;
    while ((word & 1) == 0) {
      word >>= 1;
      ++index;
    }
    return index;
  }

  // Номер найстаршого одиничного біта (word != 0).
  static std::size_t HighestBit(std::uint64_t word) {
    std::size_t index = 0;
    while (word > 1) {
      word >>= 1;
      ++index;
    }
    return index;
  }

  // Найменший елемент, не менший за from. Спершу дивимося на слово з from
  // (біти нижче from обнуляємо), потім переходимо до наступних слів.
  std::optional<std::size_t> FindFrom(std::size_t from) const {
    if (from >= universe_size_) {
      return std::nullopt;
    }
    std::size_t i = from / kWordBits;
    std::uint64_t word = words_[i] & ~(Mask(from) - 1);
    while (true) {
      if (word != 0) {
        return i * kWordBits + LowestBit(word);
      }
      ++i;
      if (i == words_.size()) {
        return std::nullopt;
      }
      word = words_[i];
    }
  }

  std::size_t universe_size_;
  std::vector<std::uint64_t> words_;
};

// == set_operations ==
// Об'єднання: побітове АБО.
inline BitSet Union(const BitSet& a, const BitSet& b) {
  assert(a.universe_size_ == b.universe_size_);
  BitSet result(a.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    result.words_[i] = a.words_[i] | b.words_[i];
  }
  return result;
}

// Перетин: побітове І.
inline BitSet Intersection(const BitSet& a, const BitSet& b) {
  assert(a.universe_size_ == b.universe_size_);
  BitSet result(a.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    result.words_[i] = a.words_[i] & b.words_[i];
  }
  return result;
}

// Різниця: біти множини a, яких немає в b.
inline BitSet Difference(const BitSet& a, const BitSet& b) {
  assert(a.universe_size_ == b.universe_size_);
  BitSet result(a.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    result.words_[i] = a.words_[i] & ~b.words_[i];
  }
  return result;
}

// Симетрична різниця: елементи, які є рівно в одній із множин (побітове XOR).
inline BitSet SymmetricDifference(const BitSet& a, const BitSet& b) {
  assert(a.universe_size_ == b.universe_size_);
  BitSet result(a.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    result.words_[i] = a.words_[i] ^ b.words_[i];
  }
  return result;
}

// Доповнення до універсуму. Після інвертування слів треба обнулити зайві
// біти в останньому слові: вони не відповідають жодному числу з універсуму.
inline BitSet Complement(const BitSet& a) {
  BitSet result(a.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    result.words_[i] = ~a.words_[i];
  }
  if (a.universe_size_ % BitSet::kWordBits != 0) {
    result.words_.back() &= BitSet::Mask(a.universe_size_) - 1;
  }
  return result;
}

// A є підмножиною B, якщо різниця A \ B порожня.
inline bool IsSubset(const BitSet& a, const BitSet& b) {
  assert(a.universe_size_ == b.universe_size_);
  for (std::size_t i = 0; i < a.words_.size(); ++i) {
    if ((a.words_[i] & ~b.words_[i]) != 0) {
      return false;
    }
  }
  return true;
}

#endif  // BIT_SET_H_
