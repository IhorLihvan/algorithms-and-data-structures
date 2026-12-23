#include <iostream>
#include <vector>

#include "csr_matrix.h"
#include "sparse_matrix.h"

// Виводить вектор в один рядок
void PrintVector(const std::vector<double>& v) {
  for (double x : v) {
    std::cout << x << ' ';
  }
  std::cout << std::endl;
}

int main() {
  // == build ==
  // Матриця 6 x 5 з прикладу Костіва; у книзі рядки й стовпці
  // нумеруються з 1, у програмі --- з 0
  SparseMatrix a(6, 5);
  a.Set(0, 2, 6);
  a.Set(0, 4, 9);
  a.Set(1, 0, 2);
  a.Set(1, 3, 7);
  a.Set(1, 4, 8);
  a.Set(3, 2, 12);
  a.Set(4, 3, 3);
  std::cout << a;
  std::cout << "nnz = " << a.NonZeroCount() << " of "
            << a.Rows() * a.Columns() << std::endl;

  // == triplets ==
  // Три вектори Костіва: значення V, рядки R, стовпці S (з 1)
  std::cout << "V: ";
  for (int i = 0; i < a.Rows(); ++i) {
    for (const SparseMatrix::Entry& e : a.RowEntries(i)) {
      std::cout << e.value << ' ';
    }
  }
  std::cout << std::endl << "R: ";
  for (int i = 0; i < a.Rows(); ++i) {
    for (std::size_t k = 0; k < a.RowEntries(i).size(); ++k) {
      std::cout << i + 1 << ' ';
    }
  }
  std::cout << std::endl << "S: ";
  for (int i = 0; i < a.Rows(); ++i) {
    for (const SparseMatrix::Entry& e : a.RowEntries(i)) {
      std::cout << e.column + 1 << ' ';
    }
  }
  std::cout << std::endl;

  // == csr ==
  CsrMatrix c(a);
  std::cout << c;
  std::cout << "Get(3, 2) = " << c.Get(3, 2) << std::endl;   // 12
  std::cout << "Get(2, 2) = " << c.Get(2, 2) << std::endl;   // 0

  // == operations ==
  std::vector<double> x = {1, 1, 1, 1, 1};
  std::cout << "A * x = ";
  PrintVector(a.Multiply(x));   // суми рядків
  std::cout << "C * x = ";
  PrintVector(c.Multiply(x));   // те саме

  std::cout << a.Transpose();   // 5 x 6

  a.Set(1, 0, 0);   // нуль: елемент вилучається
  std::cout << "after Set(1, 0, 0): nnz = " << a.NonZeroCount()
            << std::endl;

  SparseMatrix b(6, 5);
  b.Set(0, 2, -6);   // 6 + (-6) = 0
  b.Set(2, 1, 5);
  std::cout << std::boolalpha << a.Add(b) << ", nnz = "
            << a.NonZeroCount() << std::endl;
  std::cout << a.Add(a.Transpose()) << std::endl;   // 6x5 + 5x6
}
