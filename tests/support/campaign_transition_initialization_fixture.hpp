#pragma once

#include <caocao/native/campaign_transition_initialization.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_initialization_test_support {

struct Vector {
  std::string name;
  std::array<std::uint8_t, 3> lookups{};
  std::uint16_t pair{0};
  std::array<std::uint8_t, 3> resources{};
  std::array<std::uint8_t, 2> hits{0xFFU, 0xFFU};
  std::array<std::uint8_t, 2> scan_results{};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::uint16_t coordinate{0};
  std::uint32_t object0c{0};
  std::uint32_t object04{0};
  std::uint32_t record{0};
  std::uint8_t flag10{0};
  std::uint32_t flag08{0};
  std::array<std::uint8_t, 2> source{};
  std::size_t lookup_index{0U};
  std::size_t resource_index{0U};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoul(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open initialization vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string values[12];
    for (auto& value : values) {
      if (!std::getline(fields, value, '\t')) {
        throw std::runtime_error("malformed initialization row");
      }
    }
    Vector vector;
    vector.name = values[0];
    vector.lookups = {
        static_cast<std::uint8_t>(parse_u32(values[1])),
        static_cast<std::uint8_t>(parse_u32(values[2])),
        static_cast<std::uint8_t>(parse_u32(values[3])),
    };
    vector.pair = static_cast<std::uint16_t>(parse_u32(values[4]));
    vector.resources = {
        static_cast<std::uint8_t>(parse_u32(values[5])),
        static_cast<std::uint8_t>(parse_u32(values[6])),
        static_cast<std::uint8_t>(parse_u32(values[7])),
    };
    vector.hits = {
        static_cast<std::uint8_t>(parse_u32(values[8])),
        static_cast<std::uint8_t>(parse_u32(values[10])),
    };
    vector.scan_results = {
        static_cast<std::uint8_t>(parse_u32(values[9])),
        static_cast<std::uint8_t>(parse_u32(values[11])),
    };
    vectors.push_back(vector);
  }
  if (vectors.empty()) throw std::runtime_error("initialization file is empty");
  return vectors;
}

inline std::uint8_t __fastcall lookup(
    const std::uint16_t* identifier, void*) noexcept {
  auto& current = context();
  const auto index = current.lookup_index++;
  const auto result = current.vector->lookups[index];
  current.trace += "lookup=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(identifier))) + ':' +
      hex_byte(result) + ';';
  return result;
}

inline const std::uint8_t* __fastcall coordinates(
    const void* record, void*) noexcept {
  context().trace += "coordinates=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) + ';';
  return context().source.data();
}

inline void* __fastcall copy_coordinates(
    void* destination, void*, const std::uint8_t* source) noexcept {
  auto* const output = static_cast<std::uint8_t*>(destination);
  output[0] = source[0];
  output[1] = source[1];
  context().trace += "copy=" + hex_byte(source[0]) + ':' +
      hex_byte(source[1]) + ';';
  return destination;
}

inline std::uint32_t __cdecl query_resource(
    std::uint32_t identifier) noexcept {
  auto& current = context();
  std::uint8_t result = 0U;
  if (current.resource_index < 3U) {
    result = current.vector->resources[current.resource_index++];
  } else if (identifier ==
             static_cast<std::uint32_t>(current.vector->hits[0]) + 3U) {
    result = current.vector->scan_results[0];
  } else if (identifier ==
             static_cast<std::uint32_t>(current.vector->hits[1]) + 3U) {
    result = current.vector->scan_results[1];
  }
  current.trace += "resource=" + hex32(identifier) + ':' +
      hex_byte(result) + ';';
  return result;
}

inline std::uint8_t __fastcall record_byte(
    const void* record, void*) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto index = static_cast<std::uint8_t>(
      (address - 0x004A1140U) / 0x19U);
  std::uint8_t result = 0U;
  if (index == context().vector->hits[0]) result = 1U;
  if (index == context().vector->hits[1]) result = 1U;
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.coordinate = 0U;
  current.object0c = 0U;
  current.object04 = 0U;
  current.record = 0U;
  current.flag10 = 0U;
  current.flag08 = 0U;
  current.source = {
      static_cast<std::uint8_t>(vector.pair),
      static_cast<std::uint8_t>(vector.pair >> 8U),
  };
  current.lookup_index = 0U;
  current.resource_index = 0U;
  caocao::native::campaign_transition_initialization_dependencies() = {
      &lookup,
      &coordinates,
      &copy_coordinates,
      &query_resource,
      &record_byte,
      &current.coordinate,
      &current.object0c,
      &current.object04,
      &current.record,
      &current.flag10,
      &current.flag08,
  };
  caocao::native::initialize_campaign_transition_434f84();
  caocao::native::reset_campaign_transition_initialization_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " coordinate=" + hex32(current.coordinate) +
      " object0c=" + hex32(current.object0c) +
      " object04=" + hex32(current.object04) +
      " record=" + hex32(current.record) +
      " flag10=" + hex_byte(current.flag10) +
      " flag08=" + hex32(current.flag08);
}

}  // namespace campaign_transition_initialization_test_support
