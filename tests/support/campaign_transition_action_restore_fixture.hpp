#pragma once

#include <caocao/native/campaign_transition_action_restore.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace campaign_transition_action_restore_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{};
  std::uint32_t x{};
  std::uint32_t y{};
  std::uint32_t target{};
  std::uint8_t found{};
  std::uint8_t configuration{};
  std::uint8_t width{};
  std::uint8_t height{};
  std::uint8_t occupant{};
  std::uint8_t nearest_x{};
  std::uint8_t nearest_y{};
  std::uint8_t status{};
  std::uint8_t branch{};
  std::uint8_t byte04{};
  std::uint8_t coordinate06{};
  std::uint8_t coordinate07{};
  std::uint8_t saved_x{};
  std::uint8_t saved_y{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x30> unit{};
  std::string trace;
};

inline Fixture fixture;

inline std::string byte_hex(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  const auto byte = static_cast<std::uint8_t>(value);
  return std::string(1, digits[byte >> 4U]) + digits[byte & 0x0FU];
}

inline void event(const std::string& text) {
  fixture.trace += text + ';';
}

inline std::uint8_t* __cdecl find_unit(std::uint32_t identity) noexcept {
  event("find=" + byte_hex(identity));
  return fixture.vector.found == 0U
      ? reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(~0U))
      : fixture.unit.data();
}

inline std::uint8_t __fastcall configuration_type(
    const void*, void*) noexcept {
  event("config=" + byte_hex(fixture.vector.configuration));
  return fixture.vector.configuration;
}

inline void __fastcall place(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  event("place=" + byte_hex(x) + ',' + byte_hex(y));
  fixture.unit[9] = x;
  fixture.unit[10] = y;
  fixture.unit[8] = 0xFFU;
}

inline std::uint32_t __fastcall apply_position(
    void*, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state, std::uint32_t skip) noexcept {
  event("apply=" + byte_hex(x) + ',' + byte_hex(y) + ',' +
        std::to_string(image_state) + ',' + std::to_string(skip));
  return 1U;
}

inline std::uint8_t __fastcall read_status(
    const void*, void*) noexcept {
  event("status=" + byte_hex(fixture.unit[0x0E]));
  return fixture.unit[0x0E];
}

inline std::uint8_t __fastcall read_branch(
    const void*, void*) noexcept {
  event("branch=" + byte_hex(fixture.unit[0x0D]));
  return fixture.unit[0x0D];
}

inline std::uint16_t* __cdecl copy_coordinate_word(
    const void*, std::uint16_t* output) noexcept {
  output[0] = static_cast<std::uint16_t>(fixture.unit[9]) |
      (static_cast<std::uint16_t>(fixture.unit[10]) << 8U);
  event("word=" + byte_hex(output[0]) + byte_hex(output[0] >> 8U));
  return output;
}

inline void __fastcall clear_branch_bits(
    void*, void*, std::uint32_t mask) noexcept {
  event("clear=" + byte_hex(mask));
  fixture.unit[0x0D] = static_cast<std::uint8_t>(
      fixture.unit[0x0D] & ~static_cast<std::uint8_t>(mask));
}

inline void __fastcall set_branch_bits(
    void*, void*, std::uint32_t mask) noexcept {
  event("set=" + byte_hex(mask));
  fixture.unit[0x0D] = static_cast<std::uint8_t>(
      fixture.unit[0x0D] | static_cast<std::uint8_t>(mask));
}

inline void __fastcall store_status(
    void*, void*, std::uint32_t value) noexcept {
  event("store-status=" + byte_hex(value));
  if (static_cast<std::uint8_t>(value) <= 7U) {
    fixture.unit[0x0E] = static_cast<std::uint8_t>(value);
  }
}

inline std::uint8_t __cdecl map_width() noexcept {
  return fixture.vector.width;
}

inline std::uint8_t __cdecl map_height() noexcept {
  return fixture.vector.height;
}

inline std::uint8_t __cdecl occupant(
    const std::uint8_t* coordinate) noexcept {
  event("occupant=" + byte_hex(coordinate[0]) + ',' +
        byte_hex(coordinate[1]));
  return fixture.vector.occupant;
}

inline std::uint32_t __fastcall action_class(
    const void*, void*) noexcept {
  event("class=07");
  return 7U;
}

