#include <configuration_window_procedure_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace configuration_window_procedure_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << run(vector) << '\n';
    std::cout.flush();
  }
  return 0;
}
