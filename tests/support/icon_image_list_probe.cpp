#include "icon_image_list_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2) return 2;
  const auto vectors = icon_image_list_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << icon_image_list_test_support::run(vector) << '\n';
  }
  return 0;
}
