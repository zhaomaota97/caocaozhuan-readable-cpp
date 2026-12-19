#include <caocao/native/action_cost.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct State {
  std::string name;
  std::uint32_t action_index = 3;
  std::uint32_t action_class = 0;
  std::uint32_t action = 0;
  std::uint8_t class_value = 0;
  std::uint32_t marker = 0;
  std::ostringstream events;
};

State* active = nullptr;

std::uint32_t __fastcall class_entry(const void*, void*) noexcept {
  active->events << "class:" << active->action_class << ':';
  return active->action_class;
}

std::uint8_t __fastcall class_byte_entry(
    const void*, void*, std::uint32_t index) noexcept {
  active->events << "byte:" << (index & 0xFFU) << ':';
  return active->class_value;
}

std::uint32_t __fastcall marker_entry(
    void*, void*, std::int32_t marker) noexcept {
  active->events << "marker:" << (marker & 0xFF) << ':';
  return active->marker;
}

void install(State& state) {
  active = &state;
  reset_action_cost_dependencies();
  auto& hooks = action_cost_dependencies();
  hooks.action_class = &class_entry;
  hooks.class_byte = &class_byte_entry;
  hooks.marker_present = &marker_entry;
}

std::uint8_t run(State& state) {
  install(state);
  std::array<std::uint8_t, 16> object{};
  object[0] = static_cast<std::uint8_t>(state.action_index);
  object[1] = static_cast<std::uint8_t>(state.action_index >> 8);
  object[2] = static_cast<std::uint8_t>(state.action_index >> 16);
  object[3] = static_cast<std::uint8_t>(state.action_index >> 24);
  return action_movement_cost_43f7cf(object.data(), nullptr, state.action);
}

State make_state(const std::string& name) {
  State state;
  state.name = name;
  if (name == "zero") {
    state.class_value = 0;
  } else if (name == "five") {
    state.class_value = 5;
    state.action = 0x105;
  } else if (name == "unavailable") {
    state.class_value = 0xFF;
  } else if (name == "unavailable_marker") {
    state.class_value = 0xFF; state.marker = 1;
  } else if (name == "marker") {
    state.class_value = 5; state.marker = 1;
  } else if (name == "class26") {
    state.action_class = 26; state.class_value = 9;
  } else if (name == "class27") {
    state.action_class = 27; state.class_value = 9;
  } else if (name == "class_high") {
    state.action_class = 0x100; state.class_value = 7;
  }
  return state;
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

bool test_values() {
  auto zero = make_state("zero");
  if (!expect(run(zero) == 0U, "zero")) return false;
  auto five = make_state("five");
  if (!expect(run(five) == 5U, "five")) return false;
  auto unavailable = make_state("unavailable");
  if (!expect(run(unavailable) == 0xFFU, "unavailable")) return false;
  auto marker = make_state("marker");
  if (!expect(run(marker) == 1U, "marker")) return false;
  auto class_high = make_state("class_high");
  if (!expect(run(class_high) == 7U, "class high")) return false;
  return true;
}

void print_probe_row(State& state) {
  const auto result = run(state);
  std::cout << "name=" << state.name << " result=" << std::hex
            << std::setw(8) << std::setfill('0')
            << static_cast<unsigned>(result) << std::dec
            << " events=" << state.events.str() << std::endl;
}

int run_probe() {
  for (const char* name : {"zero", "five", "unavailable",
                           "unavailable_marker", "marker", "class26",
                           "class27", "class_high"}) {
    auto state = make_state(name);
    print_probe_row(state);
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") return run_probe();
  const bool passed = test_values();
  reset_action_cost_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
