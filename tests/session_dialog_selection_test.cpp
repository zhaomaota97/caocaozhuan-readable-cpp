#include "session_dialog_selection_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = session_dialog_selection_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/session_dialog_selection.tsv");
    if (vectors.empty()) {
      std::cerr << "no session dialog selection vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      std::cout << session_dialog_selection_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
