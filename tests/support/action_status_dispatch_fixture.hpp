#pragma once

#include <caocao/native/action_status_dispatch.hpp>
#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_status_dispatch_test_support {

struct Vector {
  std::string name;
  bool mode{false};
  std::array<std::uint32_t, 3> selectors{};
  std::vector<std::uint8_t> text;
};

struct Context {
  const Vector* vector{nullptr};
  void* stream{nullptr};
  std::size_t read_index{0};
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

inline std::string bytes_hex(const std::uint8_t* bytes,
                             std::size_t count) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output;
  output.reserve(count * 2U);
  for (std::size_t index = 0; index < count; ++index) {
    output += digits[bytes[index] >> 4U];
    output += digits[bytes[index] & 0xFU];
  }
  return output;
}

inline std::string text_hex(const std::uint8_t* text) {
  std::size_t count = 0;
  while (count < 64U && text[count] != 0U) ++count;
  return bytes_hex(text, count);
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_hex(const std::string& value) {
  if ((value.size() & 1U) != 0U) {
    throw std::runtime_error("odd hex text: " + value);
  }
  std::vector<std::uint8_t> output;
  output.reserve(value.size() / 2U);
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
    std::string mode;
    row >> vector.name >> mode;
    vector.mode = parse_u32(mode) != 0U;
    for (auto& value : vector.selectors) {
      std::string word;
      row >> word;
      value = parse_u32(word);
    }
    std::string text;
    row >> text;
    vector.text = parse_hex(text);
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.read_index++;
  std::uint32_t value = index < state.vector->selectors.size()
      ? state.vector->selectors[index] : 0U;
  if (selector == 5U && value != 0x80000000U) {
    value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        state.vector->text.data()));
  }
  state.trace += "select=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' +
      (selector == 5U && value != 0x80000000U ? "source" : hex32(value)) +
      ';';
  return value;
}

inline bool __cdecl mode_is_three() noexcept {
  context().trace += context().vector->mode ? "mode=three;" : "mode=other;";
  return context().vector->mode;
}

inline std::uint8_t* copy_text(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  auto& state = context();
  auto* const result = caocao::native::copy_text_until_line_marker_4179a5(
      nullptr, output, source);
  state.trace += "copy=" + text_hex(output) + ';';
  return result;
}

inline void __cdecl display_status_text(
    const std::uint16_t* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().trace += "display=" + hex32(first) + ':' + hex32(second) +
      ":text:" + text_hex(
          reinterpret_cast<const std::uint8_t*>(text)) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::action_status_dispatch_dependencies() = {
      &read_selector,
      &mode_is_three,
      &copy_text,
      &display_status_text,
  };
  const auto result = caocao::native::dispatch_action_status_text(
      stream.data());
  const auto trace = context().trace;
  caocao::native::reset_action_status_dispatch_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" + trace;
}

}  // namespace action_status_dispatch_test_support
