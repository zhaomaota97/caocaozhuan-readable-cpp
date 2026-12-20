#include "support/exit_confirmation_fixture.hpp"

#include <algorithm>

int main() {
  using namespace exit_confirmation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/exit_confirmation.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto yes = find("confirm-yes");
  if (yes == vectors.end()) return 10;
  const auto yes_output = run(*yes);
  if (yes_output.find("result=00000001") == std::string::npos ||
      yes_output.find(
          "object=00487410:00000000:00000001:90a0b0c0:10203040:50607080") ==
          std::string::npos ||
      yes_output.find("template=00000154 parent=11111111") ==
          std::string::npos) {
    return 11;
  }
  const auto no = find("confirm-no");
  if (no == vectors.end() ||
      run(*no).find("result=00000000") == std::string::npos) {
    return 12;
  }
  const auto fallback = find("null-text-fallback");
  if (fallback == vectors.end() ||
      run(*fallback).find(
          "object=00487410:00000000:00000001:00000009:00000007:0048e848") ==
          std::string::npos) {
    return 13;
  }
  const auto forward = find("forward-game-window");
  if (forward == vectors.end() ||
      run(*forward).find("parent=40000000") == std::string::npos) {
    return 14;
  }
  return 0;
}
