#pragma once

#include <caocao/native/sequence_text_panel_dispatch.hpp>
#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_text_panel_dispatch_test_support {

struct Vector {
  std::string name;
  std::string entry;
  std::array<std::uint32_t, 3> selectors{};
  std::vector<std::uint8_t> text;
};

struct Context {
  const Vector* vector{nullptr};
  void* stream{nullptr};
  std::size_t selected{0};
  std::string trace;
  std::string copied;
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

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    std::string text;
    row >> vector.name >> vector.entry;
    for (auto& value : vector.selectors) {
      row >> selector;
      value = parse_u32(selector);
    }
    row >> text;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.text = parse_hex(text);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall select_value(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.selected++;
  std::uint32_t value = 0U;
  if (selector == 5U && state.vector->selectors[1] != 0x80000000U) {
    value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        state.vector->text.data()));
  } else if (index < state.vector->selectors.size()) {
    value = state.vector->selectors[index];
  }
  state.trace += "select=" + hex32(selector) + ':' +
      (selector == 5U && value != 0x80000000U ? "source" : hex32(value)) +
      ';';
  return stream == state.stream ? value : 0U;
}

inline std::uint8_t* copy_text(
    const void*, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  auto& state = context();
  const auto* result = caocao::native::copy_text_until_line_marker_4179a5(
      nullptr, output, source);
  state.copied = text_hex(output);
  state.trace += "copy=" + state.copied + ';';
  return const_cast<std::uint8_t*>(result);
}

inline void record_panel(const char* entry, void* receiver,
                         std::uint32_t side, const std::uint16_t* text,
                         std::uint32_t action) noexcept {
  auto& state = context();
  state.trace += std::string(entry) + "=receiver:" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          receiver))) +
      ":side:" + hex32(side) + ":action:" + hex32(action) + ":text:" +
      text_hex(reinterpret_cast<const std::uint8_t*>(text)) + ';';
}

inline void __fastcall reveal_panel(
    void* receiver, void*, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept {
  record_panel("reveal", receiver, side, text, action);
}

inline void __fastcall draw_panel(
    void* receiver, void*, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept {
  record_panel("draw", receiver, side, text, action);
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::sequence_text_panel_dependencies() = {
      &select_value,
      &copy_text,
      &reveal_panel,
      &draw_panel,
  };
  const auto result = vector.entry == "reveal"
      ? caocao::native::reveal_selected_sequence_text(stream.data())
      : caocao::native::draw_selected_sequence_text(stream.data());
  const auto trace = context().trace;
  caocao::native::reset_sequence_text_panel_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + trace;
}

}  // namespace sequence_text_panel_dispatch_test_support
