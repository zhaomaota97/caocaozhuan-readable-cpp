#pragma once

#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/scene_object_table_lifecycle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_lifecycle_reset_test_support {

constexpr std::size_t kObjectSize = 0x80U;
constexpr std::size_t kNestedSize = 0x140U;
constexpr std::size_t kNestedEntryCount = 0x28U;
using Object = std::array<std::uint8_t, kObjectSize>;
using Nested = std::array<std::uint8_t, kNestedSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::uint32_t wait;
  std::string table;
};

struct Context {
  Object* object = nullptr;
  Nested* nested = nullptr;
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
    std::array<std::string, 5> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2],
                       parse_hex(fields[3]), fields[4]});
  }
  return vectors;
}

inline void store_u32(Object& object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::uint32_t load_u32(const Nested& nested, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, nested.data() + offset, sizeof(value));
  return value;
}

inline std::uint32_t pointer_value(void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void seed_object(Object& object, const std::string& seed) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(seed)));
  }
  store_u32(object, 8U, 0U);
}

inline void build_nested(Object& object, Nested& nested,
                         const std::string& table) {
  nested.fill(static_cast<std::uint8_t>(table == "pattern" ? 0x5aU : 0U));
  for (std::size_t index = 0; index < kNestedEntryCount; ++index) {
    std::uint32_t first = 0U;
    std::uint32_t second = 0U;
    if (table == "pattern") {
      first = pointer_value(nested.data() + index * 4U);
      second = pointer_value(nested.data() + 0xa0U + index * 4U);
    }
    std::memcpy(nested.data() + index * 4U, &first, sizeof(first));
    std::memcpy(nested.data() + 0xa0U + index * 4U, &second, sizeof(second));
  }
  store_u32(object, 0xcU, table == "pattern" ? pointer_value(nested.data()) : 0U);
}

inline void __cdecl pump_messages() noexcept {
  context().trace += "pump;";
}

inline void __stdcall sleep_50(std::uint32_t milliseconds) noexcept {
  context().trace += "sleep=" + std::to_string(milliseconds) + ";";
}

inline int __stdcall get_thread_exit_code(
    void* thread, std::uint32_t* exit_code) noexcept {
  context().trace += "exit=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          thread))) + ";";
  *exit_code = 0x102U;
  return 1;
}

inline void __cdecl release_object(void* pointer) noexcept {
  auto& current = context();
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto nested_base = reinterpret_cast<std::uintptr_t>(current.nested->data());
  const auto object_base = reinterpret_cast<std::uintptr_t>(current.object->data());
  if (address >= nested_base && address < nested_base + kNestedSize) {
    current.trace += "nested=" + hex32(static_cast<std::uint32_t>(
        address - nested_base)) + ";";
  } else if (address >= object_base && address < object_base + kObjectSize) {
    current.trace += "object=" + hex32(static_cast<std::uint32_t>(
        address - object_base)) + ";";
  } else {
    current.trace += "null;";
  }
}

inline void normalize_nested(Nested& nested) {
  const auto base = reinterpret_cast<std::uintptr_t>(nested.data());
  for (std::size_t index = 0; index < kNestedEntryCount; ++index) {
    for (const auto offset : {index * 4U, 0xa0U + index * 4U}) {
      const auto value = static_cast<std::uintptr_t>(load_u32(nested, offset));
      if (value >= base && value < base + kNestedSize) {
        const auto normalized = 0x80000000U |
            static_cast<std::uint32_t>(value - base);
        std::memcpy(nested.data() + offset, &normalized, sizeof(normalized));
      }
    }
  }
}

template <typename Buffer>
inline std::string encode(const Buffer& buffer) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : buffer) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  Object object{};
  Nested nested{};
  seed_object(object, vector.seed);
  build_nested(object, nested, vector.table);
  current.object = &object;
  current.nested = &nested;
  current.trace.clear();
  scene_lifecycle_reset_dependencies() = {
      &pump_messages, &sleep_50, &get_thread_exit_code};
  scene_object_table_lifecycle_dependencies() = {&release_object};

  std::string result = "void";
  if (vector.operation == 0x0040284FU) {
    result = hex32(wait_for_scene_thread_40284f(object.data(), nullptr));
  } else if (vector.operation == 0x004025AEU) {
    reset_scene_lifecycle_4025ae(object.data(), nullptr, vector.wait);
  } else if (vector.operation == 0x0040269BU) {
    terminate_scene_lifecycle_40269b(object.data(), nullptr);
  }
  normalize_nested(nested);
  reset_scene_lifecycle_reset_dependencies();
  reset_scene_object_table_lifecycle_dependencies();
  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += result;
  output += " object=";
  output += encode(object);
  output += " nested=";
  output += encode(nested);
  output += " trace=";
  output += current.trace;
  return output;
}

}  // namespace scene_lifecycle_reset_test_support
