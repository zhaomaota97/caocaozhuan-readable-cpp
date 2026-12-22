#include <dialog_owner_selection_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace dialog_owner_selection_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << format(run(vector)) << '\n';
  }
  return 0;
}
