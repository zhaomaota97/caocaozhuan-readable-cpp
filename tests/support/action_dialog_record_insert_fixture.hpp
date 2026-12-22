#pragma once

#include <caocao/native/action_dialog_record_insert.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_record_insert_test_support {

struct Vector {
  std::string name;
  std::uint32_t index{0};
  std::uint32_t current{0};
  std::array<std::uint8_t, 4> source{};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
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
    std::string index;
    std::string current;
    std::string source;
    fields >> vector.name >> index >> current >> source;
    vector.index = parse_hex(index);
    vector.current = parse_hex(current);
    const auto value = parse_hex(source);
    vector.source = {static_cast<std::uint8_t>(value),
                     static_cast<std::uint8_t>(value >> 8U),
                     static_cast<std::uint8_t>(value >> 16U),
                     static_cast<std::uint8_t>(value >> 24U)};
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint8_t __fastcall locate(
    void*, void*, const std::uint8_t* source) noexcept {
  std::uint32_t value = 0;
  for (std::size_t index = 0; index < 4U; ++index) {
    value |= static_cast<std::uint32_t>(source[index]) << (index * 8U);
  }
  context().events += "locate=" + hex32(value) + ';';
  return static_cast<std::uint8_t>(context().vector->index);
}

inline std::uint32_t __fastcall current(void*, void*) noexcept {
  context().events += "current=1;";
  return 0x12345678U;
}

inline void __fastcall submit(
    void*, void*, std::uint32_t value, void* record) noexcept {
  context().events += "submit=" + hex32(offset32(record)) + ':' +
      hex32(value) + ';';
}

inline caocao::native::ActionDialogRecordInsertDependencies dependencies() {
  return {&locate, &current, &submit};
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
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x54U) = vector.current;
  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_record_insert_dependencies() = dependencies();
  const auto result = insert_action_dialog_record_46ba91(
      object.data(), nullptr, vector.source.data());
  reset_action_dialog_record_insert_dependencies();
  state.events += "return=" + hex32(result) + ';';
  return {state.events, fnv1a(object.data(), object.size())};
}

}  // namespace action_dialog_record_insert_test_support
