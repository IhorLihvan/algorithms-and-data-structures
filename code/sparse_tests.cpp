// Тести розрідженої матриці: порівняння зі звичайним двовимірним
// масивом на випадкових операціях і граничні випадки.

#include <iostream>
#include <random>
#include <vector>

#include "csr_matrix.h"
#include "sparse_matrix.h"

namespace {

int failures = 0;

#define CHECK(condition)                                        \
  do {                                                          \
    if (!(condition)) {                                         \
      std::cout << "FAIL line " << __LINE__ << ": " #condition \
                << std::endl;                                   \
      ++failures;                                               \
    }                                                           \
  } while (false)

using Dense = std::vector<std::vector<double>>;

// Перевіряє, що матриця збігається з масивом і що nnz правильний
void CheckSame(const SparseMatrix& s, const Dense& d) {
  int nonzero = 0;
  for (int i = 0; i < s.Rows(); ++i) {
    for (int j = 0; j < s.Columns(); ++j) {
      CHECK(s.Get(i, j) == d[i][j]);
      if (d[i][j] != 0.0) {
        ++nonzero;
      }
    }
    // Рядок впорядкований за стовпцем і не містить нулів
    const std::vector<SparseMatrix::Entry>& line = s.RowEntries(i);
    for (std::size_t k = 0; k < line.size(); ++k) {
      CHECK(line[k].value != 0.0);
      if (k > 0) {
        CHECK(line[k - 1].column < line[k].column);
      }
    }
  }
  CHECK(s.NonZeroCount() == nonzero);
}

void RandomTest() {
  std::mt19937 gen(2026);
  const int kRows = 23;
  const int kColumns = 17;
  std::uniform_int_distribution<int> row(0, kRows - 1);
  std::uniform_int_distribution<int> column(0, kColumns - 1);
  // Значення --- цілі від -3 до 3, тож нулі трапляються часто,
  // а суми обчислюються точно
  std::uniform_int_distribution<int> value(-3, 3);

  SparseMatrix s(kRows, kColumns);
  Dense d(kRows, std::vector<double>(kColumns, 0.0));
  for (int step = 0; step < 5000; ++step) {
    int i = row(gen);
    int j = column(gen);
    double v = value(gen);
    CHECK(s.Set(i, j, v));
    d[i][j] = v;
  }
  CheckSame(s, d);

  // Множення на вектор: розріджена, CSR і звичайний масив
  std::vector<double> x(kColumns);
  for (int j = 0; j < kColumns; ++j) {
    x[j] = value(gen);
  }
  std::vector<double> expected(kRows, 0.0);
  for (int i = 0; i < kRows; ++i) {
    for (int j = 0; j < kColumns; ++j) {
      expected[i] += d[i][j] * x[j];
    }
  }
  CHECK(s.Multiply(x) == expected);
  CsrMatrix c(s);
  CHECK(c.Multiply(x) == expected);
  CHECK(c.NonZeroCount() == s.NonZeroCount());
  for (int i = 0; i < kRows; ++i) {
    for (int j = 0; j < kColumns; ++j) {
      CHECK(c.Get(i, j) == d[i][j]);
    }
  }

  // Транспонування
  SparseMatrix t = s.Transpose();
  CHECK(t.Rows() == kColumns);
  CHECK(t.Columns() == kRows);
  Dense dt(kColumns, std::vector<double>(kRows, 0.0));
  for (int i = 0; i < kRows; ++i) {
    for (int j = 0; j < kColumns; ++j) {
      dt[j][i] = d[i][j];
    }
  }
  CheckSame(t, dt);

  // Додавання, зокрема з протилежними значеннями (нулі зникають)
  SparseMatrix other(kRows, kColumns);
  for (int step = 0; step < 300; ++step) {
    int i = row(gen);
    int j = column(gen);
    double v = step % 3 == 0 ? -d[i][j] : value(gen);
    other.Set(i, j, v);
  }
  for (int i = 0; i < kRows; ++i) {
    for (int j = 0; j < kColumns; ++j) {
      d[i][j] += other.Get(i, j);
    }
  }
  CHECK(s.Add(other));
  CheckSame(s, d);

  // A + A = 2A: додавання матриці до самої себе
  SparseMatrix twice = s;
  CHECK(twice.Add(twice));
  for (int i = 0; i < kRows; ++i) {
    for (int j = 0; j < kColumns; ++j) {
      d[i][j] *= 2;
    }
  }
  CheckSame(twice, d);
}

void EdgeCases() {
  SparseMatrix s(3, 4);
  CHECK(s.NonZeroCount() == 0);
  CHECK(!s.Set(3, 0, 1));    // рядок поза межами
  CHECK(!s.Set(0, -1, 1));   // стовпець поза межами
  CHECK(s.Get(5, 5) == 0.0);
  CHECK(s.RowEntries(7).empty());
  CHECK(s.Set(1, 1, 0));     // нуль на місці нуля: нічого
  CHECK(s.NonZeroCount() == 0);
  CHECK(s.Set(1, 1, 4));
  CHECK(s.Set(1, 1, 5));     // заміна, а не новий елемент
  CHECK(s.NonZeroCount() == 1);
  CHECK(s.Get(1, 1) == 5.0);

  CHECK(s.Multiply({1, 2}).empty());   // довжина не 4
  SparseMatrix wrong(4, 3);
  CHECK(!s.Add(wrong));
  CHECK(s.NonZeroCount() == 1);        // невдале Add нічого не змінює

  SparseMatrix tiny(0, -2);            // розмір обмежено знизу 1
  CHECK(tiny.Rows() == 1 && tiny.Columns() == 1);

  s.Clear();
  CHECK(s.NonZeroCount() == 0);
  CHECK(s.Get(1, 1) == 0.0);

  CsrMatrix empty_csr(s);
  CHECK(empty_csr.NonZeroCount() == 0);
  CHECK(empty_csr.Get(-1, 0) == 0.0);
  CHECK(empty_csr.Multiply({1, 1, 1, 1}) ==
        std::vector<double>({0, 0, 0}));
}

}  // namespace

int main() {
  RandomTest();
  EdgeCases();
  if (failures == 0) {
    std::cout << "All sparse matrix tests passed" << std::endl;
  }
  return failures == 0 ? 0 : 1;
}
