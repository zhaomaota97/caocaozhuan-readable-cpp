#pragma once

#include <caocao/native/selected_unit_action.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace selected_unit_action_test_support {

struct Vector {
  std::string name;
  std::uint32_t target_result{};
  std::uint8_t visible{};
  std::uint8_t marker_present{};
  std::uint8_t action_class{};
  std::uint8_t variant{};
  std::uint8_t range_check{};
  std::uint8_t source_flags{};
  std::uint8_t source_facing{};
  std::uint8_t source_x{};
  std::uint8_t source_y{};
  std::uint8_t loyalty{};
  std::vector<std::uint8_t> inputs;
  std::uint8_t neighbor_x{};
  std::uint8_t neighbor_y{};
  std::uint8_t occupant{};
  std::uint32_t marker_index{};
  std::uint8_t marker_value{};
  std::uint8_t action_limit{};
  std::uint32_t action_index{};
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::array<std::uint8_t, 0x24> source{};
  std::array<std::uint8_t, 2> candidate{};
  std::size_t input_index{};
};

inline Context& callback_context() {
  static Context value;
  return value;
}

inline std::uint8_t parse_hex(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint8_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_inputs(const std::string& text) {
  std::vector<std::uint8_t> result;
  std::stringstream stream(text);
  std::string token;
  while (std::getline(stream, token, ',')) {
    if (!token.empty()) result.push_back(parse_hex(token));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::array<std::string, 20> fields{};
    std::stringstream stream(line);
    for (auto& field : fields) std::getline(stream, field, '\t');
    result.push_back({
        fields[0], static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]), parse_hex(fields[6]), parse_hex(fields[7]),
        parse_hex(fields[8]), parse_hex(fields[9]), parse_hex(fields[10]),
        parse_hex(fields[11]), parse_inputs(fields[12]), parse_hex(fields[13]),
        parse_hex(fields[14]), parse_hex(fields[15]),
        static_cast<std::uint32_t>(std::stoul(fields[16], nullptr, 16)),
        parse_hex(fields[17]), parse_hex(fields[18]),
        static_cast<std::uint32_t>(std::stoul(fields[19], nullptr, 16)),
    });
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(2, '0');
  result[0] = digits[(value >> 4U) & 0xFU];
  result[1] = digits[value & 0xFU];
  return result;
}

inline std::string hex8(std::uint32_t value) {
  return hex2(value >> 24U) + hex2(value >> 16U) + hex2(value >> 8U) +
         hex2(value);
}

inline void __fastcall callback_refresh_map_state(void*, void*) noexcept {
  callback_context().events += "refresh-map-state;";
}

inline std::int32_t __stdcall callback_visible(void*) noexcept {
  auto& state = callback_context();
  state.events += "visible:" + hex2(state.vector->visible) + ';';
  return state.vector->visible;
}

inline std::uint32_t __fastcall callback_action_index(const void*, void*) noexcept {
  auto& state = callback_context();
  state.events += "action-index:" + hex8(state.vector->action_index) + ';';
  return state.vector->action_index;
}

inline void __cdecl callback_select_identity(std::uint32_t identity) noexcept {
  callback_context().events += "select-identity:" + hex8(identity) + ';';
}

inline std::uint32_t __fastcall callback_target(void*, void*) noexcept {
  auto& state = callback_context();
  state.events += "target:" + hex8(state.vector->target_result) + ';';
  return state.vector->target_result;
}

inline void __fastcall callback_store_identity(void*, void*, std::uint32_t value) noexcept {
  callback_context().events += "store-identity:" + hex8(value) + ';';
}

inline void __fastcall callback_initialize_map(void*, void*) noexcept {
  callback_context().events += "initialize-map;";
}

inline void __fastcall callback_initialize_ui(void*, void*, std::uint8_t x,
                                              std::uint8_t y) noexcept {
  callback_context().events += "initialize-ui:" + hex2(x) + hex2(y) + ';';
}

inline std::uint8_t __fastcall callback_class(const void* record, void*) noexcept {
  auto& state = callback_context();
  const auto value = record == state.source.data() ? state.vector->action_class
                                                   : static_cast<std::uint8_t>(0x21U);
  state.events += "class:" + std::string(record == state.source.data() ? "source" : "occupant") +
                  ':' + hex2(value) + ';';
  return value;
}

