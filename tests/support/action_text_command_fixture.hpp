#pragma once

#include <caocao/native/action_text_command_dispatch.hpp>
#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_text_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0U;
  std::uint32_t source = 0U;
  std::uint32_t validated_identity = 0U;
  std::uint32_t parsed_number = 0U;
  std::array<std::uint8_t, 3> classes{};
  std::array<std::uint32_t, 3> identities{};
  std::uint32_t name_index = 0U;
  std::vector<std::uint8_t> text;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string bytes_hex(
    const std::uint8_t* text, std::size_t limit = 0x1000U) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < limit && text[index] != 0U;
       ++index) {
    output << std::setw(2) << static_cast<std::uint32_t>(text[index]);
  }
  return output.str();
}

inline std::string record_label(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  constexpr std::uintptr_t base = 0x004b2c50U;
  if (value >= base && value < base + 3U * 0x24U &&
      (value - base) % 0x24U == 0U) {
    return "record" + std::to_string((value - base) / 0x24U);
  }
  return "other";
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::vector<std::uint8_t> text_from_hex(
    const std::string& value);

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.mode = parse_hex(columns[1]);
    vector.source = parse_hex(columns[2]);
    vector.validated_identity = parse_hex(columns[3]);
    vector.parsed_number = parse_hex(columns[4]);
    for (std::size_t index = 0U; index < 3U; ++index) {
      vector.classes[index] = static_cast<std::uint8_t>(
          parse_hex(columns[5U + index]));
      vector.identities[index] = parse_hex(columns[8U + index]);
    }
    vector.name_index = parse_hex(columns[11]);
    vector.text = text_from_hex(columns[12]);
    vector.text.push_back(0U);
    vector.expected = columns[13];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::vector<std::uint8_t> text_from_hex(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0U; index + 1U < value.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  const auto& vector = *context().vector;
  trace("select:" + hex32(selector) + ':' +
        (vector.source == 0x80000000U ? hex32(vector.source) : "source"));
  if (selector == 5U && vector.source != 0x80000000U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        vector.text.data()));
  }
  return selector == 5U ? vector.source : 0x7fffffffU;
}

inline std::uint32_t __cdecl mode_is_three() noexcept {
  const auto value = context().vector->mode;
  trace("mode:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall validate_identity(
    const void* holder, void*) noexcept {
  const auto result = context().vector->validated_identity;
  trace(std::string("validate:") +
        (reinterpret_cast<std::uintptr_t>(holder) == 0x004b5df0U
             ? "fixed" : "other") + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl parse_number(const char* text) noexcept {
  const auto result = context().vector->parsed_number;
  trace(std::string("parse:") + std::string(text) + ':' + hex32(result));
  return result;
}

inline std::uint8_t __fastcall record_class(
    const void* record, void*) noexcept {
  const auto label = record_label(record);
  std::uint8_t result = 0U;
  if (label.size() == 7U && label[6] >= '0' && label[6] <= '2') {
    result = context().vector->classes[static_cast<std::size_t>(label[6] - '0')];
  } else {
    result = context().vector->classes[0];
  }
  trace("class:" + label + ':' + hex32(result));
  return result;
}

inline std::uint32_t __fastcall record_identity(
    const void* record, void*) noexcept {
  const auto label = record_label(record);
  std::uint32_t result = 0U;
  if (label.size() == 7U && label[6] >= '0' && label[6] <= '2') {
    result = context().vector->identities[
        static_cast<std::size_t>(label[6] - '0')];
  } else {
    result = context().vector->identities[0];
  }
  trace("identity:" + label + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl find_action_name(
    const std::uint8_t* text) noexcept {
  const auto result = context().vector->name_index;
  trace("name:" + bytes_hex(text) + ':' + hex32(result));
  return result;
}

inline std::uint8_t* __fastcall copy_text(
    const void* receiver, void*, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  auto* const result = caocao::native::copy_text_until_line_marker(
      receiver, output, source);
  trace("copy:" + bytes_hex(output));
  return result;
}

inline std::uint32_t __cdecl display_text(
    const std::uint8_t* text, std::uint32_t identity,
    std::uint32_t flags) noexcept {
  trace("display:" + bytes_hex(text) + ':' + hex32(identity) + ':' +
        hex32(flags));
  return 0x12345678U;
}

inline void __fastcall apply_action(
    void* receiver, void*, const std::uint8_t* text,
    std::uint32_t identity) noexcept {
  trace(std::string("apply:") +
        (reinterpret_cast<std::uintptr_t>(receiver) == 0x004b5df0U
             ? "fixed" : "other") + ':' + bytes_hex(text) + ':' +
        hex32(identity));
}

inline caocao::native::ActionTextCommandDependencies dependencies() {
  return {&select_value, &mode_is_three, &validate_identity,
          &parse_number, &record_class, &record_identity,
          &find_action_name, &copy_text, &display_text,
          &apply_action};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  auto& hooks = caocao::native::action_text_command_dependencies();
  hooks = dependencies();
  const auto result = caocao::native::dispatch_action_text_commands(nullptr);
  caocao::native::reset_action_text_command_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace action_text_command_test_support
