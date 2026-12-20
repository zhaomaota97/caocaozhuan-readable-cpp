#include "support/fixed_dialog_fixture.hpp"

#include <algorithm>

int main() {
  using namespace fixed_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/fixed_dialog.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto normal = find("normal");
  if (normal == vectors.end()) return 10;
  const auto normal_output = run(*normal);
  if (normal_output.find(
          "object=00487410:00000000:00000001:90a0b0c0:10203040:50607080") ==
          std::string::npos ||
      normal_output.find(
          "instance=40000000 template=00000153 parent=11111111 procedure=0046d0f8;") ==
          std::string::npos) {
    return 11;
  }
  const auto zero = find("zero");
  if (zero == vectors.end() ||
      run(*zero).find(
          "object=00487410:00000000:00000001:00000000:00000000:00000000") ==
          std::string::npos) {
    return 12;
  }
  const auto maximum = find("maximum");
  if (maximum == vectors.end() ||
      run(*maximum).find(
          "object=00487410:00000000:00000001:ffffffff:ffffffff:ffffffff") ==
          std::string::npos) {
    return 13;
  }
  const auto main_window = find("main-window-normal");
  if (main_window == vectors.end() ||
      run(*main_window).find(
          "instance=40000000 template=00000153 parent=60000000 "
          "procedure=0046d0f8;") == std::string::npos) {
    return 14;
  }
  return 0;
}
