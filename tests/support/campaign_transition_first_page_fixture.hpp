#pragma once

#include <caocao/native/campaign_transition_first_page.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_first_page_test_support {

struct Vector {
  std::string name;
  std::uint16_t coordinate{0};
  std::uint32_t object{0};
  std::uint32_t restore_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::uint16_t coordinate{0};
  std::uint32_t object{0};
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open first-page vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string values[4];
    for (auto& value : values) {
      if (!std::getline(fields, value, '\t')) {
        throw std::runtime_error("malformed first-page row");
      }
    }
    vectors.push_back({
        values[0],
        static_cast<std::uint16_t>(parse_u32(values[1])),
        parse_u32(values[2]),
        parse_u32(values[3]),
    });
  }
  if (vectors.empty()) throw std::runtime_error("first-page file is empty");
  return vectors;
}

inline std::uintptr_t __fastcall initialize_pair(
    void* pair, void*) noexcept {
  static_cast<std::uint8_t*>(pair)[0] = 0x5AU;
  static_cast<std::uint8_t*>(pair)[1] = 0xA5U;
  context().trace += "pair;";
  return reinterpret_cast<std::uintptr_t>(pair);
}

inline std::uint32_t __fastcall restore(
    void* receiver, void*, std::uintptr_t text,
    std::uint32_t mode) noexcept {
  context().trace += "restore=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(static_cast<std::uint32_t>(text)) + ':' + hex32(mode) + ';';
  return context().vector->restore_result;
}

inline void __cdecl mark_tile(std::uint32_t coordinate) noexcept {
  context().trace += "mark=" + hex32(coordinate & 0xFFFFU) + ';';
}

inline void __cdecl clear_tile(std::uint32_t coordinate) noexcept {
  context().trace += "clear=" + hex32(coordinate & 0xFFFFU) + ';';
}

inline void __fastcall select(
    void* receiver, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(action) + ':' + hex32(static_cast<std::uint32_t>(target)) +
      ':' + hex32(state) + ':' + hex32(first) + ':' + hex32(second) + ':' +
      hex32(third) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept { context().trace += "wait;"; }

inline void __fastcall reset(
    void* receiver, void*) noexcept {
  context().trace += "reset=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ';';
}

inline void __fastcall event(
    void* receiver, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  context().trace += "event=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(action) + ':' + hex32(value) + ':' + hex32(first) + ':' +
      hex32(second) + ';';
}

inline void __fastcall refresh(void* receiver, void*) noexcept {
  context().trace += "refresh=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ';';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.coordinate = vector.coordinate;
  current.object = vector.object;
  caocao::native::campaign_transition_first_page_dependencies() = {
      &initialize_pair,
      &restore,
      &mark_tile,
      &clear_tile,
      &select,
      &set_deadline,
      &wait,
      &reset,
      &event,
      &refresh,
      &current.coordinate,
      &current.object,
  };
  caocao::native::render_campaign_transition_first_page_43353c();
  caocao::native::reset_campaign_transition_first_page_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " coordinate=" + hex32(current.coordinate) +
      " object=" + hex32(current.object);
}

}  // namespace campaign_transition_first_page_test_support
