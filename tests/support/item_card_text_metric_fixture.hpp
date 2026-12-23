#pragma once

#include <caocao/native/item_card_text_metric.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace item_card_text_metric_test_support {

struct Vector {
  std::string name;
  std::uint32_t index{0};
  std::uint32_t card_type{0};
  std::uint32_t text_length{0};
  std::uint32_t expected{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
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

inline std::uint32_t bits(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __stdcall text_length(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    const void* text) noexcept {
  context().events = "send=" + hex32(bits(window)) + ':' + hex32(message) +
      ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(bits(text)) + ';';
  return static_cast<std::int32_t>(context().vector->text_length);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error(path);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      start = separator == std::string::npos ? line.size() : separator + 1U;
    }
    result.push_back({fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                      parse_hex(fields[3]), parse_hex(fields[4])});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  context().vector = &vector;
  context().events.clear();
  caocao::native::reset_item_card_text_metric_dependencies();
  caocao::native::item_card_text_metric_dependencies().text_length =
      &text_length;

  std::array<std::uint8_t, 0x20> object{};
  std::array<std::uint32_t, 16> types{};
  types.fill(vector.card_type);
  const std::uint32_t window = 0x2468ACE0U;
  const auto types_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(types.data()));
  std::memcpy(object.data() + 0x10, &window, sizeof(window));
  std::memcpy(object.data() + 0x18, &types_address, sizeof(types_address));

  const auto result = static_cast<std::uint32_t>(
      caocao::native::measure_item_card_text_width(
          object.data(), nullptr, vector.index));
  caocao::native::reset_item_card_text_metric_dependencies();
  context().vector = nullptr;
  std::ostringstream output;
  output << vector.name << "|result=" << hex32(result)
         << "|events=" << context().events;
  return output.str();
}

}  // namespace item_card_text_metric_test_support
