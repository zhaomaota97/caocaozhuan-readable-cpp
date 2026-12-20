#pragma once

#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace atl_destructor_wrappers_test_support {

constexpr std::size_t kObjectSize = 0x80U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
};

struct Context {
  Buffer* object = nullptr;
  std::string trace;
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2]});
  }
  return vectors;
}

inline std::uint32_t offset_of(const void* pointer) {
  const auto numeric = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  return static_cast<std::uint32_t>(numeric - base);
}

inline std::uint32_t __fastcall call_40e460(void* object, void*) noexcept {
  context().trace += "small=" + hex32(offset_of(object)) + ";";
  return 0;
}

inline void __fastcall call_46279f(void* object) noexcept {
  context().trace += "base=" + hex32(offset_of(object)) + ";";
}

inline std::string encode(const Buffer& object) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  Buffer object{};
  current.object = &object;
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }

  caocao::native::small_passthrough_wrapper_dependencies().call_40e460 =
      &call_40e460;
  caocao::native::native_object_lifecycle_dependencies().
      destroy_base_object_46279f = &call_46279f;
  if (vector.operation == 0x00472EF0U) {
    caocao::native::destroy_lambda_472ef0(object.data(), nullptr);
  } else if (vector.operation == 0x00472F10U) {
    caocao::native::destroy_lambda_members_472f10(object.data(), nullptr);
  } else if (vector.operation == 0x00475880U) {
    caocao::native::destroy_atl_window_module_475880(object.data(), nullptr);
  } else {
    caocao::native::reset_small_passthrough_wrapper_dependencies();
    caocao::native::reset_native_object_lifecycle_dependencies();
    current.object = nullptr;
    return {};
  }
  caocao::native::reset_small_passthrough_wrapper_dependencies();
  caocao::native::reset_native_object_lifecycle_dependencies();

  const auto row = "name=" + vector.name + " object=" + encode(object) +
                   " events=" + current.trace;
  current.object = nullptr;
  return row;
}

}  // namespace atl_destructor_wrappers_test_support
