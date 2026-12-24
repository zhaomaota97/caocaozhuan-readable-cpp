#pragma once

#include <caocao/native/action_transition_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_transition_dispatch_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kUnitSize = 0x24U;

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t status = 0U;
  std::uint32_t validation = 0U;
  std::uint8_t action_class = 0U;
  std::uint32_t scene_result = 0U;
  std::uint32_t branch_completion = 0U;
  std::string expected_branch;
  std::uint8_t expected_class = 0U;
  std::int32_t expected_parameter = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::array<std::uint8_t, kUnitSize> unit{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint64_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return std::stoull(text, nullptr, 16);
}

inline std::vector<std::string> split(const std::string& text,
                                      char delimiter) {
  std::vector<std::string> result;
  if (text.empty() || text == "-") return result;
  std::size_t start = 0U;
  while (true) {
    const auto end = text.find(delimiter, start);
    result.push_back(text.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 11U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.status = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.validation = static_cast<std::uint32_t>(parse_hex(fields[4]));
    vector.action_class = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.scene_result = static_cast<std::uint32_t>(parse_hex(fields[6]));
    vector.branch_completion =
        static_cast<std::uint32_t>(parse_hex(fields[7]));
    vector.expected_branch = fields[8] == "-" ? std::string() : fields[8];
    vector.expected_class =
        static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.expected_parameter = fields[10] == "-"
                                    ? -1
                                    : static_cast<std::int32_t>(
                                          parse_hex(fields[10]));
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

template <typename T>
inline T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
inline void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline void event(const std::string& text) {
  context().events += text;
  context().events += ';';
}

inline void __fastcall initialize_state(
    void* state, void*, std::uint8_t action, std::uint8_t source) noexcept {
  auto& current = context();
  static_cast<std::uint8_t*>(state)[0U] = action;
  static_cast<std::uint8_t*>(state)[1U] = source;
  store_value<const void*>(state, 0x08U, current.unit.data());
  store_value<std::uint32_t>(state, 0x4ACU, 0U);
  event("init:" + hex8(action) + ':' + hex8(source));
}

inline std::uint8_t __fastcall unit_status(
    const void*, void*) noexcept {
  const auto value = context().vector->status;
  event("unit-status:" + hex8(value));
  return value;
}

inline std::uint32_t __cdecl validate_action(
    std::uint8_t action, std::uint8_t source,
    std::int32_t show_message) noexcept {
  const auto value = context().vector->validation;
  event("validate:" + hex8(action) + ':' + hex8(source) + ':' +
        hex8(static_cast<std::uint32_t>(show_message)) + ':' + hex32(value));
  return value;
}

inline std::uint8_t __cdecl action_class(
    const void*, std::uint8_t action) noexcept {
  (void)action;
  const auto value = context().vector->action_class;
  return value;
}

inline std::uint32_t __fastcall load_scene(
    void*, void*, std::uint32_t request) noexcept {
  const auto value = context().vector->scene_result;
  event("scene:" + hex32(request) + ':' + hex32(value));
  return value;
}

inline void __fastcall terminate_scene(void*, void*) noexcept {
  event("terminate:00492788");
}

inline void __fastcall apply_cost_preview(void* state, void*) noexcept {
  event("apply:" + hex32(load_value<std::uint32_t>(state, 0x4ACU)) + ':' +
        hex32(load_value<std::uint32_t>(state, 0x4B0U)));
}

inline void branch(void* state, const char* name, int parameter = -1) {
  const auto action_class = static_cast<const std::uint8_t*>(state)[0x254U];
  auto text = "branch:" + std::string(name) + ':' + hex8(action_class);
  if (parameter >= 0) text += ':' + hex32(static_cast<std::uint32_t>(parameter));
  event(text);
  store_value<std::uint32_t>(
      state, 0x4ACU, context().vector->branch_completion);
}

inline void __fastcall initialize_candidates(void* state, void*) noexcept {
  branch(state, "candidates");
}

inline void __fastcall initialize_opposing_candidates(
    void* state, void*) noexcept {
  branch(state, "opposing");
}

inline void __fastcall initialize_randomized_candidates(
    void* state, void*, std::int32_t parameter) noexcept {
  branch(state, "probabilistic", parameter);
}

inline void __fastcall initialize_scored_candidates(
    void* state, void*, std::int32_t parameter) noexcept {
  branch(state, "scored", parameter);
}

inline void __fastcall initialize_negative_candidates(
    void* state, void*) noexcept {
  branch(state, "negative");
}

inline void __fastcall initialize_randomized_presentation(
    void* state, void*) noexcept {
  branch(state, "random-presentation");
}

inline void __fastcall initialize_slot_layout(void* state, void*) noexcept {
  branch(state, "slot-layout");
}

inline void __fastcall initialize_selected_display(void* state, void*) noexcept {
  branch(state, "selected-display");
}

inline void __fastcall initialize_transition_state(void* state) noexcept {
  branch(state, "transition");
}

inline void __fastcall initialize_visual_layout(void* state, void*) noexcept {
  branch(state, "visual-layout");
}

inline void __fastcall initialize_random_previews(void* state, void*) noexcept {
  branch(state, "random-previews");
}

inline void __fastcall initialize_random_presentation(
    void* state, void*) noexcept {
  branch(state, "random-presentation");
}

inline void __fastcall initialize_same_side_candidates(
    void* state, void*) noexcept {
  branch(state, "same-side");
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.state.fill(0xA5U);
  current.unit.fill(0U);
  current.events.clear();
  store_value<std::uint32_t>(current.state.data(), 0x4B0U, 0x99999999U);
  store_value<std::uint32_t>(current.state.data(), 0x4ACU, 0x88888888U);

  action_transition_dispatch_dependencies() = {
      &initialize_state,
      &unit_status,
      &validate_action,
      &action_class,
      &load_scene,
      &terminate_scene,
      &apply_cost_preview,
      &initialize_candidates,
      &initialize_opposing_candidates,
      &initialize_randomized_candidates,
      &initialize_scored_candidates,
      &initialize_negative_candidates,
      &initialize_randomized_presentation,
      &initialize_slot_layout,
      &initialize_selected_display,
      &initialize_transition_state,
      &initialize_visual_layout,
      &initialize_random_previews,
      &initialize_random_presentation,
      &initialize_same_side_candidates,
  };
  const auto result = dispatch_action_transition(
      current.state.data(), nullptr, vector.action, vector.source);
  reset_action_transition_dispatch_dependencies();

  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += hex32(result);
  output += " events=";
  output += current.events;
  output += " selected-class=";
  output += hex8(current.state[0x254U]);
  output += " scene=";
  output += hex32(load_value<std::uint32_t>(current.state.data(), 0x4B0U));
  output += " completion=";
  output += hex32(load_value<std::uint32_t>(current.state.data(), 0x4ACU));
  return output;
}

} // namespace action_transition_dispatch_test_support
