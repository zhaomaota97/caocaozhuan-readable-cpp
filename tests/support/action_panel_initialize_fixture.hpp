#pragma once

#include <caocao/native/action_panel_initialize.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_initialize_test_support {

struct Vector {
  std::string name;
  std::uint8_t acting = 0;
  std::uint8_t target = 0;
  std::uint32_t class_id = 0;
  std::uint16_t coordinates = 0;
  std::uint8_t special = 0;
  std::uint32_t state_zero = 0;
  std::uint32_t class_below = 0;
  std::uint16_t expanded = 0;
};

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
    std::array<std::string, 9> fields{};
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
        static_cast<std::uint16_t>(std::stoul(fields[4], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[5], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[6], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[7], nullptr, 16)),
        static_cast<std::uint16_t>(std::stoul(fields[8], nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x700> receiver{};
  std::array<std::uint8_t, 2> coordinates{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t selector_from_record(const void* record) {
  return static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x004B2C50U) / 0x24U) & 0xFFU;
}

inline std::uint32_t __fastcall unit_class(const void* record, void*) noexcept {
  const auto selector = selector_from_record(record);
  event("class:" + hex32(selector) + ':' + hex32(context().vector->class_id));
  return context().vector->class_id;
}

inline std::uintptr_t __fastcall coordinates(const void* record, void*) noexcept {
  auto& current = context();
  const auto selector = selector_from_record(record);
  const auto pair = current.vector->coordinates;
  current.coordinates[0] = static_cast<std::uint8_t>(pair);
  current.coordinates[1] = static_cast<std::uint8_t>(pair >> 8U);
  event("coordinates:" + hex32(selector) + ':' + hex32(pair));
  return reinterpret_cast<std::uintptr_t>(current.coordinates.data());
}

inline std::uint8_t* __fastcall copy(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy:" + hex32(source[0]) + ':' + hex32(source[1]));
  return destination;
}

inline std::uint8_t __fastcall special(const void* record, void*) noexcept {
  const auto action_class = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x004A1B68U) / 0x48U);
  const auto value = context().vector->special;
  event("special:" + hex32(action_class) + ':' + hex32(value));
  return value;
}

inline void __cdecl fill(
    std::uint8_t* output, std::uint32_t count, std::uint8_t value) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(output) -
      reinterpret_cast<std::uintptr_t>(context().receiver.data()));
  std::memset(output, value, count);
  event("fill:" + hex32(offset) + ':' + hex32(count) + ':' + hex32(value));
}

inline std::uint8_t* __fastcall expand(
    const void*, void*, std::uint32_t unit, std::uint8_t flag,
    std::uint8_t* output, std::uint8_t mode, std::uint8_t first,
    std::uint8_t second) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(output) -
      reinterpret_cast<std::uintptr_t>(context().receiver.data()));
  const auto pair = context().vector->expanded;
  output[0] = static_cast<std::uint8_t>(pair);
  output[1] = static_cast<std::uint8_t>(pair >> 8U);
  event("expand:" + hex32(unit & 0xFFU) + ':' + hex32(flag) + ':' +
        hex32(offset) + ':' + hex32(mode) + ':' + hex32(first) + ':' +
        hex32(second));
  return output;
}

inline std::uint32_t __fastcall state_zero(const void* record, void*) noexcept {
  const auto selector = selector_from_record(record);
  const auto value = context().vector->state_zero;
  event("state:" + hex32(selector) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall class_below(const void* record, void*) noexcept {
  const auto selector = selector_from_record(record);
  const auto value = context().vector->class_below;
  event("below:" + hex32(selector) + ':' + hex32(value));
  return value;
}

inline void __fastcall store(void*, void*, std::uint32_t value) noexcept {
  event("store:" + hex32(value));
}

inline std::uint32_t load_u32(const std::uint8_t* bytes, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, bytes + offset, sizeof(value));
  return value;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.receiver.fill(0xA5);

  caocao::native::action_panel_initialize_dependencies() = {
      &unit_class,
      &coordinates,
      &copy,
      &special,
      &fill,
      &expand,
      &state_zero,
      &class_below,
      &store,
  };
  caocao::native::initialize_action_panel_4061fc(
      current.receiver.data(), nullptr, vector.acting, vector.target);
  caocao::native::reset_action_panel_initialize_dependencies();

  const auto& bytes = current.receiver;
  return "name=" + vector.name + " fields=" + hex32(bytes[0]) + ':' +
      hex32(bytes[1]) + ':' + hex32(load_u32(bytes.data(), 4)) + ':' +
      hex32(load_u32(bytes.data(), 0xC)) + ':' + hex32(bytes[0x424]) + ':' +
      hex32(bytes[0x425]) + ':' + hex32(bytes[0x426]) + ':' +
      hex32(bytes[0x10]) + ':' + hex32(bytes[0x11]) + ':' +
      hex32(bytes[0x12]) + ':' + hex32(bytes[0x83]) + ':' +
      hex32(bytes[0x84]) + ':' + hex32(bytes[0x253]) + ':' +
      hex32(bytes[0x254]) + ':' + hex32(load_u32(bytes.data(), 0x428)) + ':' +
      hex32(load_u32(bytes.data(), 0x42C)) + ':' +
      hex32(bytes[0x430]) + ':' + hex32(bytes[0x4A3]) + ':' +
      hex32(load_u32(bytes.data(), 0x600)) + ':' +
      hex32(load_u32(bytes.data(), 0x604)) + ':' +
      hex32(load_u32(bytes.data(), 0x60C)) + ':' +
      hex32(load_u32(bytes.data(), 0x610)) + " events=" + current.events;
}

}  // namespace action_panel_initialize_test_support
