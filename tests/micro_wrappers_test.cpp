#include "support/micro_wrappers_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using micro_wrappers_test_support::hex32;

std::string expected_output(
    const micro_wrappers_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  std::uint32_t result = vector.callee_result;
  std::string event;
  switch (vector.operation) {
    case 0x00425C48U:
      result = 1U;
      event = "method=00425fe0:object=" + receiver + ";";
      break;
    case 0x00417966U:
      event = "method=0040fe1f:object=" + receiver +
          ":first=00000008:second=004865f0;";
      break;
    case 0x00417980U:
      event = "method=0040ff90:object=" + receiver +
          ":first=00000008:second=004865f0;";
      break;
    case 0x0045BCD0U:
      event = "method=0045badb;value=" + hex32(vector.field_value) + ";";
      break;
    case 0x004758B0U:
      event = "end-dialog:window=" + hex32(vector.field_value) +
          ":result=00000002;";
      break;
    case 0x0046A693U:
      event = "register:object=004b66a8:size=0000010c:flags=00000002:"
              "destructor=0040acbc;";
      break;
    case 0x004745FEU:
      event = "method=004745b1:object=" + receiver +
          ":first=" + hex32(vector.argument0) + ":second=00000001;";
      break;
    case 0x00482CC5U:
      event = "unwind:first=" + hex32(vector.argument0) +
          ":second=" + hex32(vector.argument1) + ";";
      break;
    case 0x0045BCEAU:
      event = "method=0045bab4:object=" + hex32(vector.receiver + 0x24U) +
          ":value=000000ff;";
      break;
    case 0x0047443FU:
      event = "method=004744d4;terminate-cd-audio;";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + event;
}

}  // namespace

int main() {
  using namespace micro_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/micro_wrappers.tsv");
  if (vectors.size() != 30U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
