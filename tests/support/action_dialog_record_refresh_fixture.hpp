#pragma once

#include <caocao/native/action_dialog_record_refresh.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_record_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t holder{0};
  std::uint32_t controller{0};
  std::uint32_t multiplier{0};
  std::uint32_t offset{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string holder;
    std::string controller;
    std::string multiplier;
    std::string offset;
    fields >> vector.name >> holder >> controller >> multiplier >> offset;
    vector.holder = parse_hex(holder);
    vector.controller = parse_hex(controller);
    vector.multiplier = parse_hex(multiplier);
    vector.offset = parse_hex(offset);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t predicate_result(std::uint32_t action) noexcept {
  const auto& vector = *context().vector;
  return vector.controller ^ (action * 0x01010101U) ^ 0x9e3779b9U;
}

inline std::uint32_t __fastcall field(const void* holder, void*) noexcept {
  context().events += "field=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(holder))) + ';';
  return context().vector->controller;
}

inline std::uint32_t __fastcall predicate(
    void*, void*, std::uint32_t action) noexcept {
  const auto result = predicate_result(action);
  context().events += "eval=" + hex32(action) + ':' + hex32(result) + ';';
  return result;
}

inline void __fastcall refresh(void*, void*) noexcept {
  context().events += "refresh=1;";
}

inline caocao::native::ActionDialogRecordRefreshDependencies dependencies() {
  return {&field, &predicate, &refresh};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  for (std::size_t index = 0; index < 200U; ++index) {
    const auto action = static_cast<std::uint8_t>(
        index * vector.multiplier + vector.offset);
    object[0x58U + index * 8U] = action;
  }
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x50U) = vector.holder;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_dialog_record_refresh_dependencies() = dependencies();
  refresh_action_dialog_records_46bb6f(object.data(), nullptr);
  reset_action_dialog_record_refresh_dependencies();
  return {current.events, fnv1a(object.data() + 0x58U, 200U * 8U)};
}

}  // namespace action_dialog_record_refresh_test_support
