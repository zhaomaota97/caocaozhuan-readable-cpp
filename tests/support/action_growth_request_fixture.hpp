#pragma once

#include <caocao/native/action_growth_selection.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_growth_request_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{};
  std::uint32_t index{};
  std::uint32_t requested{};
  std::uint32_t configuration{};
  std::uint32_t action_index{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 6> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x24> controller{};
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& value) { trace += value + ';'; }

inline bool matches_record(const void* record) noexcept {
  const auto expected = 0x004A1B68U + current->action_index * 0x48U;
  return reinterpret_cast<std::uintptr_t>(record) == expected;
}

inline std::uint8_t __fastcall configuration(const void* object) noexcept {
  event("configuration=" + yes(object == controller.data()));
  return static_cast<std::uint8_t>(current->configuration);
}

inline void __fastcall prepare_row(
    void* record, void*, std::uint8_t selector,
    std::int32_t decrement) noexcept {
  event("prepare=" + yes(matches_record(record)) + ':' + hex8(selector) +
        ':' + hex8(static_cast<std::uint32_t>(decrement)));
}

inline void __fastcall fill_row(
    void* record, void*, std::uint8_t selector) noexcept {
  event("fill=" + yes(matches_record(record)) + ':' + hex8(selector));
}

inline void __fastcall select_value(
    void* record, void*, std::uint8_t selector, std::int32_t index,
    std::uint8_t requested) noexcept {
  event("select=" + yes(matches_record(record)) + ':' + hex8(selector) +
        ':' + hex8(static_cast<std::uint32_t>(index)) + ':' +
        hex8(requested));
}

inline void __cdecl toggle_selection(std::uint32_t action_index) noexcept {
  event("toggle=" + hex8(action_index));
}

inline caocao::native::ActionGrowthRequestDependencies dependencies() {
  return {&configuration, &prepare_row, &fill_row, &select_value,
          &toggle_selection};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::controller.fill(0xA5U);
  std::memcpy(detail::controller.data(), &vector.action_index,
              sizeof(vector.action_index));
  detail::trace.clear();
  const auto hooks = detail::dependencies();
  const auto result = caocao::native::apply_action_growth_request_with_hooks(
      detail::controller.data(), nullptr, vector.selector, vector.index,
      vector.requested, hooks);
  detail::current = nullptr;
  std::uint32_t controller_value = 0;
  std::memcpy(&controller_value, detail::controller.data(),
              sizeof(controller_value));
  return "name=" + vector.name + " result=" + detail::hex8(result) +
      " events=" + detail::trace + " controller=" +
      detail::hex8(controller_value);
}

}  // namespace action_growth_request_test_support

