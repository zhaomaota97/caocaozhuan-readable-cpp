#pragma once

#include <caocao/native/action_score_bars.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_score_bars_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t unit_index;
  std::uint32_t receiver_byte;
  std::uint32_t entry_byte;
  std::uint32_t gate_600;
  std::uint32_t selected_84;
  std::uint32_t selected_254;
  std::uint32_t unit_field;
  std::uint32_t entry_index;
  std::uint32_t triple;
  std::uint32_t condition_class;
  std::uint32_t score;
  std::uint32_t receiver_gate;
  std::uint32_t global_word;
  std::uint32_t expected;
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
    std::array<std::string, 16> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], text[1], parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6]),
        parse_hex(text[7]), parse_hex(text[8]), parse_hex(text[9]),
        parse_hex(text[10]), parse_hex(text[11]), parse_hex(text[12]),
        parse_hex(text[13]), parse_hex(text[14]), parse_hex(text[15])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x608> receiver{};
inline std::array<std::uint8_t, 0x48> action_record{};
inline std::array<std::uint8_t, 0x48> entry{};
inline std::array<std::uint8_t, 0x24> unit{};
inline std::ostringstream trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex4(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(4)
         << (value & 0xFFFFU);
  return output.str();
}

inline void event(const std::string& value) {
  trace << value << ';';
}

inline void store_u32(
    std::uint8_t* bytes, std::uint32_t offset,
    std::uint32_t value) {
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::uint8_t __fastcall record_byte(
    const void* record, void*) noexcept {
  if (record == action_record.data()) {
    event("record-byte:receiver:" + hex8(current->receiver_byte));
    return static_cast<std::uint8_t>(current->receiver_byte);
  }
  if (record == entry.data()) {
    event("record-byte:entry:" + hex8(current->entry_byte));
    return static_cast<std::uint8_t>(current->entry_byte);
  }
  event("record-byte:unknown");
  return 0xFFU;
}

inline const void* __cdecl unit_record(std::uint32_t index) noexcept {
  event("unit-record:" + hex8(index));
  return unit.data();
}

inline std::uint32_t __fastcall unit_entry(const void*, void*) noexcept {
  event("unit-entry:" + hex8(current->entry_index));
  return current->entry_index;
}

inline const void* __cdecl action_entry(std::uint32_t index) noexcept {
  event("entry:" + hex8(index));
  return entry.data();
}

inline std::uint8_t __fastcall triple(
    const void* record, void*, std::uint32_t index) noexcept {
  event("triple:record=" + hex8(record == action_record.data() ? 1U : 0U) +
        ":index=" + hex8(index) + ":value=" + hex8(current->triple));
  return static_cast<std::uint8_t>(current->triple);
}

inline std::uint32_t __cdecl condition_class(
    std::uint32_t index) noexcept {
  event("condition:" + hex8(index) + ":" + hex8(current->condition_class));
  return current->condition_class;
}

inline std::uint8_t __fastcall score(const void* record, void*) noexcept {
  event("score:record=" +
        hex8(record == action_record.data() ? 1U : 0U) + ":" +
        hex8(current->score));
  return static_cast<std::uint8_t>(current->score);
}

inline std::uint32_t __cdecl saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto result = first > second ? first - second : 0U;
  event("saturating:" + hex8(first) + ":" + hex8(second) + ":" +
        hex8(result));
  return result;
}

inline std::uint16_t __fastcall special_word(const void*, void*) noexcept {
  event("special-word:" + hex4(current->global_word));
  return static_cast<std::uint16_t>(current->global_word);
}

inline std::uint32_t __fastcall receiver_predicate(
    const void* record, void*) noexcept {
  event("receiver-gate:" + hex8(current->receiver_gate) + ":record=" +
        hex8(record == unit.data() ? 1U : 0U));
  return current->receiver_gate;
}

inline caocao::native::ActionScoreBarDependencies dependencies() {
  return {
      &unit_record,
      &record_byte,
      &unit_entry,
      &action_entry,
      &triple,
      &condition_class,
      &score,
      &saturating_subtract,
      &special_word,
      &receiver_predicate,
  };
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::receiver.fill(0U);
  detail::action_record.fill(0U);
  detail::entry.fill(0U);
  detail::unit.fill(0U);
  detail::trace.str({});
  detail::trace.clear();

  detail::receiver[1] = static_cast<std::uint8_t>(vector.unit_index);
  detail::action_record[0x2C] =
      static_cast<std::uint8_t>(vector.receiver_byte);
  detail::store_u32(
      detail::receiver.data(), 8U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          detail::action_record.data())));
  detail::store_u32(detail::unit.data(), 0x10U, vector.unit_field);
  detail::store_u32(detail::receiver.data(), 0x600U, vector.gate_600);
  const auto indexed = vector.unit_index & 0xFFU;
  detail::store_u32(
      detail::receiver.data(), indexed * 4U + 0x84U, vector.selected_84);
  detail::store_u32(
      detail::receiver.data(), indexed * 4U + 0x254U, vector.selected_254);

  auto hooks = detail::dependencies();
  std::uint32_t result = 0U;
  if (vector.function == "379b") {
    result = caocao::native::action_panel_score_bar_40379b_with_dependencies(
        detail::receiver.data(), nullptr, vector.unit_index, hooks);
  } else if (vector.function == "397d") {
    result = caocao::native::action_panel_score_bar_40397d_with_dependencies(
        detail::receiver.data(), nullptr, vector.unit_index, hooks);
  } else {
    result = caocao::native::action_panel_score_bar_403a85_with_dependencies(
        detail::receiver.data(), nullptr, vector.unit_index, hooks);
  }

  detail::current = nullptr;
  std::ostringstream result_line;
  result_line << "name=" << vector.name;
  result_line << " result=" << detail::hex8(result);
  result_line << " events=" << detail::trace.str();
  return result_line.str();
}

}  // namespace action_score_bars_test_support
