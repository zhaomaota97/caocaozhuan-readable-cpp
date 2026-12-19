#include "support/action_records_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = action_records_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_records.tsv");
    if (vectors.size() < 60U) {
      std::cerr << "action-record vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = action_records_test_support::run(vector);
      const auto expected = " result=" +
          action_records_test_support::detail::hex8(vector.expected);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "action-record mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
