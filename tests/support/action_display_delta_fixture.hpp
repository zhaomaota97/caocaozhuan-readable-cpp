#pragma once

#include <caocao/native/action_display_delta.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_display_delta_test_support {

struct Vector {
  std::string name;
  std::uint32_t condition = 0;
  std::uint32_t item_value = 0;
  std::uint32_t limit_500 = 0;
  std::uint32_t limit_250 = 0;
  std::uint32_t attack_used = 0;
  std::uint32_t spirit_used = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3]), number(fields[4]), number(fields[5]),
                       number(fields[6])});
  }
  return vectors;
}

inline const void* __fastcall select_record(const void*, void*) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x00710000U));
}

inline std::uint8_t __fastcall condition(const void*, void*) noexcept {
  context().events += "condition=" + hex8(context().vector->condition) + '/';
  return static_cast<std::uint8_t>(context().vector->condition);
}

inline std::uint8_t __fastcall item_value(const void*, void*) noexcept {
  context().events += "item=" + hex8(context().vector->item_value) + '/';
  return static_cast<std::uint8_t>(context().vector->item_value);
}

inline std::uint32_t __fastcall limit_500(const void*, void*) noexcept {
  context().events += "limit=500/";
  return context().vector->limit_500;
}

inline std::uint32_t __fastcall limit_250(const void*, void*) noexcept {
  context().events += "limit=250/";
  return context().vector->limit_250;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::action_display_delta_dependencies() = {
      &select_record,
      &condition,
      &item_value,
      &limit_500,
      &limit_250,
  };
  std::array<std::uint32_t, 6> object{};
  object[4] = vector.attack_used;
  object[5] = vector.spirit_used;
  const auto result = caocao::native::action_display_delta_43c42e(
      object.data(), nullptr, 1U);
  caocao::native::reset_action_display_delta_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + current.events;
}

}  // namespace action_display_delta_test_support
