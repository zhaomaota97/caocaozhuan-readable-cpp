#include "support/window_dialog_resize_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace window_dialog_resize_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_dialog_resize.tsv");
  if (vectors.size() != 15U) return 10;
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(),
                        [name](const auto& vector) {
                          return vector.name == name;
                        });
  };

  const auto literal = find("text-literal");
  if (literal == vectors.end() ||
      run(*literal).find(
          "format=00000007:6c69746572616c;"
          "set_text=11111111:6c69746572616c:00000001;") ==
          std::string::npos) {
    return 11;
  }
  const auto mixed = find("text-mixed");
  if (mixed == vectors.end() ||
      run(*mixed).find(
          "format=0000001e:756e69743d2d31206e616d653d6775617264733a34323934393637323935;") ==
          std::string::npos) {
    return 12;
  }
  const auto normal = find("resize-normal");
  if (normal == vectors.end()) return 13;
  const auto normal_output = run(*normal);
  if (normal_output.find("create=0c:0000015b:20000000;") ==
          std::string::npos ||
      normal_output.find(
          "set_window_pos=30000100:00000000:00000000:00000000:00000000:00000000:00000005") ==
          std::string::npos ||
      normal_output.find(
          "set_window_pos=50000002:00000000:00000032:0000006c:00000000:00000000:00000005") ==
          std::string::npos ||
      normal_output.find(
          "format_window_text=60000003:00486ec8:") ==
          std::string::npos ||
      normal_output.find("show=30000300:00000005:00000001;") ==
          std::string::npos) {
    return 14;
  }
  const auto requery = find("resize-requery-handles");
  if (requery == vectors.end()) return 15;
  const auto requery_output = run(*requery);
  if (requery_output.find(
          "get_item=00000002:50000001;"
          "get_client_in_parent=50000001:") == std::string::npos ||
      requery_output.find(
          "get_item=00000002:50000002;"
          "set_window_pos=50000002:") == std::string::npos ||
      requery_output.find(
          "get_item=0000059d:60000003;"
          "format_window_text=60000003:00486ec8:") == std::string::npos) {
    return 16;
  }
  const auto wrapped = find("resize-wrapped");
  if (wrapped == vectors.end() ||
      run(*wrapped).find("set_window_pos=70000001:00000000:") ==
          std::string::npos) {
    return 17;
  }
  return 0;
}
