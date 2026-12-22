#pragma once

#include <caocao/native/startup_action_text.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace startup_action_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{0};
  std::uint32_t source{0};
  std::vector<std::uint8_t> text;
};

struct Context {
  const Vector* vector{nullptr};
  std::size_t selected{0};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::string text_hex(const std::uint8_t* text) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output;
  for (std::size_t index = 0; index < 64U && text[index] != 0U; ++index) {
    output += digits[text[index] >> 4U];
    output += digits[text[index] & 0xFU];
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_hex(const std::string& value) {
  if ((value.size() & 1U) != 0U) {
    throw std::runtime_error("odd hex text: " + value);
  }
  std::vector<std::uint8_t> output;
  for (std::size_t index = 0; index < value.size(); index += 2U) {
    output.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2U), nullptr, 16)));
  }
  output.push_back(0U);
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string selector;
    std::string source;
    std::string text;
    row >> vector.name >> selector >> source >> text;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.selector = parse_u32(selector);
    vector.source = parse_u32(source);
    vector.text = parse_hex(text);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.selected++;
  std::uint32_t value = 0U;
  if (selector == 5U && state.vector->source != 0x80000000U) {
    value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        state.vector->text.data()));
  } else if (index == 0U) {
    value = state.vector->selector;
  } else {
    value = state.vector->source;
  }
  state.trace += "select=" + hex32(selector) + ':' +
      (selector == 5U && value != 0x80000000U ? "source" : hex32(value)) +
      ';';
  return value;
}

inline std::uint8_t* copy_text(
    const void*, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  auto& state = context();
  caocao::native::copy_text_until_line_marker_4179a5(
      nullptr, output, source);
  state.trace += "copy=" + text_hex(output) + ';';
  return output;
}

inline std::uint8_t __cdecl subtract_byte(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto result = caocao::native::byte_saturating_subtract_47fad0(
      first, second);
  context().trace += "subtract=" + hex32(first & 0xFFU) + ':' +
      hex32(second & 0xFFU) + ':' + hex32(result) + ';';
  return result;
}

inline void __fastcall store_byte(
    void* record, void*, std::uint32_t value) noexcept {
  (void)record;
  context().trace += "store=receiver:fixed4b0770:value:" +
      hex32(value & 0xFFU) + ';';
}

inline void __cdecl show_splash(
    std::uint32_t selector, const char* text) noexcept {
  context().trace += "show=selector:" + hex32(selector & 0xFFU) + ":text:" +
      text_hex(reinterpret_cast<const std::uint8_t*>(text)) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  caocao::native::startup_action_dependencies() = {
      &select_value,
      &copy_text,
      &subtract_byte,
      &store_byte,
      &show_splash,
  };
  std::uint8_t stream[8]{};
  const auto result =
      caocao::native::show_selected_startup_action_text(stream);
  const auto trace = context().trace;
  caocao::native::reset_startup_action_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + trace;
}

}  // namespace startup_action_text_test_support
