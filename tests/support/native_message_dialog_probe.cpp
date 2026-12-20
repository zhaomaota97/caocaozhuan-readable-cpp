#include "native_message_dialog_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         native_message_dialog_test_support::load_vectors(argv[1])) {
      std::cout << native_message_dialog_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
  return 0;
}
