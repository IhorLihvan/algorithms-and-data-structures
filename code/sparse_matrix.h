#ifndef SPARSE_MATRIX_H_
#define SPARSE_MATRIX_H_

#include <iostream>
#include <vector>

// Розріджена матриця: для кожного рядка --- впорядкований за номером
// стовпця масив ненульових елементів. Нулі не зберігаються.
// Рядки й стовпці нумеруються з 0.
class SparseMatrix {
 public:
  // Ненульовий елемент рядка
  struct Entry {
    int column;
    double value;
  };

  // Розмір m x n; значення менші за 1 замінюються на 1
  SparseMatrix(int rows, int columns);

  int Rows() const;
  int Columns() const;
  int NonZeroCount() const;   // nnz

  double Get(int row, int column) const;   // 0 поза межами
  bool Set(int row, int column, double value);
  bool Add(const SparseMatrix& other);   // this = this + other
  SparseMatrix Transpose() const;
  std::vector<double> Multiply(const std::vector<double>& x) const;
  void Clear();

  // Ненульові елементи рядка за зростанням стовпця
  const std::vector<Entry>& RowEntries(int row) const;

  friend std::ostream& operator<<(std::ostream& out,
                                  const SparseMatrix& matrix);

 private:
  bool IsValid(int row, int column) const;

  int rows_;
  int columns_;
  int count_ = 0;                            // nnz
  std::vector<std::vector<Entry>> entries_;  // m рядків
};

#endif  // SPARSE_MATRIX_H_
