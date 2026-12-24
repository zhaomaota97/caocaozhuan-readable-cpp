#pragma once

#include <caocao/native/battle_unit_record_build.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace battle_unit_record_build_test_support {

struct Source {
  std::uint32_t index{};
  std::uint32_t identity{};
  std::uint32_t flags{};
  std::uint8_t x{};
  std::uint8_t y{};
  std::uint8_t growth_mode{};
  std::uint8_t growth_count{};
  std::uint32_t value_0{};
  std::uint8_t limit_0{};
  std::uint32_t value_1{};
  std::uint8_t limit_1{};
  std::uint32_t value_2{};
  std::uint8_t selector{};
  std::uint16_t configuration_word{};
};

struct Vector {
  std::string name;
  std::uint32_t resource_extent{};
  std::uint32_t score_500{};
  std::uint32_t score_250{};
  std::uint32_t growth_result{};
  std::vector<std::uint32_t> clear_identities;
  std::vector<Source> sources;
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::array<std::array<std::uint8_t, 0x40>, 0x73> records{};
  std::array<std::uint8_t, 0x40> empty{};
};

inline Context& callback_context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::uint8_t parse_u8(const std::string& text) {
  return static_cast<std::uint8_t>(parse_u32(text));
}

inline std::vector<std::uint32_t> parse_list(const std::string& text) {
  std::vector<std::uint32_t> result;
  std::stringstream stream(text);
  std::string token;
  while (std::getline(stream, token, ',')) {
    if (!token.empty()) result.push_back(parse_u32(token));
  }
  return result;
}

inline std::vector<Source> parse_sources(const std::string& text) {
  std::vector<Source> result;
  std::stringstream records(text);
  std::string encoded;
  while (std::getline(records, encoded, ';')) {
    if (encoded.empty()) continue;
    std::array<std::string, 14> fields{};
    std::stringstream values(encoded);
    for (auto& field : fields) std::getline(values, field, ',');
    result.push_back({
        parse_u32(fields[0]), parse_u32(fields[1]), parse_u32(fields[2]),
        parse_u8(fields[3]), parse_u8(fields[4]), parse_u8(fields[5]),
        parse_u8(fields[6]), parse_u32(fields[7]), parse_u8(fields[8]),
        parse_u32(fields[9]), parse_u8(fields[10]), parse_u32(fields[11]),
        parse_u8(fields[12]), static_cast<std::uint16_t>(parse_u32(fields[13])),
    });
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> fields{};
    std::stringstream stream(line);
    for (auto& field : fields) std::getline(stream, field, '\t');
    result.push_back({
        fields[0], parse_u32(fields[1]), parse_u32(fields[2]),
        parse_u32(fields[3]), parse_u32(fields[4]),
        parse_list(fields[5]), parse_sources(fields[6]),
    });
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(2, '0');
  result[0] = digits[(value >> 4U) & 0xFU];
  result[1] = digits[value & 0xFU];
  return result;
}

inline std::string hex8(std::uint32_t value) {
  return hex2(value >> 24U) + hex2(value >> 16U) + hex2(value >> 8U) +
         hex2(value);
}

inline std::uint32_t slot_offset(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  return static_cast<std::uint32_t>(address - 0x004B2C50U);
}

inline std::uint32_t action_offset(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  return static_cast<std::uint32_t>(address - 0x004A1B68U);
}

inline std::uint32_t __fastcall callback_extent(void*, void*) noexcept {
  auto& state = callback_context();
  state.events += "extent:" + hex8(state.vector->resource_extent) + ';';
  return state.vector->resource_extent;
}

inline std::uint32_t __cdecl callback_load_resource(
    const char*, std::int32_t index, void* output) noexcept {
  auto& state = callback_context();
  state.events += "resource:" + hex8(static_cast<std::uint32_t>(index)) +
                  ':' + hex8(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(output))) + ';';
  return 1U;
}

inline void* __cdecl callback_lookup(std::uint32_t index) noexcept {
  auto& state = callback_context();
  const auto& sources = state.vector->sources;
  for (const auto& source : sources) {
    if (source.index == index) return state.records[index].data();
  }
  if (index < state.records.size()) {
    return state.records[index].data();
  }
  return state.empty.data();
}

inline void __fastcall callback_initialize(
    void* record, void*, std::uint32_t identity,
    std::uint32_t flags, std::uint32_t x, std::uint32_t y) noexcept {
  auto& state = callback_context();
  state.events += "init:" + hex8(slot_offset(record)) + ':' +
                  hex8(identity) + ':' + hex8(flags) + ':' + hex2(x) +
                  hex2(y) + ';';
}

