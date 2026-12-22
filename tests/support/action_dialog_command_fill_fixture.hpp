#pragma once

#include <caocao/native/action_dialog_setup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_command_fill_test_support {

struct Vector {
  std::string name;
  std::uint32_t binding_mask = 0;
  std::uint32_t notify_start = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t notify_count = 0;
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

inline std::uint32_t parse_hex(const std::string& value) {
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
    std::istringstream fields(line);
    Vector vector;
    std::string mask;
    std::string start;
    fields >> vector.name >> mask >> start;
    vector.binding_mask = parse_hex(mask);
    vector.notify_start = parse_hex(start);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline std::uint8_t __fastcall read_binding(
    void* table, void*, std::uint32_t command) noexcept {
  const auto table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table));
  const auto index = (command - 0x57U) & 0x1FU;
  const auto result = static_cast<std::uint8_t>(
      (context().vector->binding_mask >> index) & 1U);
  context().events += "binding:" + hex32(table_address) + ':' +
                      hex32(command) + ':' + hex32(result) + ';';
  return result;
}

inline std::intptr_t __fastcall notify_window(void*, void*) noexcept {
  const auto result = context().vector->notify_start + context().notify_count;
  context().events += "notify:" + hex32(result) + ';';
  ++context().notify_count;
  return static_cast<std::intptr_t>(result);
}

inline bool __fastcall insert_record(
    void*, void*, std::uint32_t action_index,
    const void* action_record) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(action_record);
  context().events += "insert:" + hex32(action_index) + ':';
  for (std::size_t index = 0; index < 8; ++index) {
    context().events += hex32(bytes[index]);
  }
  context().events += ';';
  return true;
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x88> records;
  alignas(8) std::uint8_t receiver[0x40]{};
  records.fill(0xCCU);
  auto& current = context();
  current.vector = &vector;
  current.notify_count = 0;
  current.events.clear();

  caocao::native::action_dialog_command_fill_dependencies() = {
      &read_binding, &notify_window, &insert_record};
  const auto result =
      caocao::native::fill_action_command_records(
          receiver, nullptr, records.data());
  caocao::native::reset_action_dialog_command_fill_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " records=" + hex32(fnv1a(records.data(), records.size())) +
         " events=" + current.events;
}

}  // namespace action_dialog_command_fill_test_support
