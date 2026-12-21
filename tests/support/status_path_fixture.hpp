#pragma once

#include <caocao/native/game_status.hpp>
#include <caocao/native/status_occupancy.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>

namespace status_path_test_support {

struct Vector {
  std::string name;
  std::uint16_t slot;
  std::uint16_t terminal;
  std::uint32_t keep;
  std::uint16_t x;
  std::uint16_t y;
  std::uint16_t width;
  std::uint16_t height;
  std::uint16_t target_x;
  std::uint16_t target_y;
  std::uint16_t classify;
  std::uint16_t steps;
  std::array<std::uint16_t, 4> directions;
};

inline std::uint16_t parse_hex(const std::string& value) {
  return static_cast<std::uint16_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex4(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(4) << (value & 0xffffU);
  return output.str();
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline Vector load_line(const std::string& line) {
  std::array<std::string, 16> fields;
  std::size_t start = 0U;
  for (std::size_t index = 0U; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
          parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
          parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
          parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
          {parse_hex(fields[12]), parse_hex(fields[13]),
           parse_hex(fields[14]), parse_hex(fields[15])}};
}

struct FixtureState {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x8000> storage{};
  std::array<std::uint8_t, 0x40> object{};
  std::uint16_t input_x = 0U;
  std::uint16_t input_y = 0U;
  std::uint16_t select_index = 0U;
  std::string trace;
};

inline FixtureState state;

inline void event(const std::string& value) {
  state.trace += value;
  state.trace += ';';
}

inline std::uint16_t __fastcall read_x(void*, void*) noexcept {
  event("x=" + hex4(state.vector->x));
  return state.vector->x;
}

inline std::uint16_t __fastcall read_y(void*, void*) noexcept {
  event("y=" + hex4(state.vector->y));
  return state.vector->y;
}

inline std::uint16_t __fastcall read_width(void*, void*) noexcept {
  event("width=" + hex4(state.vector->width));
  return state.vector->width;
}

inline std::uint16_t __fastcall read_height(void*, void*) noexcept {
  event("height=" + hex4(state.vector->height));
  return state.vector->height;
}

inline std::uint16_t __cdecl allocate() noexcept {
  event("alloc=" + hex4(state.vector->slot));
  return state.vector->slot;
}

inline void __fastcall store_slot(void*, void*, std::uint32_t value) noexcept {
  event("store3c=" + hex4(value));
  const auto word = static_cast<std::uint16_t>(value);
  std::memcpy(state.object.data() + 0x3cU, &word, sizeof(word));
}

inline void __fastcall store_offset(void*, void*, std::uint32_t value) noexcept {
  event("store3e=" + hex4(value));
  const auto word = static_cast<std::uint16_t>(value);
  std::memcpy(state.object.data() + 0x3eU, &word, sizeof(word));
}

inline std::uint32_t __fastcall query(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  event("query=" +
        hex8(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            object))) +
        ":" + hex4(offset) + ":" + hex4(first) + ":" + hex4(count));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      state.storage.data() + offset));
}

inline std::uint16_t __cdecl classify(
    std::uint16_t x, std::uint16_t y,
    std::uint16_t target_x, std::uint16_t target_y) noexcept {
  event("classify=" + hex4(x) + ":" + hex4(y) + ":" +
        hex4(target_x) + ":" + hex4(target_y));
  return state.vector->classify;
}

inline std::uint16_t __cdecl select_direction(
    std::uint16_t x, std::uint16_t y,
    std::uint16_t width, std::uint16_t height) noexcept {
  event("select=" + hex4(x) + ":" + hex4(y) + ":" +
        hex4(width) + ":" + hex4(height));
  if (state.select_index >= state.vector->steps) return 0xffffU;
  return state.vector->directions[state.select_index++];
}

inline std::uint32_t __cdecl place(
    std::uint16_t* x, std::uint16_t* y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t direction) noexcept {
  event("place=" + hex4(*x) + ":" + hex4(*y) + ":" +
        hex4(width) + ":" + hex4(height) + ":" + hex4(direction));
  *x = static_cast<std::uint16_t>(*x + direction + 1U);
  *y = static_cast<std::uint16_t>(*y + 1U);
  state.input_x = *x;
  state.input_y = *y;
  return 1U;
}

inline std::string run(const Vector& vector) {
  state.vector = &vector;
  state.storage.fill(0U);
  state.object.fill(0U);
  state.input_x = vector.x;
  state.input_y = vector.y;
  state.select_index = 0U;
  state.trace.clear();
  caocao::native::set_status_record_coordinates_49ced8(
      vector.target_x, vector.target_y);
  caocao::native::set_status_direction_word_498058(0U);
  auto& dependencies = caocao::native::status_occupancy_dependencies();
  dependencies.read_x_42aa20 = &read_x;
  dependencies.read_y_42add0 = &read_y;
  dependencies.read_width_42acf0 = &read_width;
  dependencies.read_height_42ad10 = &read_height;
  dependencies.allocate_bit_4284c5 = &allocate;
  dependencies.store_slot_42aef0 = &store_slot;
  dependencies.store_offset_42af10 = &store_offset;
  dependencies.query_container_47fa40 = &query;
  dependencies.classify_direction_42855f = &classify;
  dependencies.select_direction_42836e = &select_direction;
  dependencies.place_footprint_4281c7 = &place;
  const auto result = caocao::native::build_status_path_42869c(
      state.object.data(), vector.terminal, vector.keep);
  caocao::native::reset_status_occupancy_dependencies();

  std::uint16_t stored_slot = 0U;
  std::uint16_t stored_offset = 0U;
  std::memcpy(&stored_slot, state.object.data() + 0x3cU,
              sizeof(stored_slot));
  std::memcpy(&stored_offset, state.object.data() + 0x3eU,
              sizeof(stored_offset));
  std::string output = "name=" + vector.name + " result=" + hex4(result) +
      " dir=" + hex4(caocao::native::status_direction_word_498058()) +
      " x=" + hex4(state.input_x) + " y=" + hex4(state.input_y) +
      " object=" + hex4(stored_slot) + ":" + hex4(stored_offset) + " path=";
  if (vector.slot == 0xffffU) {
    output += "-";
  } else {
    const auto offset = static_cast<std::uint16_t>(
        static_cast<std::uint32_t>(vector.slot) << 10U);
    output += hex4(stored_slot) + ":" + hex4(stored_offset) + ":";
    for (std::size_t index = 0U; index < 12U; ++index) {
      output += hex4(state.storage[offset + index] & 0xffU).substr(2);
    }
  }
  return output + " trace=" + state.trace;
}

}  // namespace status_path_test_support
