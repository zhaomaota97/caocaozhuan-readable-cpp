#include <current_class_command_fill_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       current_class_command_fill_test_support::load_vectors(argv[1])) {
    std::cout << current_class_command_fill_test_support::run(vector) << '\n';
  }
  return 0;
}
