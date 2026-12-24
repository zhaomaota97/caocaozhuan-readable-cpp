#include "item_use_presentation_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  using namespace item_use_presentation_test_support;
  if (argc < 2) return 2;
  const auto vectors = load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    if (argc >= 3 && vector.name != argv[2]) continue;
    std::cout << run(vector) << '\n';
    std::cerr << last_events() << '\n';
  }
  return 0;
}
