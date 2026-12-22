#include "action_sound_dispatch_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      action_sound_dispatch_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << action_sound_dispatch_test_support::run(vector) << '\n';
  }
  return 0;
}
