#pragma once

#include <caocao/native/action_target_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace action_target_selection_test_support {

struct Vector {
  std::string name;
  std::uint8_t variant;
  std::uint8_t adjusted_score;
  std::uint8_t global_flags;
  std::vector<std::array<std::uint8_t, 2>> selected;
  std::map<std::uint16_t, std::uint8_t> targets;
  std::map<std::uint16_t, std::uint8_t> cells;
  std::map<std::uint16_t, std::uint8_t> occupants;
  std::vector<std::uint8_t> path;
  std::uint8_t source_class;
  std::uint8_t source_flags;
  std::uint8_t source_status;
  std::uint8_t source_mask_1e;
  std::uint8_t source_x;
  std::uint8_t source_y;
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::size_t selection_index{};
  std::array<std::uint8_t, 2> selection{};
  std::array<std::uint8_t, 0x4000> map{};
  std::array<std::uint8_t, 0x24> source{};
  std::array<std::uint8_t, 0x100> path_storage{};
  std::array<std::uint8_t, 2> scratch{};
};

inline Context& callback_context() {
  static Context value;
  return value;
}

inline std::uint16_t parse_hex(const std::string& text) {
  return static_cast<std::uint16_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::array<std::uint8_t, 2>> parse_pairs(
    const std::string& text) {
  std::vector<std::array<std::uint8_t, 2>> result;
  std::stringstream stream(text);
  std::string token;
  while (std::getline(stream, token, ',')) {
    if (token.empty()) continue;
    const auto value = parse_hex(token);
    result.push_back({static_cast<std::uint8_t>(value >> 8U),
                      static_cast<std::uint8_t>(value & 0xFFU)});
  }
  return result;
}

inline std::map<std::uint16_t, std::uint8_t> parse_table(
    const std::string& text) {
  std::map<std::uint16_t, std::uint8_t> result;
  std::stringstream stream(text);
  std::string token;
  while (std::getline(stream, token, ';')) {
    if (token.empty()) continue;
    const auto equals = token.find('=');
    if (equals == std::string::npos) continue;
    const auto coordinates = parse_hex(token.substr(0, equals));
    const auto key = static_cast<std::uint16_t>(
        (coordinates >> 8U) | (coordinates << 8U));
    result[key] = static_cast<std::uint8_t>(parse_hex(token.substr(equals + 1U)));
  }
  return result;
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 2U <= text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(parse_hex(text.substr(index, 2U))));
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
    std::array<std::string, 16> fields{};
    std::stringstream stream(line);
    for (auto& field : fields) std::getline(stream, field, '\t');
    result.push_back({
        fields[0], static_cast<std::uint8_t>(parse_hex(fields[1])),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        parse_pairs(fields[4]), parse_table(fields[5]), parse_table(fields[6]),
        parse_table(fields[7]), parse_bytes(fields[8]),
        static_cast<std::uint8_t>(parse_hex(fields[9])),
        static_cast<std::uint8_t>(parse_hex(fields[10])),
        static_cast<std::uint8_t>(parse_hex(fields[11])),
        static_cast<std::uint8_t>(parse_hex(fields[12])),
        static_cast<std::uint8_t>(parse_hex(fields[13])),
        static_cast<std::uint8_t>(parse_hex(fields[14])),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(2, '0');
  result[0] = digits[(value >> 4U) & 0xFU];
  result[1] = digits[value & 0xFU];
  return result;
}

inline std::string hex16(std::uint32_t value) {
  return hex8((value >> 8U) & 0xFFU) + hex8(value & 0xFFU);
}

inline std::string hex32(std::uint32_t value) {
  return hex16(value >> 16U) + hex16(value & 0xFFFFU);
}

inline std::string coordinate_text(const std::uint8_t* value) {
  return hex8(value[0]) + hex8(value[1]);
}

inline std::uint8_t __fastcall callback_variant(const void*, void*) noexcept {
  auto& state = callback_context();
  state.events += "variant:source;";
  return state.vector->variant;
}

inline std::uint32_t __fastcall callback_low_class(const void* source,
                                                   void*) noexcept {
  auto& state = callback_context();
  const auto value = static_cast<const std::uint8_t*>(source)[4] < 0x23U;
  state.events += std::string("low:source:") + (value ? '1' : '0') + ';';
  return value ? 1U : 0U;
}

inline std::uint8_t callback_global_flags() noexcept {
  return callback_context().vector->global_flags;
}

inline std::uint32_t __fastcall callback_mask(const void* source, void*,
                                              std::uint32_t value) noexcept {
  auto& state = callback_context();
  const auto result = (static_cast<const std::uint8_t*>(source)[0x0D] &
                       static_cast<std::uint8_t>(value)) ==
                      static_cast<std::uint8_t>(value);
  state.events += std::string("mask:source:") + hex8(value) + ':' +
                  (result ? '1' : '0') + ';';
  return result ? 1U : 0U;
}

inline std::uint32_t __fastcall callback_record_mask(
    const void* source, void*, std::uint32_t value) noexcept {
  auto& state = callback_context();
  const auto result = (static_cast<const std::uint8_t*>(source)[0x1E] &
                       static_cast<std::uint8_t>(value)) != 0U;
  state.events += std::string("mask1e:source:") + hex8(value) + ':' +
                  (result ? '1' : '0') + ';';
  return result ? 1U : 0U;
}

inline std::uint8_t __fastcall callback_status(const void* source, void*) noexcept {
  auto& state = callback_context();
  const auto value = static_cast<const std::uint8_t*>(source)[0x0E];
  state.events += "status:source:" + hex8(value) + ';';
  return value;
}

inline std::uint8_t __fastcall callback_adjusted(const void*) noexcept {
  auto& state = callback_context();
  state.events += "adjusted:source;";
  return state.vector->adjusted_score;
}

inline std::uint8_t __fastcall callback_range(
    void*, void*, const std::uint8_t* start, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t x, std::uint8_t y,
    std::int32_t adjacency) noexcept {
  auto& state = callback_context();
  state.events += "range:" + coordinate_text(start) + ':' + hex8(budget) + ':' +
                  hex8(flags) + ':' + hex8(x) + ':' + hex8(y) + ':' +
                  hex32(static_cast<std::uint32_t>(adjacency)) + ';';
  return 0U;
}

inline std::uint32_t __fastcall callback_neutral(const void* source,
                                                 void*) noexcept {
  auto& state = callback_context();
  const auto value = static_cast<const std::uint8_t*>(source)[5] == 0U;
  state.events += std::string("neutral:source:") + (value ? '1' : '0') + ';';
  return value ? 1U : 0U;
}

inline void __fastcall callback_set_mode(void*, std::uint32_t value) noexcept {
  callback_context().events += "mode:map:" + hex8(value) + ';';
}

inline void __fastcall callback_set_flag(void*, std::uint32_t value) noexcept {
  callback_context().events += "flag:map:" + hex8(value) + ';';
}

inline const std::uint8_t* __fastcall callback_selected(void*) noexcept {
  auto& state = callback_context();
  if (state.selection_index < state.vector->selected.size()) {
    state.selection = state.vector->selected[state.selection_index++];
  } else {
    state.selection = {0xFFU, 0U};
  }
  state.events += "selected:" + coordinate_text(state.selection.data()) + ';';
  return state.selection.data();
}

inline std::uint8_t* __fastcall callback_copy(std::uint8_t* destination, void*,
                                              const std::uint8_t* source) noexcept {
  auto& state = callback_context();
  destination[0] = source[0];
  destination[1] = source[1];
  state.events += "copy:" + coordinate_text(source) + ';';
  return destination;
}

inline std::uint32_t __fastcall callback_available(
    const void*, void*, const std::uint8_t* position) noexcept {
  auto& state = callback_context();
  const auto key = static_cast<std::uint16_t>(position[0] | (position[1] << 8U));
  const auto found = state.vector->targets.find(key);
  const auto value = found == state.vector->targets.end() ? 0U : found->second;
  state.events += "available:" + coordinate_text(position) + ':' + hex8(value) + ';';
  return value;
}

inline std::uintptr_t __fastcall callback_map_base(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& state = callback_context();
  state.events += "container:004aeb38:" + hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return reinterpret_cast<std::uintptr_t>(state.map.data());
}

inline std::uint8_t callback_width() noexcept { return 16U; }

inline std::uint8_t callback_occupant(const std::uint8_t* position) noexcept {
  auto& state = callback_context();
  const auto key = static_cast<std::uint16_t>(position[0] | (position[1] << 8U));
  const auto found = state.vector->occupants.find(key);
  const auto value = found == state.vector->occupants.end() ? 0xFFU : found->second;
  state.events += "occupant:" + coordinate_text(position) + ':' + hex8(value) + ';';
  return value;
}

inline void __fastcall callback_sound(void*, void*, std::uint32_t sound_value,
                                      std::uint32_t restart) noexcept {
  callback_context().events += "sound:" + hex8(sound_value) + ':' + hex8(restart) + ';';
}

inline std::uint32_t callback_message(std::uint32_t mode_value,
                                      const char* text) noexcept {
  callback_context().events += "message:" + hex8(mode_value) + ':' + text + ';';
  return 1U;
}

inline void __fastcall callback_dispatch(
    void*, void*, const std::uint8_t* position, std::uint32_t first,
    std::uint32_t second) noexcept {
  callback_context().events +=
      "dispatch:" + coordinate_text(position) + ':' + hex32(first) + ':' + hex32(second) + ';';
}

inline void __fastcall callback_outline(void*, void*, std::uint32_t position,
                                        std::uint32_t pattern,
                                        std::uint32_t include) noexcept {
  callback_context().events += "outline:map:" + hex16(position) + ':' +
                               hex8(pattern) + ':' + hex8(include) + ';';
}

inline void __fastcall callback_refresh(void*, void*) noexcept {
  callback_context().events += "refresh:map;";
}

inline std::uint8_t* __fastcall callback_search(
    const void*, void*, const std::uint8_t* target, const std::uint8_t* start,
    std::uint8_t budget, std::uint8_t finalize) noexcept {
  auto& state = callback_context();
  state.events += "path:" + coordinate_text(target) + ':' + coordinate_text(start) + ':' + hex8(budget) + ':' + hex8(finalize) + ';';
  state.path_storage.fill(0U);
  for (std::size_t index = 0U; index < state.vector->path.size(); ++index) {
    state.path_storage[index] = state.vector->path[index];
  }
  return state.path_storage.data();
}

inline void __fastcall callback_clear_marker(void*, void*) noexcept {
  callback_context().events += "clear:source;";
}

inline const std::uint8_t* callback_neighbor(const std::uint8_t* position,
                                             std::uint32_t direction) noexcept {
  static constexpr std::int8_t offsets[8][2] = {
      {0, -1}, {1, 0}, {0, 1}, {-1, 0},
      {1, -1}, {1, 1}, {-1, 1}, {-1, -1}};
  auto& state = callback_context();
  if (direction < 8U) {
    const auto x = static_cast<int>(position[0]) + offsets[direction][0];
    const auto y = static_cast<int>(position[1]) + offsets[direction][1];
    if (x < 0 || x >= 16 || y < 0 || y >= 16) {
      state.scratch = {0xFFU, 0U};
    } else {
      state.scratch = {static_cast<std::uint8_t>(x),
                       static_cast<std::uint8_t>(y)};
    }
  } else {
    state.scratch = {0xFFU, 0U};
  }
  state.events += "neighbor:" + coordinate_text(state.scratch.data()) + ':' + hex8(direction) + ';';
  return state.scratch.data();
}

inline void __fastcall callback_advance(void*, void*,
                                        std::uint8_t direction) noexcept {
  callback_context().events += "advance:source:" + hex8(direction) + ';';
}

inline std::uint32_t callback_equal(const std::uint8_t* left,
                                    const std::uint8_t* right) noexcept {
  auto& state = callback_context();
  const auto value = left[0] == right[0] && left[1] == right[1];
  state.events += "equal:" + coordinate_text(left) + ':' + coordinate_text(right) + ':' + (value ? '1' : '0') + ';';
  return value ? 1U : 0U;
}

inline void __fastcall callback_refresh_marker(void*, void*) noexcept {
  callback_context().events += "marker:source;";
}

inline void callback_bits(void* source, std::uint32_t value) noexcept {
  auto& state = callback_context();
  static_cast<std::uint8_t*>(source)[0x0D] |= static_cast<std::uint8_t>(value);
  state.events += "bits:source:" + hex8(value) + ';';
}

inline std::string run(const Vector& vector) {
  auto& current = callback_context();
  current = Context{};
  current.vector = &vector;
  current.map.fill(0xFFU);
  current.source.fill(0U);
  current.source[4] = vector.source_class;
  current.source[6] = vector.source_x;
  current.source[7] = vector.source_y;
  current.source[0x0D] = vector.source_flags;
  current.source[0x0E] = vector.source_status;
  current.source[0x1E] = vector.source_mask_1e;
  for (const auto& [key, value] : vector.cells) {
    current.map[0x12C0U + (key & 0xFFU) + ((key >> 8U) & 0xFFU) * 16U] = value;
  }

  auto& hooks = caocao::native::action_target_selection_dependencies();
  hooks = {callback_variant, callback_low_class, callback_global_flags,
           callback_mask, callback_record_mask, callback_status,
           callback_adjusted, callback_range, callback_neutral,
           callback_set_mode, callback_set_flag,
           callback_selected, callback_copy, callback_available,
           callback_map_base, callback_width, callback_occupant,
           callback_sound, callback_message, callback_dispatch,
           callback_outline, callback_refresh, callback_search,
           callback_clear_marker, callback_neighbor, callback_advance,
           callback_equal, callback_refresh_marker, callback_bits};
  const auto result = caocao::native::select_action_target_and_apply_movement(
      current.source.data(), nullptr);
  caocao::native::reset_action_target_selection_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " source=" +
         coordinate_text(current.source.data() + 6U) + " bits=" +
         hex8(current.source[0x0D]) + " events=" + current.events;
}

}  // namespace action_target_selection_test_support
