#include "text_formatting_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = text_formatting_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << text_formatting_test_support::run(vector) << '\n';
  }
  return 0;
}
