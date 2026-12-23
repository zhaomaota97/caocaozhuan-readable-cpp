#pragma once

#include <caocao/native/session_dialog_procedure.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace session_unit_detail_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t selection{0};
  std::uint32_t seed{0};
  std::uint32_t level_0{0};
  std::uint32_t level_1{0};
  std::uint32_t level_2{0};
  std::uint32_t class_index{0};
};

struct State {
  const Vector* vector{nullptr};
  void* object{nullptr};
  std::string events;
  std::array<std::uint8_t, 0x40> portrait{};
  std::array<std::uint8_t, 0x40> bitmap{};
  std::array<std::uint8_t, 0x40> copy_text{};
  std::array<std::array<std::uint8_t, 0x40>, 0x100> units{};
  std::array<const char*, 16> class_names{};
  std::array<std::array<char, 32>, 16> class_text{};
  std::array<char, 32> unavailable_text{};
  std::uint32_t score_500_calls{0};
  std::uint32_t score_250_calls{0};
  std::uint32_t level_calls{0};
  std::array<std::uint32_t, 5> stat_calls{};
};

inline State* current = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline void event(const std::string& value) {
  if (!current->events.empty()) current->events.push_back('|');
  current->events += value;
}

inline std::string decimal(std::int32_t value) {
  return std::to_string(value);
}

inline void copy_literal(
    std::array<std::uint8_t, 0x40>& output, const std::string& value) {
  output.fill(0);
  std::memcpy(output.data(), value.data(),
              value.size() < output.size() ? value.size() : output.size() - 1U);
}

inline void copy_literal(
    std::array<char, 32>& output, const std::string& value) {
  output.fill(0);
  std::memcpy(output.data(), value.data(),
              value.size() < output.size() ? value.size() : output.size() - 1U);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      start = separator == std::string::npos ? line.size() : separator + 1U;
    }
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7])});
  }
  return result;
}

inline std::uint32_t __cdecl container_extent(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("C" + hex8(offset) + "," + hex8(first) + "," + hex8(count));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(current->portrait.data()));
}

inline std::uint32_t record_index(const void* record) noexcept {
  const auto* const first = current->units[0].data();
  const auto* const address = static_cast<const std::uint8_t*>(record);
  if (address < first || address >= first + 0x100U * 0x40U) return 0xFFFFFFFFU;
  const auto offset = static_cast<std::uint32_t>(address - first);
  return offset / 0x40U;
}

inline std::int32_t __fastcall record_width(
    const void* record, void*) noexcept {
  const auto value = 0x10U + current->vector->seed;
  event("W" + hex8(record_index(record)) + ':' + hex8(value));
  return static_cast<std::int32_t>(value);
}

inline std::uint32_t __cdecl decompress(
    void*, std::int32_t index, std::uint8_t* output) noexcept {
  event("D" + hex8(index) + ':' +
        (output == current->portrait.data() ? "portrait" : "other"));
  return 0x20U + current->vector->seed;
}

inline void __cdecl select_surface(std::uint32_t surface) noexcept {
  event("S" + hex8(surface));
}

inline void __cdecl set_mode(std::uint32_t mode) noexcept {
  event("M" + hex8(mode));
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  event("P" + hex8(state) + "," + hex8(color) + "," + hex8(tail_color));
}

inline std::uint32_t __cdecl container_probe(void*) noexcept {
  event("B");
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(current->bitmap.data()));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  event("R" + decimal(x) + "," + decimal(y) + "," + hex8(width) + "," +
        decimal(height) + ',' +
        (bitmap == current->bitmap.data() ? "bitmap" : "other"));
}

inline std::uint8_t* __cdecl copy_nondigits(void*) noexcept {
  event("N" + std::string(
      reinterpret_cast<const char*>(current->copy_text.data())));
  return current->copy_text.data();
}

inline int __stdcall set_text(
    void* window, int control, const char* text) noexcept {
  event("T" + hex8(static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(window))) +
        ',' + hex8(static_cast<std::uint32_t>(control)) + ',' +
        std::string(text == nullptr ? "<null>" : text));
  return 1;
}

