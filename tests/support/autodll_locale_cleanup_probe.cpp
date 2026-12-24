#include "autodll_locale_cleanup_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  const std::string selected = argc == 3 ? argv[2] : std::string();
  for (const auto& vector :
       autodll_locale_cleanup_test_support::load_vectors(argv[1])) {
    if (!selected.empty() && vector.name != selected) continue;
    std::cout << autodll_locale_cleanup_test_support::run(vector) << '\n';
  }
  return 0;
}
