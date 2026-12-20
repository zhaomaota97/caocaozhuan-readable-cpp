#include "support/fixed_receiver_wrappers_fixture.hpp"

#include <string>

namespace {

const char* expected_event(std::uint32_t operation) {
  switch (operation) {
    case 0x004109BFU:
      return "method=00418a30:object=00492f90;";
    case 0x004109E0U:
      return "method=00418a10:object=00492f90;";
    case 0x00449A9FU:
      return "method=0044f8a0:object=004b3d08;";
    case 0x00449C9FU:
      return "method=0044a2fc:object=004b3d08;";
    case 0x0045E66AU:
      return "method=0045f6b0:object=004b5e98;";
    case 0x0045E68BU:
      return "method=0045f720:object=004b5e98;";
    case 0x00474380U:
      return "method=004743ce:object=004b69b8;";
    case 0x004743BFU:
      return "method=0047463f:object=004b69b0;";
    case 0x00479155U:
      return "method=0040e1f0:object=004b6cc8;";
    case 0x0042B7B7U:
      return "call=0042b5f0:argument=00000001;";
    default:
      return nullptr;
  }
}

}  // namespace

int main() {
  using namespace fixed_receiver_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/fixed_receiver_wrappers.tsv");
  if (vectors.size() != 30U) return 10;
  for (const auto& vector : vectors) {
    const auto* event = expected_event(vector.operation);
    if (event == nullptr) return 11;
    const auto expected = "name=" + vector.name + " result=" +
        hex32(vector.callee_result) + " events=" + event;
    const auto observed = run(vector);
    if (observed != expected) return 12;
  }
  return 0;
}
