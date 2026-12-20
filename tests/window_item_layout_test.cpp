#include "support/window_item_layout_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace window_item_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_item_layout.tsv");
  if (vectors.size() != 20U) return 10;
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(),
                        [name](const auto& vector) {
                          return vector.name == name;
                        });
  };
  const auto move = find("move-negative");
  if (move == vectors.end() ||
      run(*move).find("state=fffffff6:7fffffff") == std::string::npos) {
    return 11;
  }
  const auto invalid = find("measure-invalid");
  if (invalid == vectors.end() ||
      run(*invalid).find("size=00000000:00000000") == std::string::npos) {
    return 12;
  }
  const auto low_byte = find("resource-low-byte");
  if (low_byte == vectors.end() ||
      run(*low_byte).find("result=00000078") == std::string::npos) {
    return 13;
  }
  const auto align = find("align-mode-5");
  if (align == vectors.end() ||
      run(*align).find("rect=00000000:00000000:00000050:00000064") ==
          std::string::npos) {
    return 14;
  }
  const auto zero_quotient = find("align-zero-quotient");
  if (zero_quotient == vectors.end() ||
      run(*zero_quotient).find("rect=ffffffd8:00000000:0000000a:00000064") ==
          std::string::npos) {
    return 15;
  }
  return 0;
}
