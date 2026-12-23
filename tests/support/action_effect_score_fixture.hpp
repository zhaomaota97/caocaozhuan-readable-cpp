#pragma once

#include <caocao/native/action_effect_score.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_effect_score_test_support {

struct Vector {
  std::string name;
  std::uint32_t action_type{0};
  std::uint32_t selected_index{0};
  std::uint32_t selector{0};
  std::uint32_t gate{0};
  std::uint32_t class_byte{0};
  std::uint32_t action_byte{0};
  std::uint32_t selected_byte{0};
  std::uint32_t kind{0};
  std::uint32_t unit_identity{0};
  std::uint32_t unit_attack{0};
  std::uint32_t available{0};
  std::uint32_t score{0};
  std::uint32_t special_word{0};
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
    vector.selector = parse_hex(field(line, 3));
    vector.gate = parse_hex(field(line, 4));
    vector.class_byte = parse_hex(field(line, 5));
    vector.action_byte = parse_hex(field(line, 6));
    vector.selected_byte = parse_hex(field(line, 7));
    vector.kind = parse_hex(field(line, 8));
    vector.unit_identity = parse_hex(field(line, 9));
    vector.unit_attack = parse_hex(field(line, 10));
    vector.available = parse_hex(field(line, 11));
    vector.score = parse_hex(field(line, 12));
    vector.special_word = parse_hex(field(line, 13));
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
inline const void* current_action_record = nullptr;
inline const void* current_selected_record = nullptr;
inline std::string events;
constexpr std::uint32_t kActionPointer = 0x12340000U;
constexpr std::uint32_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kActionRecords = 0x004A1B68U;
constexpr std::uint32_t kSpecialState = 0x00492F90U;

inline std::uint8_t __cdecl class_byte(const void* record) noexcept {
  events += "class:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->class_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->class_byte);
}

inline std::uint8_t __cdecl record_byte(const void* record) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto value = record == current_action_record
                         ? current->action_byte
                         : current->selected_byte;
  events += "record:" + hex32(address) + ':' + hex32(value & 0xFFU) + ';';
  return static_cast<std::uint8_t>(value);
}

inline std::uint32_t __cdecl unit_identity(const void* record) noexcept {
  events += "identity:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->unit_identity) + ';';
  return current->unit_identity;
}

inline std::uint8_t __cdecl action_kind(std::uint32_t action_type) noexcept {
  events += "kind:" + hex32(action_type & 0xFFU) + ':' +
            hex32(current->kind & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->kind);
}

inline std::uint32_t __cdecl unit_attack(const void* record) noexcept {
  events += "attack:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->unit_attack) + ';';
  return current->unit_attack;
}

inline std::uint8_t __fastcall score(
    const void* action_record, void* owner) noexcept {
  events += "score:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(action_record))) + ':' +
      hex32(owner == current_object ? 1U : 0U) + ':' +
      hex32(current->score & 0xFFU) + ';';
  return static_cast<std::uint8_t>(current->score);
}

inline std::uint16_t __cdecl special_state_word(const void* state) noexcept {
  events += "state:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(state))) + ':' +
      hex32(current->special_word & 0xFFFFU) + ';';
  return static_cast<std::uint16_t>(current->special_word);
}

inline std::uint32_t __cdecl saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  events += "subtract:" + hex32(first) + ':' + hex32(second) + ';';
  return first > second ? first - second : 0U;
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
  std::vector<std::uint8_t> object(0x4B0U);
  object[0] = static_cast<std::uint8_t>(vector.action_type);
  object[0x0C] = static_cast<std::uint8_t>(vector.selected_index);
  store_u32(object.data() + 4U, kActionPointer);
  store_u32(object.data() + 0x4A8U, vector.gate);
  store_u32(object.data() + 0x84U + (vector.selector & 0xFFU) * 4U,
            vector.available);
  current_object = object.data();
  current_action_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kActionPointer));
  current_selected_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kActionRecords + vector.unit_identity * 0x48U));
  caocao::native::action_effect_score_dependencies() = {
      &class_byte, &record_byte, &unit_identity, &action_kind,
      &unit_attack, &score, &special_state_word, &saturating_subtract};
  const auto result = caocao::native::calculate_action_effect_score(
      object.data(), nullptr, vector.selector);
  caocao::native::reset_action_effect_score_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace action_effect_score_test_support
