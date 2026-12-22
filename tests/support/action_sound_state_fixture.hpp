#pragma once

#include <caocao/native/action_sound_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_sound_state_test_support {

struct Vector {
  std::string name;
  std::uint8_t sound = 0;
  std::uint8_t unit = 0;
  std::uint8_t definition_code = 0;
  std::uint32_t action_class = 0;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::size_t start = 0U;
    for (std::size_t field = 0U; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(parse32(fields[1])),
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint8_t>(parse32(fields[3])),
        parse32(fields[4]),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  const auto* const bytes =
      static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t __fastcall definition_code(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004A1140U) / 0x19U) & 0xFFU;
  const auto value = context().vector->definition_code;
  event("definition:" + hex8(index) + ':' + hex8(value));
  return value;
}

inline std::uint32_t __fastcall action_class(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004B2C50U) / 0x24U);
  const auto value = context().vector->action_class;
  event("class:" + hex32(index) + ':' + hex32(value));
  return value;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 0x20> state{};
  state.fill(0xA5U);

  caocao::native::action_sound_state_dependencies() = {
      &definition_code, &action_class,
  };
  caocao::native::initialize_action_sound_state_41dbbc(
      state.data(), nullptr, vector.sound, vector.unit);
  caocao::native::reset_action_sound_state_dependencies();

  return "name=" + vector.name +
      " sound=" + hex8(state[0]) +
      " code=" + hex8(state[1]) +
      " unit=" + hex8(state[2]) +
      " unit_record=" + hex32(load_u32(state.data(), 0x04U)) +
      " action_record=" + hex32(load_u32(state.data(), 0x0CU)) +
      " definition=" + hex32(load_u32(state.data(), 0x14U)) +
      " c18=" + hex8(state[0x18U]) +
      " c1c=" + hex32(load_u32(state.data(), 0x1CU)) +
      " events=" + current.events;
}

}  // namespace action_sound_state_test_support
