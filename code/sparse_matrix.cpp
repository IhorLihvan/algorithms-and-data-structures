#include "sparse_matrix.h"

#include <algorithm>
#include <iomanip>

// == constructor ==
SparseMatrix::SparseMatrix(int rows, int columns)
    : rows_(std::max(rows, 1)),
      columns_(std::max(columns, 1)),
      entries_(rows_) {}

bool SparseMatrix::IsValid(int row, int column) const {
  return row >= 0 && row < rows_ && column >= 0 && column < columns_;
}

// == get ==
double SparseMatrix::Get(int row, int column) const {
  if (!IsValid(row, column)) {
    return 0.0;
  }
  const std::vector<Entry>& line = entries_[row];
  // Двійковий пошук першого елемента зі стовпцем >= column
  auto it = std::lower_bound(
      line.begin(), line.end(), column,
      [](const Entry& e, int c) { return e.column < c; });
  if (it != line.end() && it->column == column) {
    return it->value;
  }
  return 0.0;   // елемента немає --- отже, це нуль
}

// == set ==
bool SparseMatrix::Set(int row, int column, double value) {
  if (!IsValid(row, column)) {
    return false;
  }
  std::vector<Entry>& line = entries_[row];
  auto it = std::lower_bound(
      line.begin(), line.end(), column,
      [](const Entry& e, int c) { return e.column < c; });
  bool exists = it != line.end() && it->column == column;
  if (value == 0.0) {
    if (exists) {          // нуль не зберігаємо: вилучаємо елемент
      line.erase(it);
      --count_;
    }
  } else if (exists) {
    it->value = value;     // елемент є: нове значення
  } else {
    line.insert(it, {column, value});   // зсув хвоста рядка
    ++count_;
  }
  return true;
}

// == add ==
bool SparseMatrix::Add(const SparseMatrix& other) {
  if (rows_ != other.rows_ || columns_ != other.columns_) {
    return false;
  }
  count_ = 0;
  for (int i = 0; i < rows_; ++i) {
    const std::vector<Entry>& a = entries_[i];
    const std::vector<Entry>& b = other.entries_[i];
    std::vector<Entry> sum;
    sum.reserve(a.size() + b.size());
    std::size_t p = 0;
    std::size_t q = 0;
    // Злиття двох впорядкованих рядків, як у сортуванні злиттям
    while (p < a.size() || q < b.size()) {
      Entry e;
      if (q == b.size() ||
          (p < a.size() && a[p].column < b[q].column)) {
        e = a[p++];
      } else if (p == a.size() || b[q].column < a[p].column) {
        e = b[q++];
      } else {
        e = {a[p].column, a[p].value + b[q].value};
        ++p;
        ++q;
      }
      if (e.value != 0.0) {   // 2 + (-2) = 0 не зберігаємо
        sum.push_back(e);
      }
    }
    count_ += static_cast<int>(sum.size());
    entries_[i] = std::move(sum);
  }
  return true;
}

// == transpose ==
SparseMatrix SparseMatrix::Transpose() const {
  SparseMatrix result(columns_, rows_);
  // Рядки обходимо за зростанням i, тож кожен рядок результату
  // отримує елементи вже впорядкованими: досить push_back
  for (int i = 0; i < rows_; ++i) {
    for (const Entry& e : entries_[i]) {
      result.entries_[e.column].push_back({i, e.value});
    }
  }
  result.count_ = count_;
  return result;
}

// == multiply ==
std::vector<double> SparseMatrix::Multiply(
    const std::vector<double>& x) const {
  if (static_cast<int>(x.size()) != columns_) {
    return {};   // розміри не узгоджені
  }
  std::vector<double> y(rows_, 0.0);
  for (int i = 0; i < rows_; ++i) {
    for (const Entry& e : entries_[i]) {   // лише ненульові
      y[i] += e.value * x[e.column];
    }
  }
  return y;
}

// == rest ==
int SparseMatrix::Rows() const {
  return rows_;
}

int SparseMatrix::Columns() const {
  return columns_;
}

int SparseMatrix::NonZeroCount() const {
  return count_;
}

void SparseMatrix::Clear() {
  for (std::vector<Entry>& line : entries_) {
    line.clear();
  }
  count_ = 0;
}

const std::vector<SparseMatrix::Entry>& SparseMatrix::RowEntries(
    int row) const {
  static const std::vector<Entry> kEmpty;
  if (row < 0 || row >= rows_) {
    return kEmpty;   // рядка немає: порожній рядок, а не помилка
  }
  return entries_[row];
}

// Виводить матрицю повністю, разом із нулями
std::ostream& operator<<(std::ostream& out,
                         const SparseMatrix& matrix) {
  for (int i = 0; i < matrix.rows_; ++i) {
    for (int j = 0; j < matrix.columns_; ++j) {
      out << std::setw(4) << matrix.Get(i, j);
    }
    out << std::endl;
  }
  return out;
}
