#include "support/window_client_rectangle_fixture.hpp"

#include <algorithm>

int main() {
  using namespace window_client_rectangle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_client_rectangle.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto normal = find("normal");
  if (normal == vectors.end()) return 10;
  const auto output = run(*normal);
  if (output.find("result=00000001") == std::string::npos ||
      output.find("rect=00000009:00000018:00000289:000001f8") ==
          std::string::npos ||
      output.find("parent:11111111->22222222/") == std::string::npos ||
      output.find("client:11111111:00000000:00000000/") ==
          std::string::npos ||
      output.find("screen:22222222:00000014:00000028/") ==
          std::string::npos ||
      output.find("rect:11111111:00000000:00000000:00000280:000001e0/") ==
          std::string::npos) {
    return 11;
  }
  const auto zero = find("zero-client-result");
  if (zero == vectors.end() ||
      run(*zero).find("result=00000000") == std::string::npos) {
    return 12;
  }
  const auto overflow = find("result-overflow");
  if (overflow == vectors.end() ||
      run(*overflow).find("result=00000000") == std::string::npos) {
    return 13;
  }
  const auto wrap = find("rectangle-wrap");
  if (wrap == vectors.end() ||
      run(*wrap).find(
          "rect=80003ff0:7fffef10:80003fff:7fffef00") ==
          std::string::npos) {
    return 14;
  }
  return 0;
}
