#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "disjoint_sets.h"

// Друкує компоненти у вигляді {a, b} {c} ... (вершини a..k).
void PrintComponents(DisjointSets& sets, std::size_t n) {
  std::vector<std::string> groups(n);
  for (std::size_t v = 0; v < n; ++v) {
    std::size_t root = sets.Find(v);
    if (!groups[root].empty()) {
      groups[root] += ", ";
    }
    groups[root] += static_cast<char>('a' + v);
  }
  for (const std::string& group : groups) {
    if (!group.empty()) {
      std::cout << "{" << group << "} ";
    }
  }
  std::cout << std::endl;
}

int main() {
  // Вправа 19.1-1 з Кормена: вершини a..k, ребра в заданому порядку.
  const std::size_t kVertexCount = 11;
  const std::vector<std::pair<char, char>> edges = {
      {'d', 'i'}, {'f', 'k'}, {'g', 'i'}, {'b', 'g'}, {'a', 'h'}, {'i', 'j'},
      {'d', 'k'}, {'b', 'j'}, {'d', 'f'}, {'g', 'j'}, {'a', 'e'}};
  DisjointSets sets(kVertexCount);
  std::cout << "Start: ";
  PrintComponents(sets, kVertexCount);
  std::size_t unions = 0;
  for (const auto& edge : edges) {
    bool merged = sets.Union(edge.first - 'a', edge.second - 'a');
    unions += merged ? 1 : 0;
    std::cout << "(" << edge.first << "," << edge.second << ") ";
    std::cout << (merged ? "union:  " : "same:   ");
    PrintComponents(sets, kVertexCount);
  }
  std::cout << "Components: " << sets.Count() << std::endl;
  std::cout << "Union merged " << unions << " times, |E| = " << edges.size()
            << std::endl;
  return 0;
}