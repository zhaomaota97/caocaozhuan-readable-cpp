#include "support/koeicda_runtime_message_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      koeicda_runtime_message_test_support::load_vectors(argv[1]);
  if (vectors.size() != 29U) return 3;
  for (const auto& vector : vectors) {
    const auto result =
        koeicda_runtime_message_test_support::run(vector);
    if (result.find("name=" + vector.name) != 0U) return 4;
  }
  if (koeicda_runtime_message_test_support::run_through_runtime_default(
          vectors.front()) != koeicda_runtime_message_test_support::run(
              vectors.front())) {
    return 5;
  }
  return 0;
}
