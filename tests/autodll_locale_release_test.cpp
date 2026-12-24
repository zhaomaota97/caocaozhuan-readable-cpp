#include "support/autodll_locale_release_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       autodll_locale_release_test_support::load_vectors(argv[1])) {
    std::cout << autodll_locale_release_test_support::run(vector) << '\n';
  }
  return 0;
}
