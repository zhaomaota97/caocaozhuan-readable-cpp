#include "support/koeicda_convert_code_page_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      koeicda_convert_code_page_test_support::load_vectors(argv[1]);
  if (vectors.size() < 16U) return 3;
  for (const auto& vector : vectors) {
    const auto result = koeicda_convert_code_page_test_support::run(vector);
    if (result.find("name=" + vector.name) != 0U) {
      std::cerr << "FAILED: " << vector.name << '\n';
      return 1;
    }
  }
  return 0;
}
