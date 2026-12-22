#include "support/dialog_pause_layout_fixture.hpp"

#include <algorithm>
#include <exception>
#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace dialog_pause_layout_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/dialog_pause_layout.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto standard = run(*find("standard-odd"));
    if (!contains(standard, "ret=00000001") ||
        !contains(standard, "find=004a1b68:00000000;") ||
        !contains(standard, "find=004a1bb0:00000001;") ||
        !contains(standard, "field04=004a1b68") ||
        !contains(standard, "field08=004b2c50") ||
        !contains(standard, "field30=004a1bb0") ||
        !contains(standard, "field34=004b2c74")) {
      std::cerr << "standard vector failed: " << standard << '\n';
      return 1;
    }

    const auto missing = run(*find("first-unit-missing"));
    if (!contains(missing, "ret=00000000") ||
        !contains(missing, "field08=a5a5a5a5") ||
        !contains(missing, "field34=a5a5a5a5") ||
        contains(missing, "mask=")) {
      std::cerr << "missing-unit vector failed: " << missing << '\n';
      return 1;
    }

    const auto wrapped = run(*find("action-index-wrap"));
    if (!contains(wrapped, "ret=00000001") ||
        !contains(wrapped, "field04=004a1b68") ||
        !contains(wrapped, "field30=004a1bb0")) {
      std::cerr << "wrapped-index vector failed: " << wrapped << '\n';
      return 1;
    }

    std::cout << "PASS: " << vectors.size()
              << " dialog pause layout vectors execute\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
