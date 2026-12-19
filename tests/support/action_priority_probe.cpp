#include "action_priority_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc == 2) {
    for (const auto& vector : action_priority_test_support::load_vectors(argv[1])) {
      std::cout << action_priority_test_support::run(vector) << std::endl;
    }
    return 0;
  }
  std::cerr << "usage: action_priority_probe <vectors.tsv>\n";
  return 1;
}
