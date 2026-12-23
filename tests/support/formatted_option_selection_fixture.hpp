#pragma once

#include <caocao/native/formatted_option_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace formatted_option_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t object_seed = 0;
  std::uint32_t name_result = 0;
  std::uint32_t relation_result = 0;
  std::uint32_t config_is_three = 0;
  std::uint32_t visible = 0;
  std::uint32_t query_result = 0;
  std::vector<std::uint8_t> text;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> bytes;
  if (value == "-") return bytes;
  if ((value.size() & 1U) != 0U) throw std::runtime_error("odd byte text");
  for (std::size_t index = 0; index < value.size(); index += 2) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string object_seed;
    std::string name_result;
    std::string relation_result;
    std::string config_is_three;
    std::string visible;
    std::string query_result;
    std::string text;
    fields >> vector.name >> object_seed >> name_result >> relation_result >>
        config_is_three >> visible >> query_result >> text;
    vector.object_seed = parse_hex(object_seed);
    vector.name_result = parse_hex(name_result);
    vector.relation_result = parse_hex(relation_result);
    vector.config_is_three = parse_hex(config_is_three);
    vector.visible = parse_hex(visible);
    vector.query_result = parse_hex(query_result);
    vector.text = parse_bytes(text);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  if (selector == 5U) return context().vector->name_result;
  if (selector == 2U) return context().vector->relation_result;
  return 0x7fffffffU;
}

inline std::uint8_t* __fastcall copy_text(
    void* fixed_context, void*, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  trace("copy:" +
        std::string(fixed_context ==
                            reinterpret_cast<void*>(0x00492f90U)
                        ? "fixed-context"
                        : "other") +
        ':' +
        (reinterpret_cast<std::uintptr_t>(source) ==
                 context().vector->name_result
             ? "name-pointer"
             : "other"));
  output[0] = 0xccU;
  std::size_t index = 0;
  for (; index < context().vector->text.size(); ++index) {
    output[index] = context().vector->text[index];
  }
  output[index] = 0U;
  return output;
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->config_is_three;
  trace("configuration:" + hex32(value));
  return value;
}

inline void* __cdecl popup_window() noexcept {
  return reinterpret_cast<void*>(0x22222222U);
}

inline void* __cdecl application_window() noexcept {
  return reinterpret_cast<void*>(0x33333333U);
}

inline std::int32_t __stdcall is_window_visible(void*) noexcept {
  trace("visibility");
  return static_cast<std::int32_t>(context().vector->visible);
}

inline void __cdecl toggle_popup() noexcept { trace("toggle"); }

inline void* __stdcall set_active_window(void*) noexcept {
  trace("active:application-window");
  return nullptr;
}

inline std::int32_t __stdcall show_window(
    void*, std::int32_t command) noexcept {
  trace("show:popup-window:" + hex32(static_cast<std::uint32_t>(command)));
  return 1;
}

inline std::uint32_t __cdecl query_action(
    const std::uint16_t* text, std::int32_t relation_word) noexcept {
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(text);
  std::string encoded;
  for (std::size_t index = 0; bytes[index] != 0U; ++index) {
    constexpr char digits[] = "0123456789abcdef";
    encoded.push_back(digits[bytes[index] >> 4]);
    encoded.push_back(digits[bytes[index] & 0x0fU]);
  }
  trace("query:relation:" +
        hex32(static_cast<std::uint32_t>(relation_word)) +
        ":text:" + encoded);
  return context().vector->query_result;
}

inline void __fastcall store_selection(
    void* object, std::uint32_t value) noexcept {
  trace("store:" + std::string(object == context().object ? "same" : "other") +
        ':' + hex32(value));
  auto storage = static_cast<std::uint8_t*>(object) + 0x2038U;
  std::memcpy(storage, &value, sizeof(value));
}

inline caocao::native::FormattedOptionSelectionDependencies dependencies() {
  return {&select_value,
          &copy_text,
          &configuration_is_three,
          &popup_window,
          &application_window,
          &is_window_visible,
          &toggle_popup,
          &set_active_window,
          &show_window,
          &query_action,
          &store_selection};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x2040> object;
  object.fill(static_cast<std::uint8_t>(vector.object_seed));
  auto& current = context();
  current.vector = &vector;
  current.object = object.data();
  current.events.clear();

  caocao::native::formatted_option_selection_dependencies() =
      dependencies();
  const auto result =
      caocao::native::choose_formatted_option_from_three_lines(
          object.data());
  caocao::native::reset_formatted_option_selection_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " state=" + hex32(fnv1a(object.data(), object.size()));
}

}  // namespace formatted_option_selection_test_support