inline int __stdcall set_integer(
    void* window, int control, std::uint32_t value,
    int signed_value) noexcept {
  event("I" + hex8(static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(window))) +
        ',' + hex8(static_cast<std::uint32_t>(control)) + ',' +
        hex8(value) + ',' + decimal(signed_value));
  return 1;
}

inline std::uint8_t __cdecl record_byte_2b(const std::uint8_t*) noexcept {
  const auto value = static_cast<std::uint8_t>(
      current->vector->class_index & 0xFFU);
  event("A" + hex8(value));
  return value;
}

inline std::uint8_t __cdecl record_byte_2c(const std::uint8_t*) noexcept {
  const auto value = static_cast<std::uint8_t>(
      (current->vector->seed + 0x0FU) & 0xFFU);
  event("E" + hex8(value));
  return value;
}

inline std::uint8_t __cdecl record_byte_2d(const std::uint8_t*) noexcept {
  const auto index = current->level_calls++;
  const auto vector = *current->vector;
  const auto value = static_cast<std::uint8_t>(
      index == 0U ? vector.level_0 :
      (index == 1U ? vector.level_1 : vector.level_2));
  event("L" + hex8(index) + ',' + hex8(value));
  return value;
}

inline std::uint8_t __cdecl selector(
    const void*, std::uint32_t doubled, std::uint32_t index) noexcept {
  const auto value = static_cast<std::uint8_t>(
      (current->vector->seed + index * 0x11U) & 0xFFU);
  event("Q" + hex8(index) + ',' + hex8(doubled) + ',' + hex8(value));
  return value;
}

inline std::uint8_t __cdecl selector_0(
    const void* record, std::uint32_t doubled) noexcept {
  return selector(record, doubled, 0U);
}

inline std::uint8_t __cdecl selector_1(
    const void* record, std::uint32_t doubled) noexcept {
  return selector(record, doubled, 1U);
}

inline std::uint8_t __cdecl selector_2(
    const void* record, std::uint32_t doubled) noexcept {
  return selector(record, doubled, 2U);
}

inline std::uint8_t __cdecl selector_3(
    const void* record, std::uint32_t doubled) noexcept {
  return selector(record, doubled, 3U);
}

inline std::uint8_t __cdecl selector_4(
    const void* record, std::uint32_t doubled) noexcept {
  return selector(record, doubled, 4U);
}

inline std::uint32_t __fastcall score_500(const void*, void*) noexcept {
  const auto call = current->score_500_calls++;
  const auto value = 0x1000U + current->vector->seed * 0x10U + call;
  event("H" + hex8(call) + ',' + hex8(value));
  return value;
}

inline std::uint32_t __fastcall score_250(const void*, void*) noexcept {
  const auto call = current->score_250_calls++;
  const auto value = 0x2000U + current->vector->seed * 0x10U + call;
  event("J" + hex8(call) + ',' + hex8(value));
  return value;
}

inline std::uint32_t __cdecl initialize_block(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  event("K" + hex8(static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(object) -
                    reinterpret_cast<std::uintptr_t>(current->object))) +
        ',' + hex8(first) + ',' + hex8(second) + ',' + hex8(third));
  return first;
}

inline std::uint32_t __fastcall unit_stat(std::uint32_t index) noexcept {
  const auto call = current->stat_calls[index]++;
  const auto value = 0x3000U + index * 0x100U +
      current->vector->seed * 0x10U + call;
  event("U" + hex8(index) + ',' + hex8(call) + ',' + hex8(value));
  return value;
}

inline std::uint32_t __fastcall unit_stat_1(const void*, void*) noexcept {
  return unit_stat(0U);
}

inline std::uint32_t __fastcall unit_stat_2(const void*, void*) noexcept {
  return unit_stat(1U);
}

inline std::uint32_t __fastcall unit_stat_3(const void*, void*) noexcept {
  return unit_stat(2U);
}

