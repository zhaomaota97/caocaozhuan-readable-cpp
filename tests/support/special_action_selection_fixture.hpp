#pragma once

#include <caocao/native/special_action_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace special_action_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{};
  std::uint8_t unit_index{};
  std::uint8_t x{};
  std::uint8_t y{};
  std::uint8_t mode1{};
  std::uint8_t mode2{};
  std::uint8_t selection1{};
  std::uint8_t available{};
  std::uint8_t marker{};
  std::uint8_t selection2{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x20> unit{};
  std::string trace;
  unsigned mode_index = 0;
};

inline Fixture fixture;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xffU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) { fixture.trace += text + ';'; }

inline void __fastcall prepare(void*, void*) noexcept { event("prepare"); }

inline std::uint8_t __fastcall read_mode(void*, void*) noexcept {
  const auto value = fixture.mode_index++ == 0U
      ? fixture.vector.mode1 : fixture.vector.mode2;
  event("mode=" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall select_range(
    void* map, void*, std::uint32_t unit_index, std::uint32_t mode,
    std::uint32_t friendly, std::uint32_t sentinel) noexcept {
  event("range=" +
        std::string(reinterpret_cast<std::uintptr_t>(map) == 0x004b4250U
                        ? "fixed" : "other") +
        ':' + hex8(unit_index) + ':' + hex8(mode) + ':' +
        hex8(friendly) + ':' + hex8(sentinel));
  return fixture.vector.selection1;
}

inline void __cdecl set_selection(
    std::uint8_t unit_index, std::uint8_t selection) noexcept {
  event("set=" + hex8(unit_index) + ':' + hex8(selection));
}

inline void __fastcall apply_selection(
    void* table, void*, std::uint8_t unit_index,
    std::uint8_t selection) noexcept {
  event("apply=" +
        std::string(reinterpret_cast<std::uintptr_t>(table) == 0x004927f0U
                        ? "fixed" : "other") +
        ':' + hex8(unit_index) + ':' + hex8(selection));
}

inline std::uint32_t __fastcall is_available(
    const void* record, void*) noexcept {
  event("available=" +
        std::string(reinterpret_cast<std::uintptr_t>(record) >= 0x004b2c50U &&
                            reinterpret_cast<std::uintptr_t>(record) <
                                0x004b2c50U + 0x24U * 0x100U
                        ? "fixed:" + hex32(static_cast<std::uint32_t>(
                                            reinterpret_cast<std::uintptr_t>(record) -
                                            0x004b2c50U))
                        : "other") +
        ':' + hex8(fixture.vector.available));
  return fixture.vector.available;
}

inline std::uint32_t __fastcall has_marker(
    const void* record, void*, char marker) noexcept {
  event(std::string("marker='") + marker + "':" +
        (reinterpret_cast<std::uintptr_t>(record) >= 0x004a1b68U &&
                 reinterpret_cast<std::uintptr_t>(record) <
                     0x004a1b68U + 0x48U * 0x100U
             ? "fixed:" + hex32(static_cast<std::uint32_t>(
                                    reinterpret_cast<std::uintptr_t>(record) -
                                    0x004a1b68U))
             : "other") + ':' +
        hex8(fixture.vector.marker));
  return fixture.vector.marker;
}

inline void* __fastcall resolve_buffer(
    void* owner, void*, std::uint32_t offset, std::uint32_t secondary,
    std::uint32_t alignment) noexcept {
  event("buffer=" +
        std::string(reinterpret_cast<std::uintptr_t>(owner) == 0x004aeb38U
                        ? "fixed" : "other") +
        ':' + hex32(offset) + ':' + hex32(secondary) + ':' +
        hex32(alignment));
  return reinterpret_cast<void*>(0x004e0000U + offset);
}

inline void __cdecl fill_map(
    void* buffer, std::uint32_t length,
    std::uint8_t value) noexcept {
  event("fill=" +
        std::string(reinterpret_cast<std::uintptr_t>(buffer) ==
                            0x004e12c0U
                        ? "fixed" : "other") +
        ':' + hex32(length) + ':' + hex8(value));
}

inline std::uint8_t __fastcall click(
    void*, void*, const std::uint8_t* coordinate, std::uint32_t mode,
    std::uint32_t selection_mode, std::uint32_t flag) noexcept {
  event("click=" + hex8(coordinate[0]) + ':' + hex8(coordinate[1]) + ':' +
        hex8(mode) + ':' + hex8(selection_mode) + ':' + hex8(flag));
  return fixture.vector.selection2;
}

inline void __fastcall set_mask(
    void*, void*, std::uint32_t mask) noexcept {
  event("mask=" + hex8(mask));
  fixture.unit[0x0d] = static_cast<std::uint8_t>(
      fixture.unit[0x0d] & ~static_cast<std::uint8_t>(mask));
  fixture.unit[0x0d] = static_cast<std::uint8_t>(
      fixture.unit[0x0d] | static_cast<std::uint8_t>(mask));
}

inline void __fastcall refresh(void*, void*) noexcept { event("refresh"); }

inline caocao::native::SpecialActionSelectionDependencies dependencies() {
  return {&prepare, &read_mode, &select_range, &set_selection,
          &apply_selection, &is_available, &has_marker, &resolve_buffer,
          &fill_map, &click, &set_mask, &refresh};
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[0x00] = static_cast<std::uint8_t>(vector.action);
  fixture.unit[0x01] = static_cast<std::uint8_t>(vector.action >> 8U);
  fixture.unit[0x02] = static_cast<std::uint8_t>(vector.action >> 16U);
  fixture.unit[0x03] = static_cast<std::uint8_t>(vector.action >> 24U);
  fixture.unit[0x04] = vector.unit_index;
  fixture.unit[0x06] = vector.x;
  fixture.unit[0x07] = vector.y;
  fixture.unit[0x0d] = 0x91U;
  caocao::native::special_action_selection_dependencies() = dependencies();
  caocao::native::run_special_action_selection(fixture.unit.data(), nullptr);
  caocao::native::reset_special_action_selection_dependencies();
  std::string output = "name=" + vector.name + " trace=" + fixture.trace +
      " unit=" + hex32(vector.action) + ':' + hex8(fixture.unit[4]) + ':' +
      hex8(fixture.unit[6]) + ':' + hex8(fixture.unit[7]) + ':' +
      hex8(fixture.unit[0x0d]);
  return output;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  if (!std::getline(stream, line)) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 11> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    vectors.push_back({
        columns[0], parse_hex(columns[1]),
        static_cast<std::uint8_t>(parse_hex(columns[2])),
        static_cast<std::uint8_t>(parse_hex(columns[3])),
        static_cast<std::uint8_t>(parse_hex(columns[4])),
        static_cast<std::uint8_t>(parse_hex(columns[5])),
        static_cast<std::uint8_t>(parse_hex(columns[6])),
        static_cast<std::uint8_t>(parse_hex(columns[7])),
        static_cast<std::uint8_t>(parse_hex(columns[8])),
        static_cast<std::uint8_t>(parse_hex(columns[9])),
        static_cast<std::uint8_t>(parse_hex(columns[10])),
    });
  }
  return vectors;
}

}  // namespace special_action_selection_test_support
