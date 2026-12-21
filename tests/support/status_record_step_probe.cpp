#include "status_record_step_fixture.hpp"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!std::ifstream(argv[1]).good()) return 3;
  const auto vectors =
      status_record_step_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 4;
  for (const auto& vector : vectors) {
    std::cout << status_record_step_test_support::run(vector) << '\n';
  }
  return 0;
}
