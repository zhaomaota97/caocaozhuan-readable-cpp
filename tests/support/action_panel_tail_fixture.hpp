#pragma once

#include <caocao/native/action_panel_tail.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_tail_test_support {

struct Vector {
  std::string name;
  std::uint8_t mode = 0;
  std::uint8_t selector = 0;
  std::uint32_t gate = 0;
  std::uint32_t class_id = 0;
  std::uint8_t action_marker = 0;
  std::uint32_t field10 = 0;
  std::uint8_t bit8 = 0;
  std::uint8_t target_marker = 0;
  std::uint8_t range_result = 0;
  std::uint16_t coordinates = 0;
};

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 11> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[2], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[3], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[4], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[5], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[6], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[7], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[8], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[9], nullptr, 16)),
        static_cast<std::uint16_t>(std::stoul(fields[10], nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t gate = 0;
  std::uint8_t selected = 0xA5;
  std::array<std::uint8_t, 0x620> receiver{};
  std::array<std::uint8_t, 2> coordinates{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t __cdecl read_global() noexcept {
  return context().gate;
}

inline void __cdecl write_global(std::uint32_t value) noexcept {
  context().gate = value;
}

inline std::uint32_t __fastcall class_id(const void*, void*) noexcept {
  const auto value = context().vector->class_id;
  event("class:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall marker(
    void*, void*, std::int32_t marker_id) noexcept {
  const auto value = marker_id == 0x28
      ? context().vector->action_marker : context().vector->target_marker;
  event("marker:" + hex8(marker_id) + ':' + hex8(value));
  return value;
}

inline std::uintptr_t __fastcall coordinates(const void*, void*) noexcept {
  event("coordinates");
  return reinterpret_cast<std::uintptr_t>(context().coordinates.data());
}

inline std::uint8_t* __fastcall copy(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy:" + hex8(source[0]) + ':' + hex8(source[1]));
  return destination;
}

inline std::uint8_t __fastcall variant(const void*, void*) noexcept {
  event("variant");
  return 0x5AU;
}

inline void __cdecl store_selected(std::uint8_t value) noexcept {
  context().selected = value;
}

inline std::uint32_t __fastcall field10(const void*, void*) noexcept {
  const auto value = context().vector->field10;
  event("field:" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall bits(
    const void*, void*, std::uint32_t mask) noexcept {
  const auto value = context().vector->bit8;
  event("bits:" + hex32(mask) + ':' + hex8(value));
  return value;
}

inline std::uint8_t __fastcall range(
    const void*, void*, const std::uint8_t* position, std::uint32_t variant,
    std::uint8_t flags, std::uint8_t blocked) noexcept {
  const auto value = context().vector->range_result;
  event("range:" + hex8(position[0]) + ':' + hex8(position[1]) + ':' +
        hex32(variant) + ':' + hex8(flags) + ':' + hex8(blocked) + ':' +
        hex8(value));
  return value;
}

inline void __cdecl select(std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select:" + hex8(unit) + ':' + hex8(mode));
}

inline void __fastcall run(
    void*, void*, std::uint8_t unit, std::uint8_t mode) noexcept {
  event("run:" + hex8(unit) + ':' + hex8(mode));
}

inline void store_u32(
    std::uint8_t* object, std::size_t offset, std::uint32_t value) {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run_vector(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.gate = vector.gate;
  current.selected = 0xA5;
  current.receiver.fill(0xA5);
  current.receiver[0] = vector.mode;
  current.receiver[1] = 0x5A;
  current.receiver[0x10] = vector.selector;
  store_u32(current.receiver.data(), 0x08, 0x004A2000U);
  current.coordinates[0] = static_cast<std::uint8_t>(vector.coordinates);
  current.coordinates[1] = static_cast<std::uint8_t>(
      vector.coordinates >> 8U);

  caocao::native::action_panel_tail_dependencies() = {
      &read_global,
      &write_global,
      &class_id,
      &marker,
      &coordinates,
      &copy,
      &variant,
      &store_selected,
      &field10,
      &bits,
      &range,
      &select,
      &run,
  };
  caocao::native::finish_action_panel_40639a(
      current.receiver.data(), nullptr);
  caocao::native::reset_action_panel_tail_dependencies();

  return "name=" + vector.name + " byte1=" +
      hex8(current.receiver[1]) + " gate=" + hex32(current.gate) +
      " selected=" + hex8(current.selected) + " events=" + current.events;
}

}  // namespace action_panel_tail_test_support
