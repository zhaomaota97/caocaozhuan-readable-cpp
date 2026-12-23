#include <session_dialog_layout_initialization_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      session_dialog_layout_initialization_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout
        << session_dialog_layout_initialization_test_support::run(vector)
        << '\n';
  }
  return 0;
}
