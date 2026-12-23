#include "owner_message_box_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = owner_message_box_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << owner_message_box_test_support::run(vector) << '\n';
  }
  return vectors.empty() ? 1 : 0;
}
