#include "support/autodll_thread_cleanup_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_thread_cleanup_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=disabled trace= index=-1",
      "name=implicit-current trace=get:4;cleanup:implicit;set:4:null; index=4",
      "name=explicit-current trace=cleanup:explicit;set:9:null; index=9",
      "name=implicit-empty trace=get:2;cleanup:null;set:2:null; index=2",
      "name=disabled-explicit trace= index=-1",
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