inline bool __cdecl callback_configuration(
    std::uint32_t identity) noexcept {
  auto& state = callback_context();
  const auto& values = state.vector->clear_identities;
  const bool clear = std::find(values.begin(), values.end(), identity) !=
                     values.end();
  state.events += "clear:" + hex8(identity) + ':' +
                  std::string(clear ? "01" : "00") + ';';
  return clear;
}

inline void __cdecl callback_action(
    void* source, std::int32_t identity, std::int32_t variant) noexcept {
  auto& state = callback_context();
  state.events += "action:" + hex8(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(source))) +
                  ':' + hex8(static_cast<std::uint32_t>(identity)) + ':' +
                  hex2(static_cast<std::uint32_t>(variant)) + ';';
}

inline void __fastcall callback_growth(
    void* record, void*, std::uint32_t mode,
    std::uint32_t count) noexcept {
  auto& state = callback_context();
  state.events += "growth:" + hex8(slot_offset(record)) + ':' + hex2(mode) +
                  ':' + hex2(count) + ';';
}

inline std::uint32_t __fastcall callback_growth_request(
    void* record, void*, std::uint32_t selector, std::uint32_t index,
    std::uint32_t requested) noexcept {
  auto& state = callback_context();
  state.events += "request:" + hex8(slot_offset(record)) + ':' + hex2(selector) +
                  ':' + hex8(index) + ':' + hex2(requested) + ';';
  return state.vector->growth_result;
}

inline std::uint32_t __fastcall callback_score_500(
    const void* record, void*) noexcept {
  auto& state = callback_context();
  state.events += "score500:" + hex8(action_offset(record)) + ';';
  return state.vector->score_500;
}

inline std::uint32_t __fastcall callback_score_250(
    const void* record, void*) noexcept {
  auto& state = callback_context();
  state.events += "score250:" + hex8(action_offset(record)) + ';';
  return state.vector->score_250;
}

inline void __fastcall callback_cap_500(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  auto& state = callback_context();
  state.events += "cap500:" + hex8(slot_offset(record)) + ':' + hex8(limit) + ';';
}

inline void __fastcall callback_cap_250(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  auto& state = callback_context();
  state.events += "cap250:" + hex8(slot_offset(record)) + ':' + hex8(limit) + ';';
}

inline std::uint32_t __fastcall callback_commit(
    void* receiver, void*, std::uint32_t identity, std::uint32_t selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  auto& state = callback_context();
  state.events += "commit:" + hex8(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(receiver))) +
                  ':' + hex8(identity) + ':' + hex2(selector) + ':' +
                  hex8(configuration_identity) + ':' + hex2(x) + ':' + hex2(y) +
                  ';';
  return 1U;
}

inline void write_source_record(Context& state, const Source& source) {
  auto& record = state.records[source.index];
  record.fill(0);
  const auto write_u32 = [&record](std::uint32_t offset, std::uint32_t value) {
    record[offset] = static_cast<std::uint8_t>(value);
    record[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
    record[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
    record[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
  };
  write_u32(0, source.identity);
  record[4] = source.x;
  record[5] = source.y;
  write_u32(8, source.flags);
  record[0x0C] = source.selector;
  record[0x0E] = static_cast<std::uint8_t>(source.configuration_word);
  record[0x0F] = static_cast<std::uint8_t>(source.configuration_word >> 8U);
  record[0x10] = source.growth_mode;
  record[0x11] = source.growth_count;
  write_u32(0x14, source.value_0);
  write_u32(0x18, source.value_1);
  write_u32(0x1C, source.value_2);
  record[0x20] = source.limit_0;
  record[0x21] = source.limit_1;
}

inline std::string run(const Vector& vector) {
  auto& state = callback_context();
  state.vector = &vector;
  state.events.clear();
  for (auto& record : state.records) record.fill(0);
  for (const auto& source : vector.sources) write_source_record(state, source);
  for (std::uint32_t index = 0; index < state.records.size(); ++index) {
    bool defined = false;
    for (const auto& source : vector.sources) {
      if (source.index == index) defined = true;
    }
    if (!defined) {
      state.records[index].fill(0);
      state.records[index][0] = 0xFFU;
      state.records[index][1] = 0xFFU;
    }
  }

  auto& hooks = caocao::native::battle_unit_record_build_dependencies();
  hooks = {
      &callback_extent,
      &callback_load_resource,
      &callback_lookup,
      &callback_initialize,
      &callback_configuration,
      &callback_action,
      &callback_growth,
      &callback_growth_request,
      &callback_score_500,
      &callback_score_250,
      &callback_cap_500,
      &callback_cap_250,
      &callback_commit,
  };
  caocao::native::build_battle_unit_records(
      reinterpret_cast<void*>(0x0043D000U), nullptr);
  caocao::native::reset_battle_unit_record_build_dependencies();
  return "name=" + vector.name + " events=" + state.events;
}

}  // namespace battle_unit_record_build_test_support
