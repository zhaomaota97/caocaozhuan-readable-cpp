#include "support/fixed_receiver_wrappers_fixture.hpp"

#include <iostream>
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
    case 0x0042B5CDU:
      return "method=0047f9b6:object=004ae4a8;"
             "method=0047f9b6:object=004aab80;"
             "method=0047f9b6:object=004aeb38;";
    case 0x0042B57DU:
      return "method=0047f9b6:object=004af478;"
             "method=0047f9b6:object=004a1110;"
             "method=0047f9b6:object=004aab68;"
             "method=0047f9b6:object=004af4a8;"
             "method=0047f9b6:object=004ae4c8;"
             "method=0047f9b6:object=004af490;"
             "method=0047f9b6:object=004aeb50;"
             "method=0047f9b6:object=004ae4a8;"
             "method=0047f9b6:object=004aab80;"
             "method=0047f9b6:object=004aeb38;";
    default:
      return nullptr;
  }
}

}  // namespace

int main() {
  using namespace fixed_receiver_wrappers_test_support;
  caocao::native::reset_fixed_receiver_wrapper_dependencies();
  if (caocao::native::fixed_receiver_wrapper_dependencies().invoke_42b5f0 !=
      &caocao::native::destroy_game_runtime_42b5f0) {
    return 9;
  }
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/fixed_receiver_wrappers.tsv");
  if (vectors.size() != 45U) return 10;
  for (const auto& vector : vectors) {
    std::string event;
    if (vector.operation == 0x0042B7C6U) {
      event =
          "call=00476870;call=00476882;"
          "method=00474652:object=004b69b0;"
          "method=00474619:object=004b69b8;"
          "call=0042c600;call=0041e68f;"
          "call=0041f862:first=00000002:second=00000000:"
          "third=00000000:fourth=00000000:fifth=00000000;"
          "call=00431290:argument=" +
          hex32(vector.callee_result & 0xFFU) +
          ";call=0042b5f0:argument=00000000;";
    } else if (vector.operation == 0x0042B5F0U) {
      event =
          "method=00475e67:object=004b6a98:value=00000000;"
          "method=00476176:object=004b6bc0:value=00000000;"
          "call=004759bc:argument=00000000;"
          "method=0041a0c0:object=00496f38;call=0041e5c2;"
          "call=0040b922;";
      if (vector.callee_result != 0U) event += "call=004764b8;";
      event +=
          "method=00419fe2:object=00496f38;call=0047b4f7;"
          "call=004607ff;method=00474619:object=004b69b8;"
          "method=0047443f:object=004b69b8;"
          "method=00474652:object=004b69b0;"
          "call=0041f80d:window=60000000;";
      if (vector.callee_result != 0U) event += "call=0042b6b2;";
      event += expected_event(0x0042B57DU);
      event +=
          "call=kill-timer:window=60000000:id=000003e7;"
          "call=0047d107;call=destroy-window:window=60000000;"
          "call=00481630:argument=00000000;";
    } else if (vector.operation == 0x0042B540U) {
      event = "call=00474bd7:format=0048c778:argument=" +
          hex32(vector.callee_result) + ";call=0041e68f;" +
          expected_event(0x0042B57DU) +
          "method=00480538:object=004bcbc4:first=00000000:"
          "second=00000001;call=0047d107;"
          "call=0047f304:argument=00000000;";
    } else {
      const auto* expected = expected_event(vector.operation);
      if (expected == nullptr) return 11;
      event = expected;
    }
    const auto expected = "name=" + vector.name + " result=" +
        hex32(vector.callee_result) + " events=" + event;
    const auto observed = run(vector);
    if (observed != expected) {
      std::cerr << "expected: " << expected << '\n';
      std::cerr << "observed: " << observed << '\n';
      return 12;
    }
  }
  return 0;
}