inline std::uint8_t __fastcall callback_variant(const void*, void*) noexcept {
  auto& state = callback_context();
  state.events += "variant:" + hex2(state.vector->variant) + ';';
  return state.vector->variant;
}

inline std::uint8_t __cdecl callback_range(std::uint32_t unit_index,
                                           std::uint8_t mode,
                                           std::uint8_t flags) noexcept {
  auto& state = callback_context();
  state.events += "range:" + hex2(unit_index) + ':' + hex2(mode) + ':' +
                  hex2(flags) + ':' + hex2(state.vector->range_check) + ';';
  return state.vector->range_check;
}

inline void __fastcall callback_set_value(void* object, void*, std::uint32_t value) noexcept {
  auto& state = callback_context();
  state.events += "set:" + hex8(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(object))) +
                  ':' + hex8(value) + ';';
}

inline void __fastcall callback_set_action_available(
    void* object, void*, std::uint32_t value) noexcept {
  auto& state = callback_context();
  state.events += "action-available:" +
      hex8(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex8(value) + ';';
}

inline void __fastcall callback_set_loyalty_action_ready(
    void* object, void*, std::uint32_t value) noexcept {
  auto& state = callback_context();
  state.events += "loyalty-ready:" +
      hex8(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex8(value) + ';';
}

inline void __fastcall callback_set_action_command_available(
    void* object, void*, std::uint32_t value) noexcept {
  auto& state = callback_context();
  state.events += "command-ready:" +
      hex8(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex8(value) + ';';
}

inline std::uint32_t __fastcall callback_marker_present(const void*, void*,
                                                        std::int32_t marker) noexcept {
  auto& state = callback_context();
  state.events += "marker-present:" + hex2(marker) + ':' +
                  hex2(state.vector->marker_present) + ';';
  return state.vector->marker_present;
}

inline std::uint8_t* __fastcall callback_copy(std::uint8_t* destination, void*,
                                              const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  callback_context().events += "copy:" + hex2(destination[0]) +
                               hex2(destination[1]) + ';';
  return destination;
}

inline const std::uint8_t* __cdecl callback_neighbor(const std::uint8_t*,
                                                       std::uint32_t direction) noexcept {
  auto& state = callback_context();
  state.candidate = {state.vector->neighbor_x, state.vector->neighbor_y};
  state.events += "neighbor:" + hex2(state.candidate[0]) +
                  hex2(state.candidate[1]) + ':' + hex2(direction) + ';';
  return state.candidate.data();
}

inline std::uint8_t __cdecl callback_occupant(const std::uint8_t* coordinates) noexcept {
  auto& state = callback_context();
  state.events += "occupant:" + hex2(coordinates[0]) + hex2(coordinates[1]) +
                  ':' + hex2(state.vector->occupant) + ';';
  return state.vector->occupant;
}

inline std::uint8_t __cdecl callback_marker_value(std::uint32_t marker_index,
                                                  std::uint8_t class_index) noexcept {
  auto& state = callback_context();
  const auto value = marker_index == state.vector->marker_index
                         ? state.vector->marker_value
                         : static_cast<std::uint8_t>(0U);
  state.events += "marker:" + hex8(marker_index) + ':' + hex2(class_index) +
                  ':' + hex2(value) + ';';
  return value;
}

inline std::uint8_t __cdecl callback_limit(std::uint32_t action_index) noexcept {
  auto& state = callback_context();
  state.events += "limit:" + hex8(action_index) + ':' +
                  hex2(state.vector->action_limit) + ';';
  return state.vector->action_limit;
}

inline std::uint32_t __cdecl callback_loyalty(void*) noexcept {
  auto& state = callback_context();
  state.events += "loyalty:" + hex2(state.vector->loyalty) + ';';
  return state.vector->loyalty;
}

inline std::uint32_t __fastcall callback_mask(const void* source, void*,
                                              std::uint32_t mask) noexcept {
  auto& state = callback_context();
  const auto byte = static_cast<const std::uint8_t*>(source)[0x0D];
  const auto value = (byte & mask) == mask ? 1U : 0U;
  state.events += "mask:" + hex2(mask) + ':' + hex2(byte) + ':' +
                  hex8(value) + ';';
  return value;
}

inline std::uint8_t __cdecl callback_input() noexcept {
  auto& state = callback_context();
  const auto value = state.input_index < state.vector->inputs.size()
                         ? state.vector->inputs[state.input_index++]
                         : static_cast<std::uint8_t>(0xFFU);
  state.events += "input:" + hex2(value) + ';';
  return value;
}

inline std::intptr_t __stdcall callback_post(void*, std::uint32_t message,
                                              std::uintptr_t,
                                              std::intptr_t) noexcept {
  callback_context().events += "post:" + hex8(message) + ';';
  return 0;
}

inline void __fastcall callback_special(void*, void*) noexcept {
  callback_context().events += "special;";
}

inline void __fastcall callback_field(void*, void*) noexcept {
  callback_context().events += "field;";
}

inline void __fastcall callback_text(void*, void*) noexcept {
  callback_context().events += "text;";
}

inline void __fastcall callback_complete(void* unit, void*, std::uint32_t bits) noexcept {
  auto& state = callback_context();
  static_cast<std::uint8_t*>(unit)[0x0D] |= static_cast<std::uint8_t>(bits);
  state.events += "complete:" + hex2(bits) + ';';
}

inline void __fastcall callback_clear(void* unit, void*, std::uint32_t bits) noexcept {
  auto& state = callback_context();
  static_cast<std::uint8_t*>(unit)[0x0D] &=
      static_cast<std::uint8_t>(~bits);
  state.events += "clear:" + hex2(bits) + ';';
}

inline void __fastcall callback_dispatch(void*, void*, const std::uint8_t* coordinates,
                                         std::uint32_t first,
                                         std::uint32_t second) noexcept {
  auto& state = callback_context();
  state.events += "dispatch:" + hex2(coordinates[0]) + hex2(coordinates[1]) +
                  ':' + hex8(first) + ':' + hex8(second) + ';';
}

inline void __fastcall callback_image(void*, void*, std::uint32_t value) noexcept {
  callback_context().events += "image:" + hex8(value) + ';';
}

inline void __fastcall callback_action_map(void*, void*) noexcept {
  callback_context().events += "action-map;";
}

inline std::string run(const Vector& vector) {
  auto& state = callback_context();
  state = Context{};
  state.vector = &vector;
  state.source.fill(0U);
  const auto action_index = vector.action_index;
  state.source[0] = static_cast<std::uint8_t>(action_index);
  state.source[1] = static_cast<std::uint8_t>(action_index >> 8U);
  state.source[2] = static_cast<std::uint8_t>(action_index >> 16U);
  state.source[3] = static_cast<std::uint8_t>(action_index >> 24U);
  state.source[4] = 0x03U;
  state.source[6] = vector.source_x;
  state.source[7] = vector.source_y;
  state.source[0x0D] = vector.source_flags;
  state.source[0x0F] = vector.source_facing;

  auto& hooks = caocao::native::selected_action_dependencies();
  hooks = {callback_refresh_map_state, callback_visible, callback_action_index,
           callback_select_identity, callback_target, callback_store_identity,
           callback_initialize_map, callback_initialize_ui, callback_class,
           callback_variant, callback_range, callback_set_value,
           callback_marker_present, callback_copy, callback_neighbor,
           callback_occupant, callback_marker_value, callback_limit,
           callback_set_action_available, callback_loyalty,
           callback_set_loyalty_action_ready,
           callback_set_action_command_available,
           callback_mask, callback_input, callback_post, callback_special,
           callback_field, callback_text, callback_complete, callback_clear,
           callback_dispatch, callback_image, callback_action_map};
  const auto result = caocao::native::execute_selected_unit_action(
      state.source.data(), nullptr);
  caocao::native::reset_selected_action_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) + " coords=" +
         hex2(state.source[6]) + hex2(state.source[7]) + " facing=" +
         hex2(state.source[0x0F]) + " flags=" + hex2(state.source[0x0D]) +
         " events=" + state.events;
}

}  // namespace selected_unit_action_test_support
