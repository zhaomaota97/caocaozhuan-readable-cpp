#include <caocao/native/action_record_state.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

enum class Operation {
  special_class,
  discard_special,
  invalidate_state,
  direction_state,
};

struct Vector {
  std::string name;
  Operation operation = Operation::special_class;
  std::uint32_t action_index = 3;
  std::uint8_t class_value = 0;
  bool marker_present = false;
  std::uint8_t marker_value = 0;
  std::uint8_t record_state = 0;
  std::uint8_t direction_index = 0;
  std::int32_t enabled = 0;
};

struct State {
  std::uint8_t class_value = 0;
  bool marker_present = false;
  std::uint8_t marker_value = 0;
  std::uint8_t record_state = 0;
  std::ostringstream events;
};

struct Result {
  std::uint32_t value = 0;
  std::array<std::uint8_t, 64> object{};
  std::string events;
  std::uint8_t record_state = 0;
};

State* active = nullptr;

std::uint8_t __fastcall class_entry(const void*, void*) noexcept {
  active->events << "class:" << static_cast<unsigned>(active->class_value)
                 << ':';
  return active->class_value;
}

std::uint32_t __fastcall marker_present_entry(
    void*, void*, std::int32_t marker) noexcept {
  active->events << "present:" << (marker & 0xFF) << ':';
  return active->marker_present ? 1U : 0U;
}

std::uint8_t __fastcall marker_value_entry(
    void*, void*, std::int32_t marker) noexcept {
  active->events << "value:" << (marker & 0xFF) << ':';
  return active->marker_value;
}

std::uint8_t __fastcall record_state_entry(const void*, void*) noexcept {
  active->events << "read:" << static_cast<unsigned>(active->record_state)
                 << ':';
  return active->record_state;
}

void __fastcall store_state_entry(
    void*, void*, std::uint32_t value) noexcept {
  active->events << "store:" << (value & 0xFFU) << ':';
  active->record_state = static_cast<std::uint8_t>(value);
}

std::uint8_t __fastcall special_entry(
    const void* record, void*) noexcept {
  active->events << "special:";
  return action_record_special_class_407818(record, nullptr);
}

void install(State& state) {
  active = &state;
  reset_action_record_state_dependencies();
  auto& hooks = action_record_state_dependencies();
  hooks.record_class = &class_entry;
  hooks.marker_present = &marker_present_entry;
  hooks.marker_value = &marker_value_entry;
  hooks.record_state = &record_state_entry;
  hooks.store_state = &store_state_entry;
  hooks.special_class = &special_entry;
}

std::array<std::uint8_t, 64> make_object(const Vector& vector) {
  std::array<std::uint8_t, 64> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
  }
  object[0] = static_cast<std::uint8_t>(vector.action_index);
  object[1] = static_cast<std::uint8_t>(vector.action_index >> 8);
  object[2] = static_cast<std::uint8_t>(vector.action_index >> 16);
  object[3] = static_cast<std::uint8_t>(vector.action_index >> 24);
  if (vector.operation == Operation::direction_state) {
    object[0x18U + vector.direction_index] = vector.record_state;
  }
  return object;
}

Result execute(const Vector& vector) {
  State state;
  state.class_value = vector.class_value;
  state.marker_present = vector.marker_present;
  state.marker_value = vector.marker_value;
  state.record_state = vector.record_state;
  install(state);

  auto object = make_object(vector);
  Result result;
  switch (vector.operation) {
    case Operation::special_class:
      result.value = action_record_special_class_407818(
          object.data(), nullptr);
      break;
    case Operation::discard_special:
      action_record_special_class_discarded_43f917(
          reinterpret_cast<const std::uint32_t*>(object.data()));
      break;
    case Operation::invalidate_state:
      result.value = action_record_state_or_invalidate_43f935(
          reinterpret_cast<const std::uint32_t*>(object.data()));
      break;
    case Operation::direction_state:
      action_set_direction_state_43f98e(
          object.data(), nullptr, vector.direction_index, vector.enabled);
      break;
  }
  result.object = object;
  result.events = state.events.str();
  result.record_state = state.record_state;
  reset_action_record_state_dependencies();
  active = nullptr;
  return result;
}

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string hex_object(const std::array<std::uint8_t, 64>& object) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto value : object) {
    output << std::setw(2) << static_cast<unsigned>(value);
  }
  return output.str();
}

