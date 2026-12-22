#pragma once

#include <caocao/native/action_dialog_constructor.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_constructor_test_support {

struct Vector {
  std::string name;
  std::uint32_t seed{0};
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
    std::string seed;
    fields >> vector.name >> seed;
    vector.seed = parse_hex(seed);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint32_t pointer32(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* __fastcall initialize(void* subobject, void*) noexcept {
  context().events += "init=" + hex32(offset32(subobject)) + ';';
  return subobject;
}

inline void store(std::uint32_t offset, std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(
      const_cast<void*>(context().receiver));
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline void __fastcall store_primary(
    void* subobject, void*, std::uint32_t value) noexcept {
  context().events += "store-primary=" + hex32(offset32(subobject)) + ':' +
      hex32(value - static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          context().receiver))) + ';';
  store(offset32(subobject) + 0x50U, value);
}

inline void __fastcall store_secondary(
    void* subobject, void*, std::uint32_t value) noexcept {
  context().events += "store-secondary=" + hex32(offset32(subobject)) + ':' +
      hex32(value - static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          context().receiver))) + ';';
  store(offset32(subobject) + 0x24U, value);
}

inline caocao::native::ActionDialogConstructorDependencies dependencies() {
  return {&initialize, &initialize, &store_primary, &store_secondary};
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
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(vector.seed + index);
  }
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_constructor_dependencies() = dependencies();
  const auto returned = construct_action_dialog_46bfa5(object.data(), nullptr);
  reset_action_dialog_constructor_dependencies();
  current.events += returned == object.data() ? "return=1;" : "return=0;";
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x58U) = 0x6a0U;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x6c4U) = 0x08U;
  const auto word = [&object](std::size_t offset) {
    return *reinterpret_cast<const std::uint32_t*>(object.data() + offset);
  };
  current.events += "words=" + hex32(word(0)) + ':' + hex32(word(8)) + ':' +
      hex32(word(0x50)) + ':' + hex32(word(0x58)) + ':' +
      hex32(word(0x6a0)) + ':' + hex32(word(0x6c4)) + ';';
  return {current.events, fnv1a(object.data(), object.size())};
}

}  // namespace action_dialog_constructor_test_support
