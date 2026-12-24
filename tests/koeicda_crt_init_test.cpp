#include "support/koeicda_crt_init_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = koeicda_crt_init_test_support::load_vectors(argv[1]);
  if (vectors.size() != 18U) return 3;
  for (const auto& vector : vectors) {
    const auto result = koeicda_crt_init_test_support::run(vector);
    if (result.find("name=" + vector.name) != 0U) return 4;
  }
  return 0;
}
