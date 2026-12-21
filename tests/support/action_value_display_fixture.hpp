#pragma once

#include <caocao/native/action_value_display.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_value_display_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t param1;
  std::uint32_t param2;
  std::uint32_t state2c;
  std::uint32_t state2b;
  std::uint32_t index;
  std::uint32_t active;
  std::uint32_t digit;
  std::uint32_t tier;
  std::uint32_t lookup;
  std::uint32_t item_base;
  std::uint32_t rebuild;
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
    std::array<std::string, 13> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], text[1], parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6]),
        parse_hex(text[7]), parse_hex(text[8]), parse_hex(text[9]),
        parse_hex(text[10]), parse_hex(text[11]), parse_hex(text[12])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x100> record{};
inline std::array<std::uint8_t, 0x440> receiver{};
inline std::ostringstream trace;
inline std::uint32_t self_index = 0;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline void event(const std::string& value) {
  trace << value << ';';
}

inline void store_u32(std::uint8_t* bytes, std::uint32_t offset,
                      std::uint32_t value) {
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::uint32_t read_u32(const std::uint8_t* bytes,
                              std::uint32_t offset) {
  return static_cast<std::uint32_t>(bytes[offset]) |
      (static_cast<std::uint32_t>(bytes[offset + 1U]) << 8U) |
      (static_cast<std::uint32_t>(bytes[offset + 2U]) << 16U) |
      (static_cast<std::uint32_t>(bytes[offset + 3U]) << 24U);
}

inline std::uint32_t __cdecl saturating_sum(
    std::uint32_t first, std::uint32_t second, std::uint32_t limit) noexcept {
  event("sum:" + hex8(first) + ":" + hex8(second) + ":" + hex8(limit));
  return current->digit;
}

inline std::uint16_t __fastcall record_word(
    const void* object, void*) noexcept {
  event("word:record=" + hex8(object == record.data() ? 1U : 0U));
  return static_cast<std::uint16_t>(current->digit);
}

inline std::uint8_t __fastcall indexed_byte_02(
    const void* object, void*, std::int32_t index) noexcept {
  const auto value = (current->lookup +
      static_cast<std::uint32_t>(index) * 7U) & 0xFFU;
  const auto row = 0x004ABFA0U + current->state2b * 0x1BU;
  event("lookup:" + hex8(
        reinterpret_cast<std::uintptr_t>(object) == row) +
        ":" + hex8(static_cast<std::uint32_t>(index)) + ":" + hex8(value));
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall indexed_byte_11(
    const void* object, void*, std::int32_t index) noexcept {
  const auto value = (current->item_base +
      static_cast<std::uint32_t>(index)) & 0xFFU;
  const auto item_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(object) - 0x004AF4C0U) / 0x46U);
  event("item:" + hex8(item_index) + ":" + hex8(index) + ":" +
        hex8(value));
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall tier(
    const void* object, void*, std::uint32_t index) noexcept {
  event("tier:record=" + hex8(object == record.data() ? 1U : 0U) +
        ":" + hex8(index) + ":" + hex8(current->tier));
  return static_cast<std::uint8_t>(current->tier);
}

inline void __fastcall increment(
    void* object, void*, std::uint8_t field, std::int32_t amount) noexcept {
  event("increment:record=" + hex8(object == record.data() ? 1U : 0U) +
        ":field=" + hex8(field) + ":amount=" +
        hex8(static_cast<std::uint32_t>(amount)));
}

inline std::uint8_t __fastcall add_progress(
    void* object, void*, std::uint8_t amount,
    std::int32_t rebuild) noexcept {
  event("add:record=" + hex8(object == record.data() ? 1U : 0U) +
        ":amount=" + hex8(amount) + ":rebuild=" +
        hex8(static_cast<std::uint32_t>(rebuild)));
  return static_cast<std::uint8_t>(current->state2c);
}

inline bool __cdecl mode() noexcept {
  event("mode");
  return current->active != 0U;
}

inline void __fastcall progress_event(
    void* object, void*, std::uint32_t value, std::uint32_t event_code,
    std::uint32_t first, std::uint32_t second) noexcept {
  event("progress:record=" + hex8(
        reinterpret_cast<std::uintptr_t>(object) == 0x004B5DF0U) +
        ":value=" + hex8(value) + ":event=" + hex8(event_code) +
        ":" + hex8(first) + ":" + hex8(second));
}

inline void __fastcall sound(
    void* object, std::int32_t sound_id, std::int32_t restart) noexcept {
  event("sound:state=" + hex8(
        reinterpret_cast<std::uintptr_t>(object) == 0x004B69B0U) +
        ":sound=" + hex8(static_cast<std::uint32_t>(sound_id)) +
        ":restart=" + hex8(static_cast<std::uint32_t>(restart)));
}

inline std::uint32_t __cdecl title_four(
    std::uint32_t mode_value, const void* text,
    const void* argument, std::uint32_t value) noexcept {
  const auto text_role = reinterpret_cast<std::uintptr_t>(text) == 0x0048B150U;
  const auto argument_role = argument == record.data() + 8U;
  event("title4:" + hex8(mode_value) + ":text=" + hex8(text_role) +
        ":argument=" + hex8(argument_role) + ":value=" + hex8(value));
  return 0;
}

inline std::uint32_t __cdecl title_three(
    std::uint32_t mode_value, const void* text,
    const void* argument) noexcept {
  const auto text_role = reinterpret_cast<std::uintptr_t>(text) == 0x0048B160U;
  event("title3:" + hex8(mode_value) + ":text=" + hex8(text_role) +
        ":item=" + hex8(self_index) + ":argument=" + hex8(
        reinterpret_cast<std::uintptr_t>(argument) ==
            0x004AF4C0U + self_index * 0x46U));
  return 0;
}

inline void* __fastcall self(void* object, void*) noexcept {
  self_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(object) - 0x004AF4C0U) / 0x46U);
  return object;
}

