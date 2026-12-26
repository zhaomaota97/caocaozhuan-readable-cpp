#include "support/action_value_display_fixture.hpp"

#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

std::array<std::uint32_t, 4> captured_title_arguments{};

void __cdecl capture_title_arguments(
    const std::uint32_t* arguments) noexcept {
  for (std::size_t index = 0; index < captured_title_arguments.size();
       ++index) {
    captured_title_arguments[index] = arguments[index];
  }
}

void __cdecl noop_title_action() noexcept {}

void check_default_title_argument_forwarding() {
  using namespace caocao::native;
  startup_title_scene_dependencies() = {
      &capture_title_arguments, &noop_title_action, &noop_title_action,
      nullptr, nullptr, nullptr, &noop_title_action};
  auto& hooks = action_value_display_dependencies();

  const auto format = static_cast<std::uint32_t>(0x0048B150U);
  const auto argument = static_cast<std::uint32_t>(0x004B1234U);
  const auto four_result = hooks.title_action_four(
      3U, reinterpret_cast<const void*>(format),
      reinterpret_cast<const void*>(argument), 0x12U);
  check(four_result == 1U, "four-argument title action result");
  check(captured_title_arguments ==
            std::array<std::uint32_t, 4>{format, argument, 0x12U, 0U},
        "four-argument title action forwards complete format block");

  captured_title_arguments.fill(0U);
  const auto three_result = hooks.title_action_three(
      3U, reinterpret_cast<const void*>(format),
      reinterpret_cast<const void*>(argument));
  check(three_result == 1U, "three-argument title action result");
  check(captured_title_arguments ==
            std::array<std::uint32_t, 4>{format, argument, 0U, 0U},
        "three-argument title action forwards complete format block");

  reset_startup_title_scene_dependencies();
}

}  // namespace

int main() {
  using namespace action_value_display_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_value_display.tsv");
  check(vectors.size() == 15U, "expected fifteen action-value vectors");
  if (vectors.size() != 15U) return 1;

  struct Expected {
    const char* name;
    const char* result;
    const char* state;
  };
  const std::array<Expected, 15> expected = {{
      {"refresh-display", "00000000", "101010101020030201020000"},
      {"set-digit", "00000000", "1010101010200a2a03000000"},
      {"set-digit-selected-out-of-range", "00000000",
       "1010101010200a1e1e000000"},
      {"set-digit-carry", "00000000", "1010101010200a3202000000"},
      {"set-digit-capped", "00000000", "101010101020320303000000"},
      {"secondary-no-carry", "00000000", "1010101010200a0a0aff0000"},
      {"secondary-active-carry", "00000000", "1010101010200a0103340000"},
      {"secondary-lane-wrap", "00000000", "1010101010200affff000000"},
      {"progress-no-rebuild", "0000000b", "1010101010200b0101000000"},
      {"progress-rebuild", "0000000c", "1010101010200c0101000000"},
      {"increment-byte-zero", "00000000", "ab10101010200aabab000000"},
      {"increment-byte-four", "00000000", "10101010c3200ac3c3000000"},
      {"increment-word-five", "00000000", "1010101010200a0000010000"},
      {"increment-byte-six", "00000000", "1010101010fa0afafa000000"},
      {"increment-invalid", "00000000", "1010101010200a5555000000"},
  }};

  std::array<std::string, 15> outputs;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    outputs[index] = run(vectors[index]);
    const auto expected_prefix =
        std::string("name=") + expected[index].name + " result=" +
        expected[index].result + " state=" + expected[index].state + ":";
    check(outputs[index].find(expected_prefix) == 0U,
          "state mismatch for " + std::string(expected[index].name));
  }

  check_default_title_argument_forwarding();

  check(outputs[0].find(
      "events=draw:00000001:00000002:00000000:00000000:00000001:"
      "00000002:00000000:00000001;word:record=00000001;"
      "action:00000001;active:index=00000001:value=00000000;") !=
      std::string::npos, "refresh display order");
  check(outputs[3].find("add:record=00000001:amount=00000001:rebuild=00000001;"
                        "add:record=00000001:amount=00000001:rebuild=00000001;"
                        "action:00000002;") != std::string::npos,
        "digit carry order");
  check(outputs[6].find("render:00000001:00000000;") != std::string::npos &&
        outputs[6].rfind("render:00000001:00000000;") !=
            outputs[6].find("render:00000001:00000000;"),
        "secondary carry renders each step");
  check(outputs[7].size() >= 7U &&
        outputs[7].compare(outputs[7].size() - 7U, 7U, "events=") == 0,
        "full secondary lane stops without rendering");
  check(outputs[8].find(";mode;") == std::string::npos,
        "no-rebuild progress skips mode and title events");
  check(outputs[9].find(
      ";mode;progress:record=00000001:value=00000001:event=0000000b:"
      "00000000:00000000;sound:state=00000001:sound=0000000b:"
      "restart=00000001;title4:00000002:text=00000001:argument=00000001:"
      "value=0000000c;") != std::string::npos,
        "rebuild alert order");
  check(outputs[9].find("item:00000043:00000004:00000006;") !=
        std::string::npos, "all 0x44 item rows are scanned");
  check(outputs[10].find("sum:00000010:00000005:000000ff;") !=
        std::string::npos, "byte increment arguments");
  check(outputs[12].find("sum:00000064:0000002c:000001f4;") !=
        std::string::npos, "score word increment arguments");
  check(outputs[14].size() >= 7U &&
        outputs[14].compare(outputs[14].size() - 7U, 7U, "events=") == 0,
        "invalid increment lane emits no calls");

  if (failures != 0) return 1;
  std::cout << "action value display tests passed\n";
  return 0;
}
