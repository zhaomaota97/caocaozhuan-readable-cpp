#pragma once

#include <caocao/native/action_sound_result.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_sound_result_test_support {

struct Vector {
  std::string name;
  std::uint8_t sound = 0;
  std::uint8_t unit = 0;
  std::uint32_t result = 0;
  std::uint8_t initial_bits = 0;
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
        parse32(fields[3]),
        static_cast<std::uint8_t>(parse32(fields[4])),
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

inline std::uint32_t __fastcall dispatch(
    void* state, void*, std::uint8_t sound, std::uint8_t unit,
    std::int32_t mode, std::int32_t restart) noexcept {
  event(std::string("state:") +
        (reinterpret_cast<std::uintptr_t>(state) == 0x00497750U ? "1" : "0"));
  event("dispatch:" + hex8(sound) + ':' + hex8(unit) + ':' +
        hex32(static_cast<std::uint32_t>(mode)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
  return context().vector->result;
}

inline void __fastcall set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  event(std::string("bits:") +
        (reinterpret_cast<std::uintptr_t>(object) == 0U ? "null" : "object") +
        ':' + hex32(bits));
  static_cast<std::uint8_t*>(object)[0x0D] |=
      static_cast<std::uint8_t>(bits);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 0x20> object{};
  object[4] = vector.unit;
  object[0x0D] = vector.initial_bits;
  caocao::native::action_sound_result_dependencies() = {
      &dispatch, &set_bits,
  };
  caocao::native::mark_action_sound_result_43dda8(
      object.data(), nullptr, vector.sound);
  caocao::native::reset_action_sound_result_dependencies();
  return "name=" + vector.name + " bits=" + hex8(object[0x0D]) +
      " events=" + current.events;
}

}  // namespace action_sound_result_test_support
