#include <status_record_runtime_placement_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      status_record_runtime_placement_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << status_record_runtime_placement_test_support::run(vector)
              << std::endl;
  }
  return 0;
}
