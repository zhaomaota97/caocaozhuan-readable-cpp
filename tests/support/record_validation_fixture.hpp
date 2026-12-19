#pragma once

#include <caocao/native/record_validation.hpp>

#include <array>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace record_validation_test_support {
namespace detail {

constexpr std::uintptr_t kSmallRecordBase = 0x004A1140U;
constexpr std::uintptr_t kSmallRecordStride = 0x19U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kTypeValueBase = 0x004AF4C0U;
constexpr std::uintptr_t kTypeValueStride = 0x46U;

struct Entry {
  std::uint8_t byte_11 = 0;
  std::uint8_t byte_14 = 0;
  std::uint8_t byte_15 = 0;
  std::uint8_t byte_16 = 0;
  std::uint8_t early = 0;
};

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t marker = 0;
  std::array<std::uint8_t, 3> triple{};
  std::array<Entry, 0x68> entries{};
  std::uint32_t unit = 0;
  std::uint8_t action = 0;
  std::int32_t show_message = 0;
  std::uint32_t index = 0;
  std::uint32_t field_10 = 0;
  std::uint8_t direction = 0;
  std::uint8_t has_marker = 0;
  std::uint8_t marker_value = 0;
  std::uint8_t search_match = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::ostringstream events;
  std::uint32_t entry_11_calls = 0;
  std::uint32_t entry_15_calls = 0;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::array<std::uint8_t, 3> parse_triple(const std::string& text) {
  const auto fields = split(text, ',');
  if (fields.size() != 3) throw std::runtime_error("invalid triple: " + text);
  return {
      static_cast<std::uint8_t>(parse_number(fields[0])),
      static_cast<std::uint8_t>(parse_number(fields[1])),
      static_cast<std::uint8_t>(parse_number(fields[2]))};
}

inline std::array<Entry, 0x68> parse_entries(const std::string& text) {
  std::array<Entry, 0x68> entries{};
  if (text == "-") return entries;
  for (const auto& record : split(text, ';')) {
    const auto fields = split(record, ':');
    if (fields.size() != 6) {
      throw std::runtime_error("invalid table entry: " + record);
    }
    const auto index = parse_number(fields[0]);
    if (index >= entries.size()) {
      throw std::runtime_error("table entry index is out of range");
    }
    entries[index] = {
        static_cast<std::uint8_t>(parse_number(fields[1])),
        static_cast<std::uint8_t>(parse_number(fields[2])),
        static_cast<std::uint8_t>(parse_number(fields[3])),
        static_cast<std::uint8_t>(parse_number(fields[4])),
        static_cast<std::uint8_t>(parse_number(fields[5]))};
  }
  return entries;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 14) {
      throw std::runtime_error("malformed vector row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.marker = static_cast<std::int32_t>(parse_number(fields[2]));
    vector.triple = parse_triple(fields[3]);
    vector.entries = parse_entries(fields[4]);
    vector.unit = parse_number(fields[5]);
    vector.action = static_cast<std::uint8_t>(parse_number(fields[6]));
    vector.show_message = static_cast<std::int32_t>(parse_number(fields[7]));
    vector.index = parse_number(fields[8]);
    vector.field_10 = parse_number(fields[9]);
    vector.direction = static_cast<std::uint8_t>(parse_number(fields[10]));
    vector.has_marker = static_cast<std::uint8_t>(parse_number(fields[11]));
    vector.marker_value = static_cast<std::uint8_t>(parse_number(fields[12]));
    vector.search_match = static_cast<std::uint8_t>(parse_number(fields[13]));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t entry_index(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  const auto local = reinterpret_cast<std::uintptr_t>(
      active->vector->entries.data());
  if (value >= local && value < local + sizeof(Entry) * 0x68U) {
    return static_cast<std::uint32_t>(
        (value - local) / sizeof(Entry));
  }
  if (value >= kSmallRecordBase &&
      value < kSmallRecordBase + kSmallRecordStride * 0x68U) {
    return static_cast<std::uint32_t>(
        (value - kSmallRecordBase) / kSmallRecordStride);
  }
  return 0xFFFFFFFFU;
}

inline const Entry& entry(std::uint32_t index) {
  return active->vector->entries[index];
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline std::uint8_t __fastcall triple_byte(
    const void*, void*, std::uint32_t index) noexcept {
  const auto value = index < 3U ? active->vector->triple[index] : 0;
  event("triple:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall early_state(
    const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  const auto value = index < 0x68U ? entry(index).early : 0;
  event("early:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint32_t __fastcall object_field_00(
    const void* pointer, void*) noexcept {
  const auto unit = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(pointer) - kUnitRecordBase) /
      kUnitRecordStride);
  event("field00:" + hex8(unit) + ":" + hex8(active->vector->index));
  return active->vector->index;
}

inline std::uint32_t __fastcall object_field_10(
    const void* pointer, void*) noexcept {
  const auto unit = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(pointer) - kUnitRecordBase) /
      kUnitRecordStride);
  event("field10:" + hex8(unit) + ":" + hex8(active->vector->field_10));
  return active->vector->field_10;
}

inline std::uint8_t __fastcall direction_entry(
    const void*, void*) noexcept {
  event("direction:" + hex8(active->vector->direction));
  return active->vector->direction;
}

inline std::uint32_t __fastcall marker_present(
    void*, void*, std::int32_t marker) noexcept {
  event("marker_present:" + hex8(static_cast<std::uint32_t>(marker)) +
        ":" + hex8(active->vector->has_marker));
  return active->vector->has_marker;
}

inline std::uint8_t __fastcall marker_value(
    void*, void*, std::int32_t marker) noexcept {
  event("marker_value:" + hex8(static_cast<std::uint32_t>(marker)) +
        ":" + hex8(active->vector->marker_value));
  return active->vector->marker_value;
}

inline std::uint8_t __fastcall entry_byte_11(
    const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  if (active->vector->operation == "validate") {
    ++active->entry_11_calls;
    return index == active->vector->search_match ? 0x32U : 0U;
  }
  const auto value = index < 0x68U ? entry(index).byte_11 : 0;
  event("entry11:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall entry_byte_14(
    const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  const auto value = index < 0x68U ? entry(index).byte_14 : 0;
  event("entry14:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall entry_byte_15(
    const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  if (active->vector->operation == "validate") {
    ++active->entry_15_calls;
    return index == active->vector->search_match
               ? active->vector->action : 0U;
  }
  const auto value = index < 0x68U ? entry(index).byte_15 : 0;
  event("entry15:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall entry_byte_16(
    const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  const auto value = index < 0x68U ? entry(index).byte_16 : 0;
  event("entry16:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uintptr_t __fastcall identity(
    const void* pointer, void*) noexcept {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  if (value >= kTypeValueBase) {
    event("identity:type:" +
          hex8(static_cast<std::uint32_t>(
              (value - kTypeValueBase) / kTypeValueStride)));
  } else {
    event("identity:entry:" + hex8(entry_index(pointer)));
  }
  return value;
}

inline const char* message_name(const char* format) noexcept {
  constexpr char kRequiresBytes[] =
      "\xCA\xB9\xD3\xC3%s\xD0\xE8\xD2\xAA%s\xA1\xA3";
  if (std::strcmp(format,
      "\xD4\xDA\xB6\xF1\xC1\xD3\xCC\xEC\xC6\xF8\xCA\xB1\xCE\xDE\xB7"
      "\xA8\xCA\xB9\xD3\xC3\xA1\xA3") == 0) return "weather";
  if (std::strcmp(format, "\xA3\xC8\xA3\xD0\xB2\xBB\xD7\xE3\xA1\xA3") == 0) {
    return "hp";
  }
  if (std::strcmp(format, kRequiresBytes) == 0) return "requires";
  if (std::strcmp(format,
      "\xD6\xBB\xC4\xDC\xD4\xDA\xB6\xF1\xC1\xD3\xCC\xEC\xC6\xF8\xCA\xB1"
      "\xCA\xB9\xD3\xC3\xA1\xA3") == 0) return "bad_weather";
  if (std::strcmp(format,
      "\xD6\xBB\xC4\xDC\xD4\xDA\xC7\xE7\xCC\xEC\xCA\xB1\xCA\xB9\xD3\xC3"
      "\xA1\xA3") == 0) return "sunny";
  if (std::strcmp(format,
      "\xD6\xBB\xC4\xDC\xD4\xDA\xD2\xF5\xCC\xEC\xCA\xB1\xCA\xB9\xD3\xC3"
      "\xA1\xA3") == 0) return "cloudy";
  return "unknown";
}

inline std::uint32_t __cdecl message(
    std::int32_t level, const char* format, ...) noexcept {
  const auto name = message_name(format);
  event("message:" + std::string(name) + ":" +
        hex8(static_cast<std::uint32_t>(level)));
  if (std::strcmp(name, "requires") == 0) {
    va_list arguments;
    va_start(arguments, format);
    const auto* type_text = va_arg(arguments, const char*);
    const auto* entry_text = va_arg(arguments, const char*);
    va_end(arguments);
    const auto type = (reinterpret_cast<std::uintptr_t>(type_text) -
                       kTypeValueBase) / kTypeValueStride;
    event("message_type:" + hex8(static_cast<std::uint32_t>(type)));
    event("message_entry:" + hex8(entry_index(entry_text)));
  }
  return 1;
}

inline void install_dependencies() {
  caocao::native::reset_record_validation_dependencies();
  auto& hooks = caocao::native::record_validation_dependencies();
  hooks.object_field_00 = &object_field_00;
  hooks.object_field_10 = &object_field_10;
  hooks.direction_entry = &direction_entry;
  hooks.marker_present = &marker_present;
  hooks.marker_value = &marker_value;
  hooks.triple_byte = &triple_byte;
  hooks.entry_byte_11 = &entry_byte_11;
  hooks.entry_byte_14 = &entry_byte_14;
  hooks.entry_byte_15 = &entry_byte_15;
  hooks.entry_byte_16 = &entry_byte_16;
  hooks.early_state = &early_state;
  hooks.identity = &identity;
  hooks.message = &message;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();

  std::array<std::uint8_t, 0x40> record{};
  record[0x2E] = vector.triple[0];
  record[0x2F] = vector.triple[1];
  record[0x30] = vector.triple[2];

  std::uint32_t result = 0;
  if (vector.operation == "has") {
    result = record_has_marker_407a09(record.data(), nullptr, vector.marker);
  } else if (vector.operation == "value") {
    result = record_marker_value_407af2(
        record.data(), nullptr, vector.marker);
  } else if (vector.operation == "validate") {
    result = validate_record_action_41fec9(
        vector.action, vector.unit, vector.show_message);
  } else {
    throw std::runtime_error("unknown record-validation operation");
  }

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " entry11_calls=" << detail::hex8(state.entry_11_calls)
         << " entry15_calls=" << detail::hex8(state.entry_15_calls)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_record_validation_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace record_validation_test_support
