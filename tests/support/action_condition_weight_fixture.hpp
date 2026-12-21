#pragma once

#include <caocao/native/action_condition_weight.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_condition_weight_test_support {

struct Vector {
  std::string name;
  std::uint32_t action_type{0};
  std::uint32_t selected_index{0};
  std::uint32_t gate{0};
  std::uint32_t class_byte{0};
  std::uint32_t action_byte{0};
  std::uint32_t condition_class{0};
  std::uint32_t acting_byte{0};
  std::uint32_t unit_index{0};
  std::uint32_t selected_byte{0};
  std::uint32_t score{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    Vector vector;
    vector.name = field(line, 0);
    vector.action_type = parse_hex(field(line, 1));
    vector.selected_index = parse_hex(field(line, 2));
    vector.gate = parse_hex(field(line, 3));
    vector.class_byte = parse_hex(field(line, 4));
    vector.action_byte = parse_hex(field(line, 5));
    vector.condition_class = parse_hex(field(line, 6));
    vector.acting_byte = parse_hex(field(line, 7));
    vector.unit_index = parse_hex(field(line, 8));
    vector.selected_byte = parse_hex(field(line, 9));
    vector.score = parse_hex(field(line, 10));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline const void* current_object = nullptr;
inline std::string events;
constexpr std::uint32_t kActionPointer = 0x12340000U;

inline std::uint32_t record_address(std::uint32_t index) {
  return 0x004B2C50U + (index & 0xFFU) * 0x24U;
}

inline std::uint32_t selected_address(std::uint32_t index) {
  return 0x004A1B68U + index * 0x48U;
}

inline std::uint8_t __cdecl class_byte(const void* record) noexcept {
  events += "class:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->class_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->class_byte);
}

inline std::uint8_t __cdecl action_byte(const void* record) noexcept {
  events += "action:00000001:" +
      hex32(current->action_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->action_byte);
}

inline std::uint32_t __cdecl condition_class(std::uint32_t value) noexcept {
  events += "condition:" + hex32(value) + ':' +
            hex32(current->condition_class & 0xFFU) + ';';
  return current->condition_class;
}

inline std::uint8_t __cdecl record_byte(const void* record) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto value = address == kActionPointer ? current->acting_byte
                                                : current->selected_byte;
  events += "record:" + hex32(address) + ':' + hex32(value & 0xFFU) + ';';
  return static_cast<std::uint8_t>(value);
}

inline std::uint32_t __cdecl identity(const void* record) noexcept {
  events += "identity:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->unit_index) + ';';
  return current->unit_index;
}

inline std::uint8_t __fastcall score(
    const void* action_record, void* owner) noexcept {
  events += "score:00000001:" +
      hex32(owner == current_object ? 1U : 0U) + ':' +
      hex32(current->score & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->score);
}

inline void store_u32(std::uint8_t* address, std::uint32_t value) {
  address[0] = static_cast<std::uint8_t>(value);
  address[1] = static_cast<std::uint8_t>(value >> 8U);
  address[2] = static_cast<std::uint8_t>(value >> 16U);
  address[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline void install_dependencies() {
  caocao::native::action_condition_weight_dependencies() = {
      &class_byte,
      &action_byte,
      &condition_class,
      &record_byte,
      &identity,
      &score,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::vector<std::uint8_t> object(0x4B0U);
  object[0] = static_cast<std::uint8_t>(vector.action_type);
  object[0x0C] = static_cast<std::uint8_t>(vector.selected_index);
  store_u32(object.data() + 4U, kActionPointer);
  store_u32(object.data() + 0x4A8U, vector.gate);
  current_object = object.data();
  install_dependencies();
  const auto result = caocao::native::action_condition_weight_42128b(
      object.data(), nullptr);
  caocao::native::reset_action_condition_weight_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace action_condition_weight_test_support
