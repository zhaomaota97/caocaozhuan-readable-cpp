#pragma once

#include <caocao/native/action_panel_render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_render_test_support {

struct Vector {
  std::string name;
  std::uint8_t selector = 0;
  std::uint8_t mode = 0;
  std::uint8_t state = 0;
  std::uint16_t coordinates = 0;
  std::uint32_t flag604 = 0;
  std::uint32_t unit = 0;
  std::uint8_t random = 0;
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
    std::array<std::string, 8> fields{};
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
        static_cast<std::uint8_t>(std::stoul(fields[3], nullptr, 16)),
        static_cast<std::uint16_t>(std::stoul(fields[4], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[6], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[7], nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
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

inline void __fastcall attack(void*, void*) noexcept {
  event("attack");
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  const auto value = context().vector->state;
  event("state:" + hex8(value));
  return value;
}

inline void __cdecl select(std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select:" + hex8(unit) + ':' + hex8(mode));
}

inline void __fastcall special(
    void*, void*, std::uint32_t index) noexcept {
  event("special:" + hex32(index));
}

inline void __fastcall store(
    void*, void*, std::uint32_t value) noexcept {
  event("store:" + hex8(value));
}

inline std::uintptr_t __fastcall coordinates(const void*, void*) noexcept {
  event("coordinates");
  return reinterpret_cast<std::uintptr_t>(context().coordinates.data());
}

inline void __fastcall follow(
    void*, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept {
  event("follow:" + hex8(x) + ':' + hex8(y) + ':' + hex8(unit));
}

inline std::uint8_t __cdecl random(std::uint32_t threshold) noexcept {
  const auto value = context().vector->random;
  event("random:" + hex32(threshold) + ':' + hex8(value));
  return value;
}

inline void __cdecl format(std::uint8_t* output, std::uint32_t unit) noexcept {
  static constexpr char kText[] = "hook-text";
  for (std::size_t index = 0; index < sizeof(kText); ++index)
    output[index] = static_cast<std::uint8_t>(kText[index]);
  event("format:" + hex32(unit));
}

inline void __fastcall refresh(const void*, void*) noexcept {
  event("refresh");
}

inline void __cdecl restore(
    const std::uint8_t* text, std::uint32_t unit) noexcept {
  std::string value(reinterpret_cast<const char*>(text));
  event("restore:" + value + ':' + hex32(unit));
}

inline void __fastcall finish(void*, void*) noexcept {
  event("finish");
}

inline void store_u32(
    std::uint8_t* object, std::size_t offset, std::uint32_t value) {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.receiver.fill(0xA5);
  current.receiver[0] = vector.mode;
  current.receiver[1] = 0x5A;
  current.receiver[0x10] = vector.selector;
  store_u32(current.receiver.data(), 0x04, vector.unit);
  store_u32(current.receiver.data(), 0x0C, 0x004A1000U);
  store_u32(current.receiver.data(), 0x604, vector.flag604);
  current.coordinates[0] = static_cast<std::uint8_t>(vector.coordinates);
  current.coordinates[1] = static_cast<std::uint8_t>(
      vector.coordinates >> 8U);

  caocao::native::action_panel_render_dependencies() = {
      &attack,
      &state,
      &select,
      &special,
      &store,
      &coordinates,
      &follow,
      &random,
      &format,
      &refresh,
      &restore,
      &finish,
  };
  caocao::native::render_action_panel_default_render_slot_2(
      current.receiver.data(), nullptr);
  caocao::native::reset_action_panel_render_dependencies();

  return "name=" + vector.name + " byte1=" +
      hex8(current.receiver[1]) + " events=" + current.events;
}

}  // namespace action_panel_render_test_support
