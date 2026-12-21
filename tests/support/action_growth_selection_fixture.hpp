#pragma once

#include <caocao/native/action_growth_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_growth_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{};
  std::uint32_t index{};
  std::uint32_t requested{};
  std::uint32_t progress{};
  std::uint32_t band{};
  std::uint32_t predicate{};
  std::uint32_t active{};
  std::uint32_t selected{};
  std::uint32_t configuration{};
  std::uint32_t record_byte_18{};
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
    std::array<std::string, 11> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6]),
        parse_hex(text[7]), parse_hex(text[8]), parse_hex(text[9]),
        parse_hex(text[10])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x40> record{};
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline void event(const std::string& value) { trace += value + ';'; }

inline std::uint8_t __fastcall condition_band(
    const void* condition) noexcept {
  event("band=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(condition))));
  return static_cast<std::uint8_t>(current->band);
}

inline std::uint32_t predicate(
    const void* action_record, std::uint8_t condition_index) noexcept {
  event(std::string("predicate=") +
        (action_record == record.data() ? "1:" : "0:") +
        hex8(condition_index));
  return current->predicate;
}

inline bool __fastcall active(const void* condition) noexcept {
  event("active=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(condition))));
  return current->active != 0U;
}

inline void store(void* action_record, std::uint32_t lane,
                  std::uint32_t index, std::uint32_t value,
                  std::uint32_t completion_flags) noexcept {
  event("store=" + hex8(lane) + ":" + hex8(index) + ":" + hex8(value) +
        ":" + hex8(completion_flags));
  auto* const bytes = static_cast<std::uint8_t*>(action_record);
  const auto offset = lane * 3U + 0x2EU;
  bytes[offset] = static_cast<std::uint8_t>(index);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value);
  bytes[offset + 2U] = static_cast<std::uint8_t>(completion_flags);
}

inline std::uint16_t __fastcall selected_record(
    const void* action_record) noexcept {
  event(std::string("selected=") +
        (action_record == record.data() ? "1" : "0"));
  return static_cast<std::uint16_t>(current->selected);
}

inline bool configuration_clear(std::uint32_t selected) noexcept {
  event("configuration=" + hex8(selected));
  return current->configuration != 0U;
}

inline std::uint8_t __fastcall record_byte_18(
    const void* condition) noexcept {
  event("record18=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(condition))));
  return static_cast<std::uint8_t>(current->record_byte_18);
}

inline void apply_fixed_value(std::uint32_t index,
                              std::uint32_t value) noexcept {
  event("apply=" + hex8(index) + ":" + hex8(value));
}

inline caocao::native::ActionGrowthSelectionDependencies dependencies() {
  return {
      &condition_band,
      &predicate,
      &active,
      &store,
      &selected_record,
      &configuration_clear,
      &record_byte_18,
      &apply_fixed_value,
  };
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::record.fill(0xA5U);
  detail::record[0x2C] = static_cast<std::uint8_t>(vector.progress);
  detail::trace.clear();
  const auto hooks = detail::dependencies();
  caocao::native::select_action_growth_407dec_with_dependencies(
      detail::record.data(), nullptr, vector.selector,
      static_cast<std::int32_t>(vector.index),
      static_cast<std::uint8_t>(vector.requested), hooks);
  detail::current = nullptr;
  return "name=" + vector.name + " result=void events=" + detail::trace +
      " object=" + detail::hex_bytes(detail::record.data(), 0x40U);
}

}  // namespace action_growth_selection_test_support
