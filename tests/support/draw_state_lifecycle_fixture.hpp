#pragma once

#include <caocao/native/draw_state_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace draw_state_lifecycle_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t seed = 0;
  std::uint32_t depth = 0;
  std::uint32_t root_active = 0;
  std::uint32_t child_active = 0;
  std::uint32_t child_destroy_result = 0;
  std::uint32_t helper_result = 0;
  std::uint32_t base_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x18>* root = nullptr;
  std::array<std::uint8_t, 0x18>* child1 = nullptr;
  std::array<std::uint8_t, 0x18>* child2 = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8])});
  }
  return vectors;
}

inline std::uint32_t load_u32(const void* address) {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

inline void store_u32(void* address, std::uint32_t value) {
  std::memcpy(address, &value, sizeof(value));
}

inline void* at(std::array<std::uint8_t, 0x18>& object,
                std::size_t offset) {
  return object.data() + offset;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string tag(std::uint32_t value) {
  auto& current = context();
  if (value == 0U) return "null";
  if (value == pointer_value(current.root->data())) return "root";
  if (value == pointer_value(current.child1->data())) return "child1";
  if (value == pointer_value(current.child2->data())) return "child2";
  return hex32(value);
}

inline std::uint32_t __stdcall enable_window(
    std::uint32_t window, std::uint32_t enable) noexcept {
  context().events += "enable:window=" + tag(window) +
      ":value=" + hex32(enable) + ";";
  return 1U;
}

inline std::uint32_t __fastcall destroy_child(
    void* object, void*, std::uint32_t flags) noexcept {
  context().events += "free-child:object=" + tag(pointer_value(object)) +
      ":flags=" + hex32(flags) + ";";
  return context().vector->child_destroy_result;
}

inline std::uint32_t __fastcall unregister_base(void* object, void*) noexcept {
  context().events += "unregister:object=" + tag(pointer_value(object)) + ";";
  return context().vector->helper_result;
}

inline std::uint32_t __fastcall destroy_base(void* object, void*) noexcept {
  context().events += "base:object=" + tag(pointer_value(object)) + ";";
  return context().vector->base_result;
}

inline void install_dependencies() {
  caocao::native::draw_state_lifecycle_dependencies() = {
      &enable_window, &destroy_child, &unregister_base, &destroy_base,
  };
}

inline std::string object_text(const std::array<std::uint8_t, 0x18>& object) {
  std::ostringstream stream;
  for (std::size_t offset = 0; offset < object.size(); offset += 4U) {
    if (offset != 0U) stream << ',';
    stream << tag(load_u32(object.data() + offset));
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  std::array<std::uint8_t, 0x18> root{};
  std::array<std::uint8_t, 0x18> child1{};
  std::array<std::uint8_t, 0x18> child2{};
  root.fill(static_cast<std::uint8_t>(vector.seed));
  child1.fill(static_cast<std::uint8_t>(vector.seed));
  child2.fill(static_cast<std::uint8_t>(vector.seed));
  current.vector = &vector;
  current.root = &root;
  current.child1 = &child1;
  current.child2 = &child2;
  current.events.clear();

  for (std::uint32_t depth = 0; depth < 3U; ++depth) {
    auto& object = depth == 0U ? root : depth == 1U ? child1 : child2;
    store_u32(at(object, 0x0C), 0U);
    store_u32(at(object, 8), 0x10000000U + depth);
    store_u32(at(object, 0x10), 0xD0000000U + depth);
    store_u32(at(object, 0x14),
              depth == 0U ? vector.root_active : vector.child_active);
  }
  if (vector.depth >= 1U) store_u32(at(root, 0x0C), pointer_value(child1.data()));
  if (vector.depth >= 2U) store_u32(at(child1, 0x0C), pointer_value(child2.data()));

  install_dependencies();
  std::uint32_t result = 0;
  if (vector.operation == 0x0046E377U) {
    result = cleanup_draw_state_46e377(root.data(), nullptr);
  } else if (vector.operation == 0x0046E77EU) {
    result = destroy_child_draw_state_46e77e(root.data(), nullptr);
  } else if (vector.operation == 0x0046E749U) {
    result = disable_and_unregister_46e749(root.data(), nullptr);
  }
  reset_draw_state_lifecycle_dependencies();

  (void)result;
  return "name=" + vector.name + " result=void" +
      " root=" + object_text(root) + " child1=" + object_text(child1) +
      " child2=" + object_text(child2) + " events=" + current.events;
}

}  // namespace draw_state_lifecycle_test_support