inline std::uint8_t __fastcall triple_2f(
    const void* object, void*, std::uint32_t index) noexcept {
  (void)object;
  (void)index;
  return static_cast<std::uint8_t>(current->digit);
}

inline std::uint8_t __fastcall triple_30(
    const void* object, void*, std::uint32_t index) noexcept {
  (void)object;
  (void)index;
  return static_cast<std::uint8_t>(current->tier);
}

inline void __fastcall store_2f(
    void* object, void*, std::uint32_t index,
    std::uint32_t value) noexcept {
  record[0x2FU + index * 3U] = static_cast<std::uint8_t>(value);
  (void)object;
}

inline void __fastcall store_30(
    void* object, void*, std::uint32_t index,
    std::uint32_t value) noexcept {
  record[0x30U + index * 3U] = static_cast<std::uint8_t>(value);
  (void)object;
}

inline std::uint8_t __fastcall record_byte_2d(
    const void* object, void*) noexcept {
  (void)object;
  return static_cast<std::uint8_t>(current->digit);
}

inline std::uint8_t __fastcall indexed_byte_2e(
    const void* object, void*, std::uint32_t index) noexcept {
  (void)object;
  (void)index;
  return static_cast<std::uint8_t>(current->digit);
}

inline std::uint32_t __fastcall active(
    const void* object, void*) noexcept {
  const auto index = (reinterpret_cast<std::uintptr_t>(object) - 0x004A1140U) /
      0x19U;
  event("active:index=" + hex8(static_cast<std::uint32_t>(index)) +
        ":value=" + hex8(current->active));
  return current->active != 0U ? 1U : 0U;
}

inline void __cdecl action(std::uint32_t value) noexcept {
  event("action:" + hex8(value));
}

inline void __cdecl render(
    std::uint32_t value, std::uint32_t mode_value) noexcept {
  event("render:" + hex8(value) + ":" + hex8(mode_value));
}

