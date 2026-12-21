#include "support/resource_bridge_wrappers_fixture.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace {

using resource_bridge_wrappers_test_support::hex32;
using resource_bridge_wrappers_test_support::Vector;

std::string arguments_event(
    std::uint32_t constructor, std::uint32_t receiver,
    const std::array<std::uint32_t, 5>& arguments) {
  return "construct=" + hex32(constructor) + ":object=" + hex32(receiver) +
      ":first=" + hex32(arguments[0]) + ":second=" + hex32(arguments[1]) +
      ":third=" + hex32(arguments[2]) + ":fourth=" + hex32(arguments[3]) +
      ":fifth=" + hex32(arguments[4]) + ";";
}

std::string expected_output(const Vector& vector) {
  std::uint32_t result = vector.callee_result;
  std::string events;
  switch (vector.operation) {
    case 0x0040B088U: {
      const auto value = static_cast<std::int32_t>(vector.receiver_value);
      events = "query:identifier=0000006b:result=" +
          hex32(vector.query_result) + ";";
      if (value < 5) {
        events += "apply:object=" + hex32(vector.receiver) +
            ":value=" +
            hex32(static_cast<std::uint8_t>(vector.query_result)) +
            ":mode=00000000;";
        result = vector.callee_result;
      } else {
        result = vector.receiver;
      }
      break;
    }
    case 0x0040B127U:
      events = arguments_event(0x0040B19EU, vector.receiver, vector.arguments);
      result = vector.receiver;
      break;
    case 0x0040B153U:
      events = arguments_event(0x0040B338U, vector.receiver, vector.arguments);
      result = vector.receiver;
      break;
    case 0x0040B338U: {
      const auto resource_name = hex32(vector.arguments[0]);
      events = "path:resource=" + resource_name + ";load:path=C:/game/" +
          resource_name + ".dll:result=" +
          hex32(vector.receiver_value) + ";construct=0040b19e:object=" +
          hex32(vector.receiver) + ":first=" +
          hex32(vector.receiver_value) + ":second=" +
          hex32(vector.arguments[1]) + ":third=" +
          hex32(vector.arguments[2]) + ":fourth=" +
          hex32(vector.arguments[3]) +
          ":fifth=00000064;free:module=" +
          hex32(vector.receiver_value) + ";";
      result = vector.callee_result;
      break;
    }
    case 0x0040B5D1U:
      events = arguments_event(
          0x0040B153U, 0x00492E0CU,
          {0x0048B1B0U, 0x1FU, 0U, 0U, 0x64U});
      break;
    case 0x0040B61DU:
      events = arguments_event(
          0x0040B153U, 0x00492E10U,
          {0x0048B1BCU, 0x1FU, 1U, 1U, 0x64U});
      break;
    case 0x0040B669U:
      events = arguments_event(
          0x0040B153U, 0x00492E18U,
          {0x0048B1C8U, 0x69U, 1U, 0U, 0x64U});
      break;
    case 0x0040B6B5U:
      events = arguments_event(
          0x0040B153U, 0x00492E14U,
          {0x0048B1D8U, 0x69U, 1U, 1U, 0x64U});
      break;
    case 0x0040B701U:
      events = arguments_event(
          0x0040B153U, 0x00492E1CU,
          {0x0048B1E8U, 4U, 1U, 0x10U, 0x64U});
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace resource_bridge_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/resource_bridge_wrappers.tsv");
  if (vectors.size() != 34U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