inline std::uint16_t* __cdecl nearest(
    std::uint16_t* output, std::uint32_t coordinate,
    std::uint32_t value) noexcept {
  event("nearest=" + byte_hex(coordinate) + ',' +
        byte_hex(coordinate >> 8U) + ',' + byte_hex(value));
  output[0] = static_cast<std::uint16_t>(fixture.vector.nearest_x) |
      (static_cast<std::uint16_t>(fixture.vector.nearest_y) << 8U);
  return output;
}

inline std::uint8_t* __cdecl copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy=" + byte_hex(destination[0]) + ',' +
        byte_hex(destination[1]));
  return destination;
}

inline void __fastcall complete_update(void*, void*) noexcept {
  event("complete");
}

inline std::uint32_t __fastcall forward_saved(
    void*, void*, const std::uint8_t* coordinate) noexcept {
  event("forward=" + byte_hex(coordinate[0]) + ',' +
        byte_hex(coordinate[1]));
  fixture.unit[9] = coordinate[0];
  fixture.unit[10] = coordinate[1];
  fixture.unit[8] = 0xFFU;
  return 1U;
}

inline void __fastcall store_target(
    void*, void*, std::uint32_t value) noexcept {
  event("target=" + byte_hex(value));
  fixture.unit[0x0F] = static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall unit_byte04(
    const void*, void*) noexcept {
  event("byte04=" + byte_hex(fixture.unit[4]));
  return fixture.unit[4];
}

inline void __cdecl select_image(
    std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select=" + byte_hex(unit) + ',' + byte_hex(mode));
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh");
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[0x04] = vector.byte04;
  fixture.unit[0x06] = vector.coordinate06;
  fixture.unit[0x07] = vector.coordinate07;
  fixture.unit[0x08] = 0xFFU;
  fixture.unit[0x09] = vector.saved_x;
  fixture.unit[0x0A] = vector.saved_y;
  fixture.unit[0x0B] = 0xA5U;
  fixture.unit[0x0D] = vector.branch;
  fixture.unit[0x0E] = vector.status;

  caocao::native::campaign_transition_action_restore_dependencies() = {
      &find_unit, &configuration_type, &place, &apply_position,
      &read_status, &read_branch, &copy_coordinate_word,
      &clear_branch_bits, &set_branch_bits, &store_status,
      &map_width, &map_height, &occupant, &action_class, &nearest,
      &copy_pair, &complete_update, &forward_saved, &store_target,
      &unit_byte04, &select_image, &refresh_map,
  };
  const auto result =
      caocao::native::restore_campaign_transition_action_unit(
          nullptr, nullptr, vector.action, vector.x, vector.y,
          vector.target);
  caocao::native::reset_campaign_transition_action_restore_dependencies();

  std::string record;
  for (const auto offset : {4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15}) {
    record += byte_hex(fixture.unit[static_cast<std::size_t>(offset)]);
  }
  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << fixture.trace
         << " result=" << result << " record=" << record;
  return output.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 19> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    vectors.push_back({
        columns[0], parse_hex(columns[1]), parse_hex(columns[2]),
        parse_hex(columns[3]), parse_hex(columns[4]),
        static_cast<std::uint8_t>(parse_hex(columns[5])),
        static_cast<std::uint8_t>(parse_hex(columns[6])),
        static_cast<std::uint8_t>(parse_hex(columns[7])),
        static_cast<std::uint8_t>(parse_hex(columns[8])),
        static_cast<std::uint8_t>(parse_hex(columns[9])),
        static_cast<std::uint8_t>(parse_hex(columns[10])),
        static_cast<std::uint8_t>(parse_hex(columns[11])),
        static_cast<std::uint8_t>(parse_hex(columns[12])),
        static_cast<std::uint8_t>(parse_hex(columns[13])),
        static_cast<std::uint8_t>(parse_hex(columns[14])),
        static_cast<std::uint8_t>(parse_hex(columns[15])),
        static_cast<std::uint8_t>(parse_hex(columns[16])),
        static_cast<std::uint8_t>(parse_hex(columns[17])),
        static_cast<std::uint8_t>(parse_hex(columns[18])),
    });
  }
  return vectors;
}

}  // namespace campaign_transition_action_restore_test_support
