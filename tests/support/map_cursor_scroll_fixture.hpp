#pragma once

#include <caocao/native/map_cursor_scroll.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_cursor_scroll_test_support {

struct Vector {
  std::string name;
  std::string queries;
  std::string timing;
  std::uint8_t record_byte;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string record;
    if (!(row >> vector.name >> vector.queries >> vector.timing >> record)) {
      continue;
    }
    vector.record_byte = static_cast<std::uint8_t>(parse_hex(record));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

struct Context {
  const Vector* active{};
  std::size_t query_index{};
  std::size_t timing_index{};
  std::string trace;
  std::array<std::uint8_t, 6> record{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void select_cursor(std::int32_t value) noexcept {
  context().trace += "cursor:" + std::to_string(value & 0xFF) + ';';
}

inline void __fastcall store_state(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "state:" + std::to_string(value & 0xFFU) + ';';
}

inline void start_delay(std::int32_t value) noexcept {
  context().trace += "delay:" + std::to_string(value) + ';';
}

inline std::uint32_t interaction_code() noexcept {
  const auto& active = *context().active;
  const auto value = context().query_index < active.queries.size()
      ? active.queries[context().query_index++] : '1';
  context().trace += "query:";
  context().trace += value;
  context().trace += ';';
  return value == '0' ? 0U : 1U;
}

inline std::uint32_t __fastcall timing_ready(const void*, void*) noexcept {
  const auto& active = *context().active;
  const auto value = context().timing_index < active.timing.size()
      ? active.timing[context().timing_index++] : '1';
  context().trace += "timing:";
  context().trace += value;
  context().trace += ';';
  return value == '0' ? 0U : 1U;
}

inline void __fastcall refresh_cursor(void*, void*) noexcept {
  context().trace += "refresh-cursor;";
}

inline void __fastcall increment_record(std::uint8_t*) noexcept {
  context().trace += "increment;";
  auto& byte = context().record[5];
  byte = static_cast<std::uint8_t>((byte + 1U) & 7U);
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().trace += "refresh-map;";
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.query_index = 0;
  current.timing_index = 0;
  current.trace.clear();
  current.record.fill(0);
  current.record[5] = vector.record_byte;
  std::array<std::uint8_t, 8> object{};

  reset_map_cursor_scroll_dependencies();
  auto& hooks = map_cursor_scroll_dependencies();
  hooks.select_cursor_42b81b = &select_cursor;
  hooks.store_state_453e81 = &store_state;
  hooks.start_delay_42c4cb = &start_delay;
  hooks.interaction_code_42c56b = &interaction_code;
  hooks.timing_ready_42f7f0 = &timing_ready;
  hooks.refresh_cursor_453ea8 = &refresh_cursor;
  hooks.increment_record_05_406730 = &increment_record;
  hooks.refresh_map_453b13 = &refresh_map;
  scroll_map_cursor_455cb2(object.data(), nullptr);

  reset_map_cursor_scroll_dependencies();
  current.active = nullptr;
  return "name=" + vector.name + " trace=" + current.trace +
      " record=" + hex2(current.record[5]);
}

}  // namespace map_cursor_scroll_test_support
