#pragma once

#include <caocao/native/unit_action_growth.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_action_growth_test_support {

struct Vector {
  std::string name;
  std::uint32_t record_seed = 0U;
  std::uint32_t action_index = 0U;
  std::uint32_t mode = 0U;
  std::uint32_t growth_count = 0U;
  std::uint32_t class_result = 0U;
  std::uint32_t global_mode_result = 0U;
  std::array<std::int32_t, 7> growth_results{};
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  void* unit_record = nullptr;
  std::uint32_t fixed_va = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.record_seed = parse_hex(columns[1]);
    vector.action_index = parse_hex(columns[2]);
    vector.mode = parse_hex(columns[3]);
    vector.growth_count = parse_hex(columns[4]);
    vector.class_result = parse_hex(columns[5]);
    vector.global_mode_result = parse_hex(columns[6]);
    for (std::size_t index = 0U; index < vector.growth_results.size(); ++index) {
      vector.growth_results[index] =
          static_cast<std::int32_t>(parse_hex(columns[7U + index]));
    }
    vector.expected = columns[14];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string label(const void* receiver) {
  const auto address = reinterpret_cast<std::uintptr_t>(receiver);
  if (receiver == context().unit_record) return "unit";
  if (address == static_cast<std::uintptr_t>(context().fixed_va)) {
    return "fixed";
  }
  if (address == 0x004b0770U) return "modeglobal";
  return "other";
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::uint8_t __fastcall class_row(
    const void* receiver, void*) noexcept {
  const auto result =
      static_cast<std::uint8_t>(context().vector->class_result);
  trace("class:" + label(receiver) + ':' + hex32(result));
  return result;
}

inline std::uint8_t __fastcall global_mode(
    const void* receiver, void*) noexcept {
  const auto result =
      static_cast<std::uint8_t>(context().vector->global_mode_result);
  trace("modeglobal:" + label(receiver) + ':' + hex32(result));
  return result;
}

inline void __fastcall store_class_row(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("storeclass:" + label(receiver) + ':' + hex32(value));
}

inline void __fastcall store_growth_count(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("storecount:" + label(receiver) + ':' + hex32(value));
}

inline std::int32_t __fastcall calculate_growth(
    const void* receiver, void*, std::uint32_t lane) noexcept {
  const auto index = static_cast<std::size_t>(lane & 7U);
  const auto result = index < context().vector->growth_results.size()
                          ? context().vector->growth_results[index] : 0;
  trace("growth:" + label(receiver) + ':' + hex32(lane) + ':' +
        hex32(static_cast<std::uint32_t>(result)));
  return result;
}

inline void __fastcall increment_value(
    void* receiver, void*, std::uint8_t lane,
    std::int32_t amount) noexcept {
  trace("increment:" + label(receiver) + ':' + hex32(lane) + ':' +
        hex32(static_cast<std::uint32_t>(amount)));
}

inline caocao::native::UnitActionGrowthDependencies dependencies() {
  return {&store_class_row,
          &store_growth_count,
          &class_row,
          &global_mode,
          &calculate_growth,
          &increment_value};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> record;
  record.fill(static_cast<std::uint8_t>(vector.record_seed));
  std::memcpy(record.data(), &vector.action_index, sizeof(vector.action_index));
  auto& current = context();
  current.vector = &vector;
  current.unit_record = record.data();
  current.fixed_va = 0x004a1b68U + vector.action_index * 0x48U;
  current.events.clear();

  caocao::native::unit_action_growth_dependencies() = dependencies();
  caocao::native::update_unit_action_growth(
      record.data(), nullptr, vector.mode, vector.growth_count);
  caocao::native::reset_unit_action_growth_dependencies();

  return "name=" + vector.name + " record=" +
         hex_bytes(record.data(), record.size()) + " events=" +
         current.events;
}

}  // namespace unit_action_growth_test_support
