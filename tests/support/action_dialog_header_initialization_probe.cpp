#include <action_dialog_header_initialization_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  for (const auto& vector :
       action_dialog_header_initialization_test_support::load_vectors(argv[1])) {
    if (argc == 3 && vector.name != argv[2]) continue;
    std::cout
        << action_dialog_header_initialization_test_support::run(vector)
        << '\n';
  }
  return 0;
}
