#include <action_unit_selection_commit_fixture.hpp>

#include <iostream>
#include <string>

namespace {

using action_unit_selection_commit_test_support::hex32;

std::string expected(
    const action_unit_selection_commit_test_support::Vector& v) {
  using namespace action_unit_selection_commit_test_support;
  const auto found = v.found != 0U ? kRecord : kFailure;
  std::string result = "find=" + hex32(v.identity) + ':' + hex32(found) + ';';
  if (v.found == 0U) return result + "result=ffffffff;";
  if (static_cast<std::uint8_t>(v.selector) >= 7U) {
    return result + "result=ffffffff;";
  }
  result += "record-clear=" + hex32(v.identity) + ';';
  if (v.record_clear != 0U) return result + "result=ffffffff;";
  result += "clear=" + hex32(kRecord) + ":00000080;";
  result += "store=" + hex32(kRecord) + ':' +
      hex32(static_cast<std::uint8_t>(v.mode_value)) + ';';
  switch (static_cast<std::uint8_t>(v.selector)) {
    case 3:
    case 5:
      result += "copy=" + hex32(kReceiver) + ':' + hex32(v.identity) + ':' +
          hex32(v.configuration_identity) + ';';
      break;
    case 4:
    case 6:
      result += "position=" + hex32(kReceiver) + ':' + hex32(v.identity) +
          ':' + hex32(v.x & 0xFFU) + ':' + hex32(v.y & 0xFFU) + ';';
      break;
    default:
      break;
  }
  return result + "result=00000001;";
}

}  // namespace

int main() {
  using namespace action_unit_selection_commit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_selection_commit.tsv");
  if (vectors.size() != 10U) return 1;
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
