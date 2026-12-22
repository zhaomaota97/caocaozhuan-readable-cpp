#pragma once

#include <caocao/native/action_selection_weight.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_selection_weight_test_support {

struct Vector {
  std::string name;
  std::uint32_t slot_index{0};
  std::uint32_t action_type{0};
  std::uint32_t unit_selector{0};
  std::uint32_t unit_index{0};
  std::uint32_t second_unit_index{0};
  std::uint32_t class_byte{0};
  std::uint32_t acting_byte{0};
  std::uint32_t selected_byte{0};
  std::uint32_t predicate_result{0};
  std::uint32_t slot_value{0};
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
    vector.slot_index = parse_hex(field(line, 1));
    vector.action_type = parse_hex(field(line, 2));
    vector.unit_selector = parse_hex(field(line, 3));
    vector.unit_index = parse_hex(field(line, 4));
    vector.second_unit_index = parse_hex(field(line, 5));
    vector.class_byte = parse_hex(field(line, 6));
    vector.acting_byte = parse_hex(field(line, 7));
    vector.selected_byte = parse_hex(field(line, 8));
    vector.predicate_result = parse_hex(field(line, 9));
    vector.slot_value = parse_hex(field(line, 10));
    vector.score = parse_hex(field(line, 11));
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
inline std::string events;
inline std::uint32_t identity_calls = 0;
constexpr std::uint32_t kActionPointer = 0x12340000U;

inline std::uint32_t unit_record_address() {
  return 0x004B2C50U + (current->unit_selector & 0xFFU) * 0x24U;
}

inline std::uint32_t class_record_address() {
  return 0x004AF4C0U + (current->action_type & 0xFFU) * 0x46U;
}

inline std::uint32_t selected_record_address(std::uint32_t identity) {
  return 0x004A1B68U + identity * 0x48U;
}

inline std::uint8_t __cdecl record_byte(const void* record) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  if (address == kActionPointer) {
    events += "record:00000001:" + hex32(current->acting_byte & 0xFFU) + ';';
    return static_cast<std::uint8_t>(current->acting_byte);
  }
  events += "record:" + hex32(address) + ':' +
            hex32(current->selected_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->selected_byte);
}

inline std::uint32_t __cdecl identity(const void* record) noexcept {
  const auto value = identity_calls == 0 ? current->unit_index
                                         : current->second_unit_index;
  events += "identity:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(value) + ';';
  ++identity_calls;
  return value;
}

inline std::uint8_t __cdecl class_byte(const void* record) noexcept {
  events += "class:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->class_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->class_byte);
}

inline std::uint32_t __cdecl predicate(const void* record) noexcept {
  events += "predicate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->predicate_result) + ';';
  return current->predicate_result;
}

inline std::uint8_t __fastcall score(
    const void* record, void*) noexcept {
  events += "score:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->score & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->score);
}

inline void store_u32(std::uint8_t* address, std::uint32_t value) {
  address[0] = static_cast<std::uint8_t>(value);
  address[1] = static_cast<std::uint8_t>(value >> 8U);
  address[2] = static_cast<std::uint8_t>(value >> 16U);
  address[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  identity_calls = 0;
  std::vector<std::uint8_t> object(0x600U);
  object[0] = static_cast<std::uint8_t>(vector.action_type);
  object[0x0C] = static_cast<std::uint8_t>(vector.unit_selector);
  store_u32(object.data() + 4U, kActionPointer);
  store_u32(object.data() + 0x84U +
                (vector.slot_index & 0xFFU) * 4U, vector.slot_value);
  caocao::native::action_selection_weight_dependencies() = {
      &record_byte,
      &identity,
      &class_byte,
      &predicate,
      &score,
  };
  const auto result = caocao::native::action_selection_weight_4213a3(
      object.data(), nullptr, vector.slot_index);
  caocao::native::reset_action_selection_weight_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace action_selection_weight_test_support
