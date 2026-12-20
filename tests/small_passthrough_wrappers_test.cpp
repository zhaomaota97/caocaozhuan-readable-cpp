#include "support/small_passthrough_wrappers_fixture.hpp"

#include <string>

namespace {

std::string expected_event(
    const small_passthrough_wrappers_test_support::Vector& vector) {
  using small_passthrough_wrappers_test_support::hex32;
  const auto receiver = hex32(vector.receiver_or_argument);
  switch (vector.operation) {
    case 0x0041590DU:
      return "call=00033359;";
    case 0x00476870U:
      return "call=0007650f:argument=004b7514;";
    case 0x00476882U:
      return "call=00076612:argument=004b7518;";
    case 0x00481630U:
      return "call=00081670:code=" + receiver +
          ":second=00000000:third=00000000;";
    case 0x00481650U:
      return "call=00081670:code=" + receiver +
          ":second=00000001:third=00000000;";
    case 0x0040DF90U:
      return "method=0000e460:object=" + receiver + ";";
    case 0x00418A10U:
      return "method=00018b40:object=" + receiver + ";";
    case 0x00472660U:
      return "method=00075790:object=" + receiver + ";";
    case 0x00472680U:
      return "method=000726a0:object=" + receiver + ";";
    case 0x004743CEU:
      return "method=0007443f:object=" + receiver + ";";
    case 0x00474619U:
      return "method=000744d4:object=" + receiver + ";";
    default:
      return {};
  }
}

}  // namespace

int main() {
  using namespace small_passthrough_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/small_passthrough_wrappers.tsv");
  if (vectors.size() != 33U) return 10;
  for (const auto& vector : vectors) {
    const auto event = expected_event(vector);
    if (event.empty()) return 11;
    const auto result = vector.operation == 0x0041590DU
                            ? 1U
                            : vector.callee_result;
    const auto expected = "name=" + vector.name + " result=" +
        hex32(result) + " events=" + event;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
