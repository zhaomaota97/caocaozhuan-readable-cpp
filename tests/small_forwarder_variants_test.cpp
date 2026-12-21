#include "support/small_forwarder_variants_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;

std::string expected_output(
    const small_forwarder_variants_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  const auto first = hex32(vector.argument0);
  const auto second = hex32(vector.argument1);
  const auto third = hex32(vector.argument2);
  std::uint32_t result = vector.callee_result;
  std::string extra;
  std::string event;
  switch (vector.operation) {
    case 0x0040E2F0U:
      event = "end-dialog:window=" + first +
          ":result=000000ff;";
      break;
    case 0x00472E70U:
      event = "end-dialog:window=" + first +
          ":result=00000000;";
      break;
    case 0x00419167U:
      event = "method=00419102:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0041921FU:
      event = "method=004191af:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0041927DU:
      event = "method=0041923c:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0045B910U:
      event = "method=00410077:object=" + receiver +
          ":mode=00000003:arguments=" + first + "/" + second + "/" +
          third + ":bytes=0000000c;";
      break;
    case 0x00418174U:
      result = vector.callee_result == 0U ? 0U : 1U;
      event = "method=004100a1:object=" + receiver + ";";
      break;
    case 0x00418545U:
      result = 0U;
      event = "method=00410077:object=" + receiver +
          ":mode=00000000:arguments=" + first +
          "/00000000/00000000:bytes=00000004;"
          "method=004100a1:object=" + receiver + ";";
      break;
    case 0x00419301U:
      event = "method=004192c5:object=" + receiver +
          ";delete-file:path=delete-" + first + ".tmp;";
      break;
    case 0x004193A5U:
      result = vector.memory_value == 0U || vector.callee_result == 0xFFFFFFFFU
          ? 0U
          : vector.callee_result;
      if (vector.memory_value != 0U) {
        event = "get-file-size:handle=" + hex32(vector.memory_value) + ";";
      }
      break;
    case 0x0040BED8U:
      event = "call=0040bef7:object=" + hex32(vector.memory_value) +
          ":first=" + first + ":second=" +
          hex32(vector.argument1 & 0xFFU) + ":third=" +
          hex32(vector.argument2 & 0xFFU) + ";";
      break;
    case 0x0045418FU:
      event = "method=004541a9:object=" + receiver +
          ":first=00000000:second=000000ff;";
      break;
    case 0x00442AE4U:
      event = "call=00435900:object=" +
          hex32(vector.receiver + 6U) + ":second=000000ff;";
      break;
    case 0x00472E50U:
      result = 1U;
      extra = " store=004871f0 memory=004871f0";
      event = "method=00472e90;";
      break;
    case 0x004730D0U:
      result = 1U;
      extra = " store=00487400 memory=00487400";
      event = "method=00472f50;";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + event;
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/small_forwarder_variants.tsv");
  if (vectors.size() != 45U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
