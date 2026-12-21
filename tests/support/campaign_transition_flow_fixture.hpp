#pragma once

#include <caocao/native/campaign_transition_flow.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_flow_test_support {

struct Vector {
  std::string name;
  std::uint32_t prepare{0};
  std::uint32_t queries[3]{};
  std::uint8_t flag10{0};
  std::uint32_t value08{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::size_t query_index{0U};
  std::uint8_t flag10{0U};
  std::uint32_t value08{0U};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoul(text, &consumed, 0);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void event(const char* name) {
  context().trace += name;
  context().trace += ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open transition-flow vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string values[7];
    for (auto& value : values) {
      if (!std::getline(fields, value, '\t')) {
        throw std::runtime_error("malformed transition-flow row");
      }
    }
    Vector vector;
    vector.name = values[0];
    vector.prepare = parse_u32(values[1]);
    vector.queries[0] = parse_u32(values[2]);
    vector.queries[1] = parse_u32(values[3]);
    vector.queries[2] = parse_u32(values[4]);
    vector.flag10 = static_cast<std::uint8_t>(parse_u32(values[5]));
    vector.value08 = parse_u32(values[6]);
    vectors.push_back(vector);
  }
  if (vectors.empty()) throw std::runtime_error("transition-flow file is empty");
  return vectors;
}

inline void __cdecl initialize() noexcept { event("init"); }
inline std::uint32_t __cdecl prepare() noexcept {
  event("prepare");
  return context().vector->prepare;
}
inline void __cdecl first_page() noexcept { event("first"); }
inline std::uint32_t __cdecl query() noexcept {
  const auto index = context().query_index++;
  const auto value = context().vector->queries[index];
  context().trace += "query" + std::to_string(index + 1U) + '=' +
      hex32(value) + ';';
  return value;
}
inline void __cdecl second_page() noexcept { event("second"); }
inline void __cdecl third_page() noexcept { event("third"); }
inline void __cdecl fourth_page() noexcept { event("fourth"); }
inline void __cdecl finish_common() noexcept { event("finish"); }
inline void __cdecl conditional_a() noexcept { event("conditional-a"); }
inline void __cdecl conditional_b() noexcept { event("conditional-b"); }
inline std::uint32_t __fastcall restore(
    void* receiver, void*, std::uintptr_t text,
    std::uint32_t mode) noexcept {
  context().trace += "restore=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(receiver))) +
      ':' + hex32(static_cast<std::uint32_t>(text)) + ':' + hex32(mode) + ';';
  return 0U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.query_index = 0U;
  current.flag10 = vector.flag10;
  current.value08 = vector.value08;
  caocao::native::campaign_transition_flow_dependencies() = {
      &initialize,
      &prepare,
      &first_page,
      &query,
      &second_page,
      &third_page,
      &fourth_page,
      &finish_common,
      &conditional_a,
      &conditional_b,
      &restore,
      &current.flag10,
      &current.value08,
  };
  caocao::native::render_campaign_transition_flow_433359();
  caocao::native::reset_campaign_transition_flow_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace campaign_transition_flow_test_support
