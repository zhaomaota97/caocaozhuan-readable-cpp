#include "item_use_commit_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         item_use_commit_test_support::load_vectors(argv[1])) {
      std::cout << item_use_commit_test_support::run(vector) << '\n';
      std::cerr << item_use_commit_test_support::context().events << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