inline std::uint32_t __fastcall unit_stat_4(const void*, void*) noexcept {
  return unit_stat(3U);
}

inline std::uint32_t __fastcall unit_stat_5(const void*, void*) noexcept {
  return unit_stat(4U);
}

inline std::uint8_t __fastcall final_score(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(
      (current->vector->seed + 0x60U) & 0xFFU);
  event("F" + hex8(value));
  return value;
}

inline void __fastcall invalidate(void*, void*) noexcept {
  event("V");
}

inline std::uint32_t __fastcall read_width(const void*, void*) noexcept {
  return 0x40U + current->vector->seed;
}

inline std::uint32_t __fastcall read_height(const void*, void*) noexcept {
  return 0x30U + current->vector->seed;
}

inline std::string run(const Vector& vector) {
  State state;
  current = &state;
  state.vector = &vector;
  copy_literal(state.copy_text, "name-" + hex8(vector.seed).substr(4));
  copy_literal(state.unavailable_text, "MAX");
  for (std::size_t index = 0; index < state.class_names.size(); ++index) {
    copy_literal(state.class_text[index], "class-" + std::to_string(index));
    state.class_names[index] = state.class_text[index].data();
  }

  caocao::native::reset_session_unit_detail_refresh_dependencies();
  auto& hooks = caocao::native::session_unit_detail_refresh_dependencies();
  hooks.container_extent = &container_extent;
  hooks.record_width = &record_width;
  hooks.decompress = &decompress;
  hooks.select_surface = &select_surface;
  hooks.set_surface_mode = &set_mode;
  hooks.configure_surface = &configure_surface;
  hooks.container_probe = &container_probe;
  hooks.draw_bitmap = &draw_bitmap;
  hooks.copy_nondigits = &copy_nondigits;
  hooks.set_text = &set_text;
  hooks.set_integer = &set_integer;
  hooks.record_byte_2b = &record_byte_2b;
  hooks.record_byte_2c = &record_byte_2c;
  hooks.record_byte_2d = &record_byte_2d;
  hooks.selector_0 = &selector_0;
  hooks.selector_1 = &selector_1;
  hooks.selector_2 = &selector_2;
  hooks.selector_3 = &selector_3;
  hooks.selector_4 = &selector_4;
  hooks.score_500 = &score_500;
  hooks.score_250 = &score_250;
  hooks.initialize_block = &initialize_block;
  hooks.unit_stat_1 = &unit_stat_1;
  hooks.unit_stat_2 = &unit_stat_2;
  hooks.unit_stat_3 = &unit_stat_3;
  hooks.unit_stat_4 = &unit_stat_4;
  hooks.unit_stat_5 = &unit_stat_5;
  hooks.final_score = &final_score;
  hooks.invalidate = &invalidate;
  hooks.portrait_holder = reinterpret_cast<void*>(0x11110000U);
  hooks.unit_resource = reinterpret_cast<void*>(0x22220000U);
  hooks.class_names = state.class_names.data();
  hooks.unavailable_level_text = state.unavailable_text.data();
  hooks.read_width = &read_width;
  hooks.read_height = &read_height;
  std::array<std::uint8_t, 0x208> object{};
  object.fill(0x5AU);
  std::array<std::uint32_t, 0x100> records{};
  for (auto& unit : state.units) {
    unit.fill(static_cast<std::uint8_t>(vector.seed));
  }
  for (std::size_t index = 0; index < records.size(); ++index) {
    records[index] = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(state.units[index].data()));
  }
  const auto records_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records.data()));
  std::memcpy(object.data(), &records_address, sizeof(records_address));
  object[8] = static_cast<std::uint8_t>(vector.selection);
  std::memcpy(object.data() + 0x88, &vector.window, sizeof(vector.window));
  state.object = object.data();

  caocao::native::refresh_session_unit_details(object.data(), nullptr);
  caocao::native::reset_session_unit_detail_refresh_dependencies();
  current = nullptr;
  return vector.name + '|' + state.events;
}

}  // namespace session_unit_detail_refresh_test_support
