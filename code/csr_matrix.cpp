#include "csr_matrix.h"

#include <algorithm>

// == build ==
CsrMatrix::CsrMatrix(const SparseMatrix& matrix)
    : rows_(matrix.Rows()), columns_(matrix.Columns()) {
  values_.reserve(matrix.NonZeroCount());
  column_of_.reserve(matrix.NonZeroCount());
  row_start_.reserve(rows_ + 1);
  for (int i = 0; i < rows_; ++i) {
    // Рядок i займає позиції [row_start_[i], row_start_[i + 1])
    row_start_.push_back(static_cast<int>(values_.size()));
    for (const SparseMatrix::Entry& e : matrix.RowEntries(i)) {
      values_.push_back(e.value);
      column_of_.push_back(e.column);
    }
  }
  row_start_.push_back(static_cast<int>(values_.size()));
}

// == get ==
double CsrMatrix::Get(int row, int column) const {
  if (row < 0 || row >= rows_ || column < 0 || column >= columns_) {
    return 0.0;
  }
  auto first = column_of_.begin() + row_start_[row];
  auto last = column_of_.begin() + row_start_[row + 1];
  auto it = std::lower_bound(first, last, column);
  if (it != last && *it == column) {
    return values_[it - column_of_.begin()];
  }
  return 0.0;
}

// == multiply ==
std::vector<double> CsrMatrix::Multiply(
    const std::vector<double>& x) const {
  if (static_cast<int>(x.size()) != columns_) {
    return {};
  }
  std::vector<double> y(rows_, 0.0);
  for (int i = 0; i < rows_; ++i) {
    for (int k = row_start_[i]; k < row_start_[i + 1]; ++k) {
      y[i] += values_[k] * x[column_of_[k]];
    }
  }
  return y;
}

// == rest ==
int CsrMatrix::NonZeroCount() const {
  return static_cast<int>(values_.size());
}

// Виводить три масиви формату
std::ostream& operator<<(std::ostream& out, const CsrMatrix& matrix) {
  out << "values:    ";
  for (double v : matrix.values_) {
    out << v << ' ';
  }
  out << std::endl << "column_of: ";
  for (int c : matrix.column_of_) {
    out << c << ' ';
  }
  out << std::endl << "row_start: ";
  for (int s : matrix.row_start_) {
    out << s << ' ';
  }
  out << std::endl;
  return out;
}