void print_row(const Vector& vector, const Result& result) {
  std::cout << "name=" << vector.name << " result=" << hex8(result.value)
            << " state=" << std::hex << std::setfill('0') << std::setw(2)
            << static_cast<unsigned>(result.record_state) << std::dec
            << " object=" << hex_object(result.object)
            << " events=" << result.events << '\n';
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

bool test_special_class() {
  Vector vector;
  vector.operation = Operation::special_class;
  vector.class_value = 0x10;
  vector.marker_present = true;
  auto result = execute(vector);
  if (!expect(result.value == 1U, "class 10 must return one")) return false;
  if (!expect(result.events == "class:16:", "class 10 event order")) {
    return false;
  }

  vector.class_value = 0x11;
  result = execute(vector);
  if (!expect(result.value == 1U, "class 11 must return one")) return false;

  vector.class_value = 0x2B;
  result = execute(vector);
  if (!expect(result.value == 4U, "class 2B must return four")) return false;

  vector.class_value = 0x12;
  vector.marker_present = false;
  result = execute(vector);
  if (!expect(result.value == 0U, "class fallback without marker")) {
    return false;
  }
  if (!expect(result.events == "class:18:present:43:",
              "marker absence event order")) {
    return false;
  }

  vector.marker_present = true;
  vector.marker_value = 0xA5;
  result = execute(vector);
  if (!expect(result.value == 0xA5U, "marker fallback value")) return false;
  return expect(result.events == "class:18:present:43:value:43:",
                "marker value event order");
}

bool test_discarded_special_class() {
  Vector vector;
  vector.operation = Operation::discard_special;
  vector.class_value = 0x10;
  const auto result = execute(vector);
  return expect(result.value == 0U, "discarded special return") &&
      expect(result.events == "special:class:16:",
             "discarded special call order");
}

bool test_state_invalidation() {
  Vector vector;
  vector.operation = Operation::invalidate_state;

  vector.record_state = 0;
  auto result = execute(vector);
  if (!expect(result.value == 0U && result.record_state == 0U,
              "state zero preserved") ||
      !expect(result.events == "read:0:", "state zero event order")) {
    return false;
  }

  vector.record_state = 0xFF;
  result = execute(vector);
  if (!expect(result.value == 0xFFU && result.record_state == 0xFFU,
              "state FF preserved") ||
      !expect(result.events == "read:255:", "state FF event order")) {
    return false;
  }

  vector.record_state = 1;
  result = execute(vector);
  if (!expect(result.value == 0xFFU && result.record_state == 0xFFU,
              "defined state invalidated") ||
      !expect(result.events == "read:1:store:255:",
              "invalidation event order")) {
    return false;
  }
  return true;
}

bool test_direction_states() {
  Vector vector;
  vector.operation = Operation::direction_state;

  const auto check = [&](std::uint8_t current, std::uint8_t index,
                         std::int32_t enabled, std::uint8_t expected,
                         const char* message) {
    vector.record_state = current;
    vector.direction_index = index;
    vector.enabled = enabled;
    const auto result = execute(vector);
    return expect(result.object[0x18U + index] == expected, message);
  };

  return check(0, 0, 0, 0, "zero disabled") &&
      check(0, 0, 1, 3, "zero enabled") &&
      check(1, 1, 0, 0, "one disabled") &&
      check(2, 2, 1, 3, "two enabled") &&
      check(3, 3, 0, 0, "three disabled") &&
      check(3, 3, 1, 6, "three enabled") &&
      check(4, 4, 0, 3, "above three disabled") &&
      check(0xFF, 4, 1, 6, "FF enabled") &&
      check(5, 5, 0, 3, "five disabled") &&
      check(5, 5, -1, 6, "negative enabled") &&
      check(7, 6, 1, 7, "index above five ignored");
}

std::array<Vector, 21> probe_vectors() {
  return {{
      {"special-10", Operation::special_class, 3, 0x10, true, 0, 0, 0, 0},
      {"special-11", Operation::special_class, 3, 0x11, false, 0, 0, 0, 0},
      {"special-2b", Operation::special_class, 3, 0x2B, false, 0, 0, 0, 0},
      {"special-none", Operation::special_class, 3, 0x12, false, 0, 0, 0, 0},
      {"special-value", Operation::special_class, 3, 0x12, true, 0xA5, 0, 0, 0},
      {"special-ff", Operation::special_class, 3, 0xFF, true, 0x5A, 0, 0, 0},
      {"discard-10", Operation::discard_special, 4, 0x10, false, 0, 0, 0, 0},
      {"discard-2b", Operation::discard_special, 5, 0x2B, false, 0, 0, 0, 0},
      {"discard-marker", Operation::discard_special, 6, 0, true, 0x33, 0, 0, 0},
      {"state-zero", Operation::invalidate_state, 7, 0, false, 0, 0, 0, 0},
      {"state-ff", Operation::invalidate_state, 7, 0, false, 0, 0xFF, 0, 0},
      {"state-one", Operation::invalidate_state, 7, 0, false, 0, 1, 0, 0},
      {"state-fe", Operation::invalidate_state, 7, 0, false, 0, 0xFE, 0, 0},
      {"dir-0-off", Operation::direction_state, 3, 0, false, 0, 0, 0, 0},
      {"dir-0-on", Operation::direction_state, 3, 0, false, 0, 0, 0, 1},
      {"dir-3-off", Operation::direction_state, 3, 0, false, 0, 3, 3, 0},
      {"dir-3-on", Operation::direction_state, 3, 0, false, 0, 3, 3, 1},
      {"dir-4-off", Operation::direction_state, 3, 0, false, 0, 4, 4, 0},
      {"dir-ff-on", Operation::direction_state, 3, 0, false, 0, 0xFF, 5, -1},
      {"dir-alt-byte", Operation::direction_state, 3, 0, false, 0, 0x80,
       static_cast<std::uint8_t>(0x106), 1},
      {"dir-index6", Operation::direction_state, 3, 0, false, 0, 7, 6, 1},
  }};
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    for (const auto& vector : probe_vectors()) {
      print_row(vector, execute(vector));
    }
    return 0;
  }

  const bool passed = test_special_class() &&
      test_discarded_special_class() &&
      test_state_invalidation() &&
      test_direction_states();
  return passed ? 0 : 1;
}
