#include "item_detail_format_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      item_detail_format_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << item_detail_format_test_support::run(vector) << '\n';
  }
  return 0;
}
