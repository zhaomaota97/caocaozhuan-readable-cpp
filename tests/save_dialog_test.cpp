#include "support/save_dialog_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace save_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/save_dialog.tsv");
  if (vectors.size() != 16U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (vectors[index].operation == 0x0041C260U) {
      if (actual.find("bytes=") == std::string::npos ||
          actual.find("40664800") == std::string::npos) {
        std::cerr << "constructor bytes mismatch at row " << index + 2U
                  << '\n';
        return 12;
      }
      continue;
    }
    const bool busy = vectors[index].busy != 0U;
    const bool constructed = actual.find(";construct;") != std::string::npos;
    if (constructed == busy) {
      std::cerr << "busy branch mismatch at row " << index + 2U << '\n';
      return 13;
    }
    const char* expected_mode = "open:00000001;";
    if (vectors[index].operation == 0x0041A347U) {
      expected_mode = "open:00000000;";
    }
    if (!busy && actual.find(expected_mode) == std::string::npos) {
      std::cerr << "dialog mode mismatch at row " << index + 2U << '\n';
      return 14;
    }
  }
  return 0;
}
