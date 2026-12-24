#include "support/autodll_locale_update_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_locale_update_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 3U) return 3;
  const std::array<std::string, 3> expected = {
      "name=zero trace=acquire:12;update;release:12; result=0",
      "name=pointer trace=acquire:12;update;release:12; result=305419896",
      "name=high trace=acquire:12;update;release:12; result=4294967295",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  return 0;
}
