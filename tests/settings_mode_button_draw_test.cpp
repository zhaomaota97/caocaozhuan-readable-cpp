#include <settings_mode_button_draw_fixture.hpp>

#include <iostream>
#include <string>

namespace {

std::string expected(const settings_mode_button_draw_test_support::Vector& v) {
  using settings_mode_button_draw_test_support::hex32;
  std::string result = "control-id=" + hex32(v.control_id) + ';';
  result += "draw=dc=" + hex32(v.device_context) +
      ":control=" + hex32(v.control) + ":mode=00000001:parameters=";

  std::uint32_t image_index = 0;
  switch (v.control_id) {
    case 0x0507: image_index = 0; break;
    case 0x0508: image_index = 1; break;
    case 0x0509: image_index = 2; break;
    case 0x050B: image_index = 3; break;
    case 2:
      return result + "null:rectangle=00000000;";
    default:
      return "control-id=" + hex32(v.control_id) + ';';
  }
  return result + hex32(v.image_list) + ':' + hex32(image_index) +
      ":rectangle=00000000;";
}

}  // namespace

int main() {
  using namespace settings_mode_button_draw_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_mode_button_draw.tsv");
  if (vectors.size() != 5U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    const auto want = expected(vectors[index]);
    if (actual == want) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n'
              << "expected: " << want << '\n'
              << "actual:   " << actual << '\n';
    return 2;
  }
  return 0;
}
