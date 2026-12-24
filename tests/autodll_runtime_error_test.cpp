#include "support/autodll_runtime_error_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_runtime_error_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 4U) return 3;
  const std::array<std::string, 4> expected = {
      "name=shutdown-one trace=banner;message:42;exit:255;",
      "name=diagnostic-one trace=banner;message:4294967295;exit:255;",
      "name=disabled trace=message:305419896;exit:255;",
      "name=other-mode trace=message:0;exit:255;",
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
