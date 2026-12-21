#include "action_pointer_sound_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         action_pointer_sound_test_support::load_vectors(argv[1])) {
      std::cout << action_pointer_sound_test_support::run(vector) << '\n';
    }
  } catch (const std::exception&) {
    return 1;
  }
  return 0;
}
