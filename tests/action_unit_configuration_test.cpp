#include <action_unit_configuration_fixture.hpp>

#include <iostream>
#include <string>

namespace {

using action_unit_configuration_test_support::hex32;

std::string expected(const action_unit_configuration_test_support::Vector& v) {
  using namespace action_unit_configuration_test_support;
  std::string result;
  const auto first = v.first_found != 0U ? kFirstRecord : kFailure;
  result += "find=" + hex32(v.identity) + ':' + hex32(first) + ';';
  if (v.function == "configure") {
    if (v.first_found == 0U) return result + "result=ffffffff;";
    const auto x = static_cast<std::uint8_t>(v.x);
    const auto y = static_cast<std::uint8_t>(v.y);
    if (x >= static_cast<std::uint8_t>(v.map_width) ||
        y >= static_cast<std::uint8_t>(v.map_height)) {
      return result + "result=ffffffff;";
    }
    result += "clear=" + hex32(kFirstRecord) + ":00000080;";
    result += "position=" + hex32(kFirstRecord) + ':' + hex32(x) + ':' +
        hex32(y) + ';';
    return result + "result=00000001;";
  }
  if (v.function == "copy") {
    if (v.first_found == 0U) return result + "result=ffffffff;";
    const auto second =
        v.second_found != 0U ? kSecondRecord : kFailure;
    result += "find=" + hex32(v.second_identity) + ':' + hex32(second) + ';';
    if (v.second_found == 0U) return result + "result=ffffffff;";
    result += "clear=" + hex32(kFirstRecord) + ":00000080;";
    result += "read=" + hex32(kSecondRecord) + ';';
    result += "store=" + hex32(kFirstRecord) + ':' +
        hex32(static_cast<std::uint8_t>(v.byte_value)) + ';';
    return result + "result=00000001;";
  }
  if (v.first_found == 0U) return result + "result=ffffffff;";
  result += "set=" + hex32(kFirstRecord) + ":00000080;";
  result += "reset=" + hex32(kFirstRecord) + ':' + hex32(v.first) + ':' +
      hex32(v.second) + ';';
  result += "clear=" + hex32(kFirstRecord) + ":00000080;";
  return result + "result=00000001;";
}

}  // namespace

int main() {
  using namespace action_unit_configuration_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_configuration.tsv");
  if (vectors.size() != 13U) return 1;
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
