#ifndef CSR_MATRIX_H_
#define CSR_MATRIX_H_

#include <iostream>
#include <vector>

#include "sparse_matrix.h"

// Стиснений рядковий формат (CSR): три масиви замість m рядків.
// Матрицю будують один раз із SparseMatrix і далі лише читають.
class CsrMatrix {
 public:
  explicit CsrMatrix(const SparseMatrix& matrix);

  int NonZeroCount() const;
  double Get(int row, int column) const;   // 0 поза межами
  std::vector<double> Multiply(const std::vector<double>& x) const;

  friend std::ostream& operator<<(std::ostream& out,
                                  const CsrMatrix& matrix);

 private:
  int rows_;
  int columns_;
  std::vector<double> values_;   // ненульові значення по рядках
  std::vector<int> column_of_;   // стовпець кожного значення
  std::vector<int> row_start_;   // m + 1 меж рядків у values_
};

#endif  // CSR_MATRIX_H_
