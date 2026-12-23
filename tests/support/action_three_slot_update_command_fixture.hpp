#pragma once

#include <caocao/native/action_three_slot_update_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_three_slot_update_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t identity = 0;
  std::uint32_t slot_zero = 0;
  std::uint32_t slot_zero_quantity = 0;
  std::uint32_t slot_one = 0;
  std::uint32_t slot_one_quantity = 0;
  std::uint32_t slot_two = 0;
  std::uint32_t configuration_result = 0;
  std::uint32_t match_index = 0;
  std::uint32_t match_type = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  unsigned selector_0x49_index = 0;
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
    std::string values[10];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.identity = parse_hex(values[1]);
    vector.slot_zero = parse_hex(values[2]);
    vector.slot_zero_quantity = parse_hex(values[3]);
    vector.slot_one = parse_hex(values[4]);
    vector.slot_one_quantity = parse_hex(values[5]);
    vector.slot_two = parse_hex(values[6]);
    vector.configuration_result = parse_hex(values[7]);
    vector.match_index = parse_hex(values[8]);
    vector.match_type = parse_hex(values[9]);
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

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  switch (selector) {
    case 2: return context().vector->identity;
    case 0x3b: return context().vector->slot_zero;
    case 0x3c: return context().vector->slot_one;
    case 0x3d: return context().vector->slot_two;
    case 0x49:
      return context().selector_0x49_index++ == 0
                 ? context().vector->slot_zero_quantity
                 : context().vector->slot_one_quantity;
    default: return 0x7fffffffU;
  }
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->configuration_result;
  trace("configuration:" + hex32(value));
  return value;
}

inline std::uint32_t unit_index(const void* record) {
  return static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x004a1b68U) / 0x48U);
}

inline std::uint32_t configuration_index(const void* record) {
  return static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x004b2c50U) / 0x24U);
}

inline std::uint8_t __fastcall configuration_byte(
    const void* record, void*) noexcept {
  const auto index = configuration_index(record);
  const auto value = index == context().vector->match_index
                         ? static_cast<std::uint8_t>(context().vector->match_type)
                         : 0U;
  trace("type:" + hex32(index) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall record_identity(
    const void* record, void*) noexcept {
  const auto index = configuration_index(record);
  trace("identity:" + hex32(index));
  return index == context().vector->match_index
             ? context().vector->identity & 0xffffU
             : 0x12340000U | index;
}

inline std::uint32_t word(std::uint32_t value) {
  return value & 0xffffU;
}

inline std::uint32_t byte(std::uint32_t value) {
  return value & 0xffU;
}

inline void __fastcall update_base_slot(
    void* record, void*, std::uint32_t slot) noexcept {
  trace("base:" + hex32(unit_index(record)) + ':' + hex32(byte(slot)));
}

inline void __fastcall update_detail_slot(
    void* record, void*, std::uint32_t slot, std::uint32_t code,
    std::uint32_t quantity) noexcept {
  trace("detail:" + hex32(unit_index(record)) + ':' + hex32(byte(slot)) +
        ':' + hex32(word(code)) + ':' + hex32(byte(quantity)));
}

inline void __fastcall update_configuration_slot(
    void* record, void*, std::uint32_t slot, std::uint32_t code,
    std::uint32_t quantity) noexcept {
  trace("config:" + hex32(configuration_index(record)) + ':' +
        hex32(byte(slot)) + ':' + hex32(word(code)) + ':' +
        hex32(byte(quantity)));
}

inline caocao::native::ActionThreeSlotUpdateCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &configuration_byte,
          &record_identity,
          &update_base_slot,
          &update_detail_slot,
          &update_configuration_slot};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.selector_0x49_index = 0;
  current.events.clear();

  caocao::native::action_three_slot_update_command_dependencies() =
      dependencies();
  const auto result =
      caocao::native::dispatch_action_three_slot_update_command(command.data());
  caocao::native::reset_action_three_slot_update_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_three_slot_update_command_test_support
