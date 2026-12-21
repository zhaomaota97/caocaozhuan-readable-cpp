#pragma once

#include <caocao/native/object_storage_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace object_storage_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t fill;
  std::uint32_t field_14;
  std::uint32_t field_520;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string fill;
    std::string field_14;
    std::string field_520;
    if (!(row >> vector.name >> fill >> field_14 >> field_520)) continue;
    vector.fill = parse_hex(fill);
    vector.field_14 = parse_hex(field_14);
    vector.field_520 = parse_hex(field_520);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* __fastcall capture_identity(void* object, void*) noexcept;

inline void __stdcall capture_repeat(
    void* cursor, std::uint32_t stride, std::int32_t count,
    caocao::native::ObjectRangeCallback callback) noexcept {
  const auto callback_text = callback == &capture_identity
      ? std::string("identity")
      : "unexpected:" +
          hex32(address_of(reinterpret_cast<const void*>(callback)));
  context().events += "repeat:offset=" +
      hex32(address_of(cursor) - address_of(context().object)) +
      ":stride=" + hex32(stride) + ":count=" + hex32(count) +
      ":callback=" + callback_text + ";";
}

inline void* __fastcall capture_identity(
    void* object, void*) noexcept {
  context().events += "identity:offset=" +
      hex32(address_of(object) - address_of(context().object)) + ";";
  return object;
}

inline caocao::native::ObjectStorageInitializationDependencies dependencies() {
  return {&capture_repeat, &capture_identity};
}

inline std::array<std::uint8_t, 0x524> initial_object(const Vector& input) {
  std::array<std::uint8_t, 0x524> object{};
  object.fill(static_cast<std::uint8_t>(input.fill));
  std::memcpy(object.data() + 0x14, &input.field_14, sizeof(input.field_14));
  std::memcpy(object.data() + 0x520,
              &input.field_520, sizeof(input.field_520));
  return object;
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  auto object = initial_object(input);
  current.object = object.data();

  using namespace caocao::native;
  reset_object_storage_initialization_dependencies();
  object_storage_initialization_dependencies() = dependencies();
  const auto* const result = initialize_object_storage_44f8a0(
      object.data(), nullptr);
  reset_object_storage_initialization_dependencies();
  current.object = nullptr;

  return "name=" + input.name + " result=" +
      hex32(address_of(result) - address_of(object.data())) +
      " events=" + current.events + "after=" +
      hex_bytes(object.data(), object.size());
}

}  // namespace object_storage_initialization_test_support
