#pragma once

#include <caocao/native/resource_record_loaders.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace resource_record_loaders_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t destination;
  std::uint32_t record_index;
  std::uint8_t initial_tail;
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

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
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
    std::array<std::string, 5> fields;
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
        parse_hex(fields[3]),
        static_cast<std::uint8_t>(parse_hex(fields[4]))});
  }
  return vectors;
}

inline std::uint32_t __fastcall copy_resource_record_loader_dependencies(
    void* receiver, void*, std::uint32_t offset,
    void* destination, std::uint32_t byte_count) noexcept {
  context().events = "copy:object=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) +
      ":offset=" + hex32(offset) +
      ":buffer=" + hex32(context().vector->destination) +
      ":bytes=" + hex32(byte_count) + ";";
  return 0;
}

inline void install_dependencies() {
  caocao::native::resource_record_loader_dependencies() = {
      &copy_resource_record_loader_dependencies,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  std::array<std::uint8_t, 201> buffer{};
  buffer.fill(vector.initial_tail);
  using namespace caocao::native;
  switch (vector.operation) {
    case 0x0040BF56U:
      load_resource_record(buffer.data(), vector.record_index);
      break;
    case 0x0040BF82U:
      load_resource_records_96(buffer.data(), vector.record_index);
      break;
    case 0x0040BFA4U:
      load_resource_records_fa(buffer.data(), vector.record_index);
      break;
    case 0x0040BFC6U:
      load_resource_records_15e(buffer.data(), vector.record_index);
      break;
    case 0x0040BFE8U:
      load_resource_records_1c2(buffer.data(), vector.record_index);
      break;
    case 0x0040C00DU:
      load_resource_records_28a(buffer.data(), vector.record_index);
      break;
    default:
      reset_resource_record_loader_dependencies();
      return {};
  }

  reset_resource_record_loader_dependencies();
  return "name=" + vector.name + " tail=" + hex8(buffer[200]) +
      " events=" + current.events;
}

}  // namespace resource_record_loaders_test_support
