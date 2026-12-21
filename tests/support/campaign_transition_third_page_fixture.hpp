#pragma once

#include <caocao/native/campaign_transition_third_page.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_third_page_test_support {

struct Vector {
  std::string name;
  std::uint16_t coordinate{0};
  std::uint32_t object{0};
  std::uint32_t record{0};
  std::uint16_t pair{0};
  std::uint32_t restore_result{0};
  std::uint8_t score{0};
  std::uint8_t variant{0};
  std::uint32_t action_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::uint16_t coordinate{0};
  std::uint32_t object{0};
  std::uint32_t record{0};
  std::array<std::uint8_t, 2> source{};
  std::array<std::uint8_t, 2> pair{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoul(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open third-page vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string values[9];
    for (auto& value : values) {
      if (!std::getline(fields, value, '\t')) {
        throw std::runtime_error("malformed third-page row");
      }
    }
    vectors.push_back({
        values[0],
        static_cast<std::uint16_t>(parse_u32(values[1])),
        parse_u32(values[2]),
        parse_u32(values[3]),
        static_cast<std::uint16_t>(parse_u32(values[4])),
        parse_u32(values[5]),
        static_cast<std::uint8_t>(parse_u32(values[6])),
        static_cast<std::uint8_t>(parse_u32(values[7])),
        parse_u32(values[8]),
    });
  }
  if (vectors.empty()) throw std::runtime_error("third-page file is empty");
  return vectors;
}

inline std::uintptr_t __fastcall initialize_pair(void* pair, void*) noexcept {
  static_cast<std::uint8_t*>(pair)[0] = 0x5AU;
  static_cast<std::uint8_t*>(pair)[1] = 0xA5U;
  context().trace += "pair;";
  return reinterpret_cast<std::uintptr_t>(pair);
}

inline std::uint32_t __fastcall restore(
    void* receiver, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  context().trace += "restore=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(static_cast<std::uint32_t>(text)) + ':' +
      hex32(mode) + ';';
  return context().vector->restore_result;
}

inline void __cdecl mark_tile(std::uint32_t coordinate) noexcept {
  context().trace += "mark=" + hex32(coordinate & 0xFFFFU) + ';';
}

inline void __cdecl clear_tile(std::uint32_t coordinate) noexcept {
  context().trace += "clear=" + hex32(coordinate & 0xFFFFU) + ';';
}

inline std::int32_t __fastcall action_restore(
    void* receiver, void*, std::uint32_t action, std::uint32_t x,
    std::uint32_t y, std::uint32_t target) noexcept {
  context().trace += "action-restore=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(action) + ':' + hex32(x) + ':' + hex32(y) + ':' +
      hex32(target) + ';';
  return static_cast<std::int32_t>(context().vector->action_result);
}

inline void __fastcall select(
    void* receiver, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(action) + ':' +
      hex32(static_cast<std::uint32_t>(target)) + ':' + hex32(state) +
      ':' + hex32(first) + ':' + hex32(second) + ':' + hex32(third) + ';';
}

inline void __fastcall set_deadline(void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept { context().trace += "wait;"; }

inline void __fastcall event(
    void* receiver, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  context().trace += "event=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(action) + ':' + hex32(value) + ':' + hex32(first) +
      ':' + hex32(second) + ';';
}

inline void __fastcall sound(
    void* state, void*, std::int32_t sound_value,
    std::int32_t restart) noexcept {
  context().trace += "sound=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(state))) +
      ':' + hex32(static_cast<std::uint32_t>(sound_value)) + ':' +
      hex32(static_cast<std::uint32_t>(restart)) + ';';
}

inline std::uint8_t __fastcall score(const void* record, void*) noexcept {
  context().trace += "score=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) + ';';
  return context().vector->score;
}

inline const std::uint8_t* __fastcall coordinates(
    const void* record, void*) noexcept {
  context().trace += "coordinates=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) + ';';
  return context().source.data();
}

inline void* __fastcall copy_coordinates(
    void* pair, void*, const std::uint8_t* source) noexcept {
  auto* const output = static_cast<std::uint8_t*>(pair);
  output[0] = source[0];
  output[1] = source[1];
  context().trace += "copy=" + hex_byte(source[0]) + ':' +
      hex_byte(source[1]) + ';';
  return pair;
}

inline std::uint8_t __fastcall render(
    void* record, void*, const std::uint8_t* source,
    std::uint32_t score_value, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::int32_t variant) noexcept {
  context().trace += "render=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) +
      ':' + hex_byte(source[0]) + ':' + hex_byte(source[1]) + ':' +
      hex32(score_value) + ':' + hex32(first) + ':' + hex32(second) +
      ':' + hex32(third) + ':' +
      hex32(static_cast<std::uint32_t>(variant)) + ';';
  return context().vector->score;
}

inline void __fastcall store(
    void* object, void*, std::uint32_t value) noexcept {
  context().trace += "store=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex32(value) + ';';
}

inline std::uint8_t __fastcall variant(const void* record, void*) noexcept {
  context().trace += "variant=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) + ';';
  return context().vector->variant;
}

inline void __fastcall outline(
    void* map, void*, std::uint32_t packed_coordinate,
    std::uint32_t pattern, std::uint32_t include_center) noexcept {
  context().trace += "outline=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(map))) +
      ':' + hex32(packed_coordinate & 0xFFFFU) + ':' + hex32(pattern) + ':' +
      hex32(include_center) + ';';
}

inline void __fastcall refresh_state(void* map, void*) noexcept {
  context().trace += "refresh-state=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(map))) + ';';
}

inline void __fastcall refresh_region(void* map, void*) noexcept {
  context().trace += "refresh-region=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(map))) + ';';
}

inline void __fastcall set_map_mode(
    void* map, void*, std::uint32_t mode) noexcept {
  context().trace += "mode=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(map))) +
      ':' + hex32(mode) + ';';
}

inline void __fastcall dispatch_pair(
    void* object, void*, const std::uint8_t* pair,
    std::uint32_t first, std::uint32_t second) noexcept {
  context().trace += "dispatch=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex_byte(pair[0]) + ':' + hex_byte(pair[1]) + ':' +
      hex32(first) + ':' + hex32(second) + ';';
}

inline void __fastcall initialize_map(void* state, void*) noexcept {
  context().trace += "map-init=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(state))) + ';';
}

inline void __fastcall initialize_dialog(
    void* dialog, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "dialog-init=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dialog))) +
      ':' + hex32(x) + ':' + hex32(y) + ';';
}

inline void __fastcall store_dialog_38(
    void* dialog, void*, std::uint32_t value) noexcept {
  context().trace += "dialog38=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dialog))) +
      ':' + hex32(value) + ';';
}

inline void __fastcall store_dialog_40(
    void* dialog, void*, std::uint32_t value) noexcept {
  context().trace += "dialog40=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dialog))) +
      ':' + hex32(value) + ';';
}

inline std::uint32_t __cdecl finalize_dialog() noexcept {
  context().trace += "dialog-final;";
  return context().vector->restore_result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.coordinate = vector.coordinate;
  current.object = vector.object;
  current.record = vector.record;
  current.source = {
      static_cast<std::uint8_t>(vector.pair),
      static_cast<std::uint8_t>(vector.pair >> 8U),
  };
  current.pair = {0U, 0U};
  caocao::native::campaign_transition_third_page_dependencies() = {
      &initialize_pair,
      &restore,
      &mark_tile,
      &clear_tile,
      &action_restore,
      &select,
      &set_deadline,
      &wait,
      &event,
      &sound,
      &score,
      &coordinates,
      &copy_coordinates,
      &render,
      &store,
      &variant,
      &outline,
      &refresh_state,
      &refresh_region,
      &set_map_mode,
      &dispatch_pair,
      &initialize_map,
      &initialize_dialog,
      &store_dialog_38,
      &store_dialog_40,
      &finalize_dialog,
      &current.coordinate,
      &current.object,
      &current.record,
  };
  caocao::native::render_campaign_transition_third_page_433bc8();
  caocao::native::reset_campaign_transition_third_page_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " coordinate=" + hex32(current.coordinate) +
      " object=" + hex32(current.object) +
      " record=" + hex32(current.record);
}

}  // namespace campaign_transition_third_page_test_support
