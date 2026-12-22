#pragma once

#include <caocao/native/action_record_delta_display.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_delta_display_test_support {

struct Vector {
  std::string name;
  std::uint8_t current_action = 0;
  std::uint8_t class_code = 0;
  std::uint8_t receiver_index = 0;
  std::uint8_t triple_first = 0;
  std::uint8_t triple_second = 0;
  std::uint32_t validation = 0;
  std::uint32_t band = 0;
  std::array<std::uint32_t, 16> values{};
  std::array<std::uint32_t, 8> stats{};
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::size_t value_calls = 0;
  std::size_t stat_calls = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto end = text.find(separator, start);
    result.push_back(text.substr(start, end - start));
    if (end == std::string::npos) return result;
    start = end + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 10U) return {};
    const auto values = split(fields[8], ',');
    const auto stats = split(fields[9], ',');
    if (values.size() != 16U || stats.size() != 8U) return {};
    Vector vector{};
    vector.name = fields[0];
    vector.current_action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.class_code = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.receiver_index = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.triple_first = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.triple_second = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.validation = parse_hex(fields[6]);
    vector.band = parse_hex(fields[7]);
    for (std::size_t index = 0; index < values.size(); ++index) {
      vector.values[index] = parse_hex(values[index]);
    }
    for (std::size_t index = 0; index < stats.size(); ++index) {
      vector.stats[index] = parse_hex(stats[index]);
    }
    result.push_back(vector);
  }
  return result;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t action_from_entry(const void* entry) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  return static_cast<std::uint8_t>((address - 0x004A1140U) / 0x19U);
}

inline std::uint8_t __fastcall triple_first(
    const void* source, void*, std::uint32_t index) noexcept {
  event("triple-first:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex32(index & 0xFFU) + ':' +
      hex32(context().vector->triple_first));
  return context().vector->triple_first;
}

inline std::uint8_t __fastcall triple_second(
    const void* source, void*, std::uint32_t index) noexcept {
  event("triple-second:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex32(index & 0xFFU) + ':' +
      hex32(context().vector->triple_second));
  return context().vector->triple_second;
}

inline std::uint32_t __cdecl validate(
    const void* source, std::uint8_t action) noexcept {
  event("validate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex32(action) + ':' +
      hex32(context().vector->validation));
  return context().vector->validation;
}

inline std::uint32_t __fastcall band(
    const void* entry, void*) noexcept {
  event("band:" + hex32(action_from_entry(entry)) + ':' +
        hex32(context().vector->band));
  return context().vector->band;
}

inline std::uint8_t __fastcall byte2c(const void*, void*) noexcept {
  event("byte2c:0000002c");
  return 0x2CU;
}

inline std::uint32_t __cdecl value(
    std::int32_t action, std::uint8_t unit,
    std::uint32_t class_code) noexcept {
  // 0x00461E1B returns before inspecting the unit for an invalid 0xFF action.
  if (static_cast<std::uint32_t>(action) == 0xFFU) unit = 0U;
  const auto call = context().value_calls++;
  const auto result = context().vector->values[call];
  event("value:" + hex32(static_cast<std::uint32_t>(action)) + ':' +
        hex32(unit) + ':' + hex32(class_code) + ':' + hex32(result));
  return result;
}

template <std::size_t Index>
std::uint32_t __fastcall stat(const void*, void*) noexcept {
  event("stat:" + hex32(static_cast<std::uint32_t>(Index)) + ':' +
        hex32(context().vector->stats[Index]));
  return context().vector->stats[Index];
}

inline char* __fastcall format(
    const void*, void*, char* output, std::int32_t difference) noexcept {
  event("format:" + hex32(static_cast<std::uint32_t>(difference)));
  if (difference == 0) output[0] = '\0';
  else {
    char* cursor = output;
    if (difference > 0) *cursor++ = '+';
    const std::string digits = std::to_string(difference);
    std::memcpy(cursor, digits.c_str(), digits.size() + 1U);
  }
  return output;
}

inline void* __stdcall get_item(void*, std::int32_t control) noexcept {
  const auto value = static_cast<std::uintptr_t>(
      0x10000000U + static_cast<std::uint32_t>(control));
  event("item:" + hex32(control) + ':' + hex32(static_cast<std::uint32_t>(value)));
  return reinterpret_cast<void*>(value);
}

inline std::int32_t __cdecl sync_int(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t flags) noexcept {
  event("sync-int:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(dialog))) + ':' + hex32(control) + ':' +
      hex32(value) + ':' + hex32(static_cast<std::uint32_t>(flags)));
  return 1;
}

inline std::int32_t __cdecl sync_text(
    void* window, const std::uint8_t* text) noexcept {
  event("sync-text:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      std::string(reinterpret_cast<const char*>(text)));
  return 1;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.value_calls = 0;
  current.stat_calls = 0;

  std::array<std::uint8_t, 0x40> receiver{};
  const std::uint32_t source = 0x33333333U;
  const std::uint32_t dialog = 0x11111111U;
  std::memcpy(receiver.data() + 0x04, &dialog, sizeof(dialog));
  std::memcpy(receiver.data() + 0x20, &source, sizeof(source));
  receiver[0x28] = vector.receiver_index;
  const std::array<std::uint8_t, 4> record = {
      vector.current_action, 0U, vector.class_code, 0U};
  caocao::native::action_delta_display_dependencies() = {
      &triple_first,
      &triple_second,
      &validate,
      &band,
      &byte2c,
      &value,
      &stat<0>,
      &stat<1>,
      &stat<2>,
      &stat<3>,
      &stat<4>,
      &stat<5>,
      &stat<6>,
      &stat<7>,
      &format,
      &get_item,
      &sync_int,
      &sync_text,
  };
  const auto result = caocao::native::display_action_record_delta_468ebe(
      receiver.data(), nullptr, record.data());
  caocao::native::reset_action_delta_display_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace action_record_delta_display_test_support
