#pragma once

#include <caocao/native/text_window_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_window_lifecycle_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t initial_vtable;
  std::uint32_t base_result;
  std::uint32_t member_result;
  std::uint32_t destroy_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]), parse_hex(fields[6])});
  }
  return vectors;
}

inline std::uint32_t __fastcall construct_base(
    void*, void*) noexcept {
  context().events += "base:object=" +
      hex32(context().vector->receiver) + ";";
  return context().vector->base_result;
}

inline std::uint32_t __fastcall construct_member(
    void*, void*) noexcept {
  context().events += "member:object=" +
      hex32(context().vector->receiver + 0x2CU) + ";";
  return context().vector->member_result;
}

inline std::uint32_t __fastcall destroy_member(
    void*, void*) noexcept {
  context().events += "member:object=" +
      hex32(context().vector->receiver + 0x2CU) + ";";
  return context().vector->member_result;
}

inline std::uint32_t __fastcall destroy_base(
    void*, void*) noexcept {
  context().events += "base:object=" +
      hex32(context().vector->receiver) + ";";
  return context().vector->destroy_result;
}

inline void install_dependencies() {
  caocao::native::text_window_lifecycle_dependencies() = {
      &construct_base, &construct_member, &destroy_member, &destroy_base,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  std::array<std::uint32_t, 13> object{};
  object[0] = vector.initial_vtable;
  auto* receiver = reinterpret_cast<void*>(object.data());
  using namespace caocao::native;
  std::uint32_t result = 0;
  if (vector.operation == 0x0040DEC0U) {
    (void)construct_text_window_default_construct_text_window(receiver, nullptr);
    result = vector.receiver;
  } else {
    result = destroy_text_window(receiver, nullptr);
  }
  reset_text_window_lifecycle_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " vtable=" + hex32(object[0]) + " events=" + current.events;
}

}  // namespace text_window_lifecycle_test_support
