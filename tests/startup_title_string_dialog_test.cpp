#include <support/startup_title_string_dialog_fixture.hpp>

#include <iostream>

int main() {
  const auto vectors = startup_title_string_dialog_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_title_string_dialog.tsv");
  if (vectors.empty()) {
    std::cerr << "no startup title-string dialog vectors\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    if (startup_title_string_dialog_test_support::run(vector).empty()) {
      return 11;
    }
  }
  return 0;
}