inline void __cdecl draw(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t seventh, std::uint32_t eighth) noexcept {
  event("draw:" + hex8(first) + ":" + hex8(second) + ":" +
        hex8(third) + ":" + hex8(fourth) + ":" + hex8(fifth) + ":" +
        hex8(sixth) + ":" + hex8(seventh) + ":" + hex8(eighth));
}

inline caocao::native::ActionValueDisplayDependencies dependencies() {
  return {
      &saturating_sum, &record_word, &indexed_byte_02, &tier,
      &increment, &add_progress, &mode, &progress_event, &sound,
      &title_four, &title_three, &indexed_byte_11, &self,
      &triple_2f, &triple_30, &store_2f, &store_30,
      &indexed_byte_2e, &record_byte_2d,
      &active, &action, &render, &draw};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::record.fill(0U);
  detail::receiver.fill(0U);
  detail::trace.str({});
  detail::trace.clear();
  detail::self_index = 0U;
  detail::record[0x2B] = static_cast<std::uint8_t>(vector.state2b);
  detail::record[0x2C] = static_cast<std::uint8_t>(vector.state2c);
  detail::record[0x2D] = static_cast<std::uint8_t>(vector.digit);
  detail::record[0x2E] = static_cast<std::uint8_t>(vector.digit);
  detail::record[0x2F] = static_cast<std::uint8_t>(vector.digit);
  detail::record[0x30] = static_cast<std::uint8_t>(vector.tier);
  for (std::uint32_t offset = 0x15; offset <= 0x19; ++offset) {
    detail::record[offset] = 0x10U;
  }
  detail::store_u32(detail::record.data(), 0x1C, 0x64U);
  detail::record[0x20] = 0x20U;
  detail::receiver[0] = static_cast<std::uint8_t>(vector.param1);
  detail::receiver[1] = static_cast<std::uint8_t>(vector.index);
  detail::store_u32(detail::receiver.data(), 8,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          detail::record.data())));
  detail::store_u32(detail::receiver.data(), 0x428, vector.param1);
  detail::store_u32(detail::receiver.data(), 0x42C, vector.param2);

  auto hooks = detail::dependencies();
  std::uint32_t result = 0U;
  if (vector.function == "5c6c") {
    caocao::native::refresh_action_value_display_405c6c_with_dependencies(
        detail::receiver.data(), nullptr, hooks);
  } else if (vector.function == "8950") {
    caocao::native::set_action_digit_408950_with_dependencies(
        detail::record.data(), nullptr, vector.param1,
        static_cast<std::int32_t>(vector.param2), hooks);
  } else if (vector.function == "82d6") {
    caocao::native::set_action_secondary_digit_4082d6_with_dependencies(
        detail::record.data(), nullptr, vector.param1,
        static_cast<std::int32_t>(vector.param2), hooks);
  } else if (vector.function == "73b8") {
    result = caocao::native::add_action_progress_4073b8_with_dependencies(
        detail::record.data(), nullptr, static_cast<std::uint8_t>(vector.param1),
        static_cast<std::int32_t>(vector.param2), hooks);
  } else if (vector.function == "6e17") {
    caocao::native::increment_action_value_406e17_with_dependencies(
        detail::record.data(), nullptr, static_cast<std::uint8_t>(vector.param1),
        static_cast<std::int32_t>(vector.param2), hooks);
  }

  detail::current = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name;
  output.put(' ');
  output << "result=" << detail::hex8(result);
  output.put(' ');
  output << "state=";
  const std::array<std::uint32_t, 12> offsets = {
      0x15U, 0x16U, 0x17U, 0x18U, 0x19U, 0x20U,
      0x2CU, 0x2DU, 0x2FU, 0x30U, 0x32U, 0x33U};
  for (const auto offset : offsets) {
    output << detail::hex2(detail::record[offset]);
  }
  output.put(':');
  output << detail::hex8(detail::read_u32(detail::record.data(), 0x1C));
  output.put(' ');
  output << "events=" << detail::trace.str();
  return output.str();
}

}  // namespace action_value_display_test_support
