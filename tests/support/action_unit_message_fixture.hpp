#pragma once

#include <caocao/native/action_unit_message.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_message_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit = 0;
  std::uint8_t class_value = 0;
  std::uint32_t random_value = 0;
  std::vector<std::uint8_t> payload;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_hex(const std::string& text) {
  std::vector<std::uint8_t> result;
  result.reserve(text.size() / 2U);
  for (std::size_t index = 0U; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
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
        fields[0], parse32(fields[1]),
        static_cast<std::uint8_t>(parse32(fields[2])),
        parse32(fields[3]), parse_hex(fields[4]),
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
  std::array<std::uint8_t, 204> record{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::size_t unit_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::size_t>(
      (address - 0x004A1B68U) / 0x48U) & 0xFFU;
}

inline std::uint8_t __fastcall class_byte(const void* record, void*) noexcept {
  event("class:" + hex8(static_cast<std::uint32_t>(unit_index(record))) +
        ':' + hex8(context().vector->class_value));
  return context().vector->class_value;
}

inline std::uint32_t __cdecl random_modulo(std::uint32_t limit) noexcept {
  event("random:" + hex32(limit));
  return context().vector->random_value;
}

inline void __cdecl load_record(
    void* destination, std::uint32_t record_index) noexcept {
  event("record:" + hex32(record_index));
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  for (std::size_t index = 0U; index < context().record.size(); ++index) {
    bytes[index] = context().record[index];
  }
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.record.fill(0U);
  for (std::size_t index = 0U;
       index < vector.payload.size() && index < current.record.size();
       ++index) {
    current.record[index] = vector.payload[index];
  }

  std::array<std::uint8_t, 512> output{};
  output.fill(0xA5U);
  caocao::native::action_unit_message_dependencies() = {
      &class_byte, &random_modulo, &load_record,
  };
  caocao::native::format_action_unit_message_40c02f(
      output.data(), vector.unit);
  caocao::native::reset_action_unit_message_dependencies();

  std::ostringstream result;
  result << "name=" << vector.name << " events=" << current.events << "text=";
  for (std::size_t index = 0U; output[index] != 0U; ++index) {
    result << hex8(output[index]);
  }
  return result.str();
}

}  // namespace action_unit_message_test_support
