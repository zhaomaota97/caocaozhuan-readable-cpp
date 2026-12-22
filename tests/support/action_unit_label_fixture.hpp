#pragma once

#include <caocao/native/action_unit_label.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_label_test_support {

struct Vector {
  std::string name;
  std::int32_t unit = 0;
  bool active = false;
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
    std::array<std::string, 3> fields{};
    std::size_t start = 0U;
    for (std::size_t field = 0U; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    result.push_back({
        fields[0], static_cast<std::int32_t>(parse32(fields[1])),
        parse32(fields[2]) != 0U,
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

inline std::uint32_t __fastcall active(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004A1140U) / 0x19U) & 0xFFU;
  event("active:" + hex8(index) + ':' +
        hex8(context().vector->active ? 1U : 0U));
  return context().vector->active ? 1U : 0U;
}

inline void __cdecl format_label(char* output, std::int32_t unit) noexcept {
  event("format:" + hex32(static_cast<std::uint32_t>(unit)));
  const auto value = static_cast<std::uint32_t>(unit);
  output[0] = 'U';
  output[1] = static_cast<char>('0' + ((value >> 4U) & 0x0FU));
  output[2] = static_cast<char>('0' + (value & 0x0FU));
  output[3] = '\0';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<char, 32> output{};
  output.fill(static_cast<char>(0xA5));
  caocao::native::action_unit_label_dependencies() = {
      &active, &format_label,
  };
  caocao::native::format_action_unit_label_462174(
      output.data(), vector.unit);
  caocao::native::reset_action_unit_label_dependencies();

  std::ostringstream result;
  result << "name=" << vector.name << " events=" << current.events << "text=";
  for (std::size_t index = 0U; output[index] != '\0'; ++index) {
    result << hex8(static_cast<std::uint8_t>(output[index]));
  }
  return result.str();
}

}  // namespace action_unit_label_test_support
