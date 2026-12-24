#include "support/autodll_hook_worker_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_hook_worker_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=disabled trace= hook=0",
      "name=hook-failure trace=thread-id;hook:2:4400:305419896:4660; hook=0",
      "name=thread-failure trace=thread-id;hook:2:4400:305419896:4660;"
      "thread:null:0:4480:null:0:null; hook=4369",
      "name=success trace=thread-id;hook:2:4400:2309737967:4660;"
      "thread:null:0:4480:null:0:null;close:8738; hook=4369",
      "name=disabled-null trace= hook=0",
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
