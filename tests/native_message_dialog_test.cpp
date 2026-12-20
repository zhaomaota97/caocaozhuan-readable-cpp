#include "support/native_message_dialog_fixture.hpp"

#include <algorithm>

int main() {
  using namespace native_message_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/native_message_dialog.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };

  const auto literal = find("error-literal");
  if (literal == vectors.end()) return 10;
  const auto literal_output = run(*literal);
  if (literal_output.find("result=00000000") == std::string::npos ||
      literal_output.find("format=00000007:6c69746572616c;") ==
          std::string::npos ||
      literal_output.find(
          "box=12345678:6c69746572616c:"
          "c8fdb9fad6beb2dcb2d9b4ab20d6b4d0d0b4edcef3:00002030;") ==
          std::string::npos) {
    return 11;
  }

  const auto string = find("error-string");
  if (string == vectors.end()) return 12;
  const auto string_output = run(*string);
  if (string_output.find(
          "format=00000016:6c6f6164206661696c65643a2073746167652e646174;") ==
      std::string::npos) {
    return 12;
  }

  const auto yes = find("confirm-yes");
  if (yes == vectors.end()) return 13;
  const auto yes_output = run(*yes);
  if (yes_output.find("result=00000001") == std::string::npos ||
      yes_output.find(":00002035;") == std::string::npos) {
    return 14;
  }

  const auto no = find("confirm-no");
  if (no == vectors.end() ||
      run(*no).find("result=00000000") == std::string::npos) {
    return 15;
  }

  const auto mixed = find("error-mixed");
  if (mixed == vectors.end() ||
      run(*mixed).find(
          "format=00000020:756e69743d37206e616d653d6775617264732068703d34323934393637323935;") ==
          std::string::npos) {
    return 16;
  }
  return 0;
}
