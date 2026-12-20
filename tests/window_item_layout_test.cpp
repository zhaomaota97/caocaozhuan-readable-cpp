#include "support/window_item_layout_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace window_item_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_item_layout.tsv");
  if (vectors.size() != 27U) return 10;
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
  const auto activation = find("activation-visible");
  if (activation == vectors.end() ||
      run(*activation).find("state=deadbeef") == std::string::npos) {
    return 16;
  }
  const auto activation_hidden = find("activation-hidden");
  if (activation_hidden == vectors.end() ||
      run(*activation_hidden).find("state=a5a5a5a5") == std::string::npos) {
    return 17;
  }
  const auto populate = find("populate-basic");
  if (populate == vectors.end() ||
      run(*populate).find(
          "dlg_item=00000415:11111111;install_tracker=22222222;"
          "record_byte=004a1172:00000078;"
          "global_u32=00492e14:89abcdef;"
          "move_image=89abcdef:00000078;"
          "populate=004a1172:11111111:00000002:0000005a:0000009f;") ==
          std::string::npos) {
    return 18;
  }
  const auto negative_index = find("populate-negative-index");
  if (negative_index == vectors.end() ||
      run(*negative_index).find("populate=004a1127:33333333:ffffffff:"
                                "00000000:000000ff;") == std::string::npos) {
    return 19;
  }
  const auto wrap_index = find("populate-wrap-index");
  if (wrap_index == vectors.end() ||
      run(*wrap_index).find("record_byte=804a1140:000000a5;") ==
          std::string::npos ||
      run(*wrap_index).find("populate=804a1140:55555555:80000000:"
                            "00000011:00000022;") == std::string::npos) {
    return 20;
  }
  return 0;
}
