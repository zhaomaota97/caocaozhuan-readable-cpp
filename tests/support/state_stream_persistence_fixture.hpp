#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/record_stream_codecs.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/state_stream_persistence.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace state_stream_persistence_test_support {

struct Vector {
  std::string name;
  std::uint32_t fill;
  std::uint32_t record;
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
    std::string record;
    if (!(row >> vector.name >> fill >> record)) continue;
    vector.fill = parse_hex(fill);
    vector.record = parse_hex(record);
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
  std::array<std::uint8_t, 0x5000> stream{};
  std::array<std::uint8_t, 0x19000> map_container{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void __cdecl capture_cursor(std::int32_t cursor) noexcept {
  context().events += "update=" + hex32(static_cast<std::uint32_t>(cursor)) +
      ";";
}

inline std::uint32_t __fastcall capture_lookup(
    void* container, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(container);
  if (address == 0x004AF490U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        context().stream.data() + offset));
  }
  if (address == 0x004AEB38U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        context().map_container.data() + offset));
  }
  return 0;
}

inline std::uint32_t __fastcall capture_read(
    void* file, void*, std::uint32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  (void)file;
  context().events += "read=" + hex32(offset) + ":" + hex32(bytes) + ";";
  std::memcpy(buffer, context().stream.data(), bytes);
  return bytes;
}

inline std::uint32_t __fastcall capture_write(
    void* file, void*, std::uint32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  (void)file;
  (void)buffer;
  context().events += "write=" + hex32(offset) + ":" + hex32(bytes) + ";";
  return bytes;
}

inline std::uint8_t __fastcall capture_record(
    const void*, void*) noexcept {
  return static_cast<std::uint8_t>(context().vector->record);
}

inline const char* __cdecl capture_title() noexcept {
  return "hero";
}

inline void __cdecl capture_copy(const void* source, void* destination,
                                 std::uint32_t bytes) noexcept {
  caocao::native::copy_bytes_47fcfd(source, destination, bytes);
}

inline caocao::native::StateStreamPersistenceDependencies dependencies() {
  using namespace caocao::native;
  return {
      &capture_cursor,
      &capture_lookup,
      &capture_read,
      &capture_write,
      &capture_record,
      &capture_title,
      &capture_copy,
      &string_copy_47fc7d,
      &write_unit_state_44f153,
      &read_unit_state_44f384,
      &write_class_state_442bf6,
      &read_class_state_442e26,
  };
}

inline void seed_object(std::array<std::uint8_t, 0x520>& object,
                        std::uint8_t fill) noexcept {
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(fill + index * 3U);
  }
}

inline void seed_stream(std::array<std::uint8_t, 0x5000>& stream,
                        std::uint8_t fill, std::uint32_t stride) noexcept {
  for (std::size_t index = 0; index < stream.size(); ++index) {
    stream[index] = static_cast<std::uint8_t>(fill + index * stride);
  }
}

inline void seed_records(std::uint8_t fill) noexcept {
  auto* const records = caocao::native::differential_unit_record_4b2c50(0U);
  for (std::size_t index = 0; index < 0x73U * 0x24U; ++index) {
    records[index] = static_cast<std::uint8_t>(fill + index * 9U);
  }
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  const auto fill = static_cast<std::uint8_t>(input.fill);
  std::string result = "name=" + input.name + " ";

  using namespace caocao::native;
  reset_state_stream_persistence_dependencies();
  state_stream_persistence_dependencies() = dependencies();

  {
    current.events.clear();
    std::array<std::uint8_t, 0x520> object{};
    seed_object(object, fill);
    seed_records(fill);
    current.stream.fill(0xCC);
    current.map_container.fill(0xCC);
    write_state_stream_44f5be(object.data(), nullptr, nullptr);
    result += "save:" + current.events + "stream=" +
        hex_bytes(current.stream.data(), 0x1703U) + ";map=" +
        hex_bytes(current.map_container.data() + 0xC80U, 0x640U) + ";";
  }

  {
    current.events.clear();
    std::array<std::uint8_t, 0x520> object{};
    seed_object(object, fill);
    seed_records(fill);
    seed_stream(current.stream, fill, 7U);
    current.map_container.fill(0xDD);
    read_state_stream_44f6e6(object.data(), nullptr, nullptr);
    std::size_t class_bytes = 0x73U * 0x24U;
    result += "load:" + current.events + "object=" +
        hex_bytes(object.data(), object.size()) + ";classes=" +
        hex_bytes(differential_unit_records_4b2c50(class_bytes),
                  class_bytes) +
        ";stream=" + hex_bytes(current.stream.data(), 0x1703U) + ";map=" +
        hex_bytes(current.map_container.data() + 0xC80U, 0x640U) + ";";
  }

  reset_state_stream_persistence_dependencies();
  return result;
}

}  // namespace state_stream_persistence_test_support
