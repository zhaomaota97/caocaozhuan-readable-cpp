#pragma once

#include <caocao/native/action_restore_sequence.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_restore_test_support {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uint32_t kUnitStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t match_index;
  std::uint32_t action_index;
  std::uint32_t state;
  std::uint32_t mask;
  std::uint32_t text_seed;
  std::uint32_t coordinate;
};

inline std::uint32_t parse_hex32(const std::string& value) {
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
    std::array<std::string, 6> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.match_index = parse_hex32(fields[0]);
    vector.action_index = parse_hex32(fields[1]);
    vector.state = parse_hex32(fields[2]);
    vector.mask = parse_hex32(fields[3]);
    vector.text_seed = parse_hex32(fields[4]);
    vector.coordinate = parse_hex32(fields[5]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 32> text{};
  std::uint16_t coordinate = 0U;
  std::uint8_t mask = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t unit_index(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  if (address < kUnitRecords ||
      address >= kUnitRecords + 0x73U * kUnitStride ||
      (address - kUnitRecords) % kUnitStride != 0U) {
    return 0xFFFFFFFFU;
  }
  return static_cast<std::uint32_t>((address - kUnitRecords) / kUnitStride);
}

inline std::string unit_label(const void* pointer) {
  const auto index = unit_index(pointer);
  if (index != 0xFFFFFFFFU) return "unit:" + hex8(index);
  if (reinterpret_cast<std::uintptr_t>(pointer) == kMapReceiver) return "map";
  if (pointer == context().text.data()) return "text";
  if (pointer == &context().coordinate) return "coordinate";
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string text_prefix() {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::uint32_t index = 0U; index < 8U; ++index) {
    stream << std::setw(2) << unsigned(context().text[index]);
  }
  return stream.str();
}

inline std::uint32_t __fastcall capture_action_index(
    const void* record, void*) noexcept {
  auto& current = context();
  const auto index = unit_index(record);
  const auto result = index == current.vector->match_index
      ? current.vector->action_index : 0xDEAD0000U | index;
  current.events += "action-index:unit=" + hex8(index) + ":result=" +
      hex32(result) + ";";
  return result;
}

inline std::uint8_t __fastcall capture_state(
    const void* record, void*) noexcept {
  auto& current = context();
  current.events += "state:" + unit_label(record) + ":result=" +
      hex8(current.vector->state) + ";";
  return static_cast<std::uint8_t>(current.vector->state);
}

inline std::uintptr_t __fastcall capture_coordinate(
    const void* record, void*) noexcept {
  auto& current = context();
  current.events += "coordinate:" + unit_label(record) + ":result=" +
      unit_label(&current.coordinate) + ";";
  return reinterpret_cast<std::uintptr_t>(&current.coordinate);
}

inline void __fastcall capture_origin(
    void* object, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().events += "origin:" + unit_label(object) + ":x=" + hex8(x) +
      ":y=" + hex8(y) + ";";
}

inline std::uint32_t __fastcall capture_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  auto& current = context();
  const auto result = (current.mask & mask) == mask ? 1U : 0U;
  current.events += "mask:" + unit_label(record) + ":mask=" + hex8(mask) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall capture_clear_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  auto& current = context();
  const auto before = current.mask;
  current.mask = static_cast<std::uint8_t>(current.mask & ~mask);
  current.events += "clear-bits:" + unit_label(record) + ":mask=" +
      hex8(mask) + ":before=" + hex8(before) + ":after=" +
      hex8(current.mask) + ";";
}

inline void __fastcall capture_set_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  auto& current = context();
  const auto before = current.mask;
  current.mask = static_cast<std::uint8_t>(current.mask | mask);
  current.events += "set-bits:" + unit_label(record) + ":mask=" +
      hex8(mask) + ":before=" + hex8(before) + ":after=" +
      hex8(current.mask) + ";";
}

inline void __fastcall capture_refresh(
    const void* object, void*) noexcept {
  context().events += "refresh:" + unit_label(object) + ";";
}

inline void __cdecl capture_wait() noexcept {
  context().events += "wait;";
}

inline std::uint32_t __cdecl capture_display(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t mode) noexcept {
  context().events += "display:text=" + unit_label(text) + ":prefix=" +
      text_prefix() + ":index=" + hex32(action_index) + ":mode=" +
      hex32(mode) + ";";
  return 0x12345678U;
}

inline caocao::native::ActionRestoreUnitDependencies dependencies() {
  return {
      &capture_action_index,
      &capture_state,
      &capture_coordinate,
      &capture_origin,
      &capture_mask,
      &capture_clear_bits,
      &capture_refresh,
      &capture_wait,
      &capture_display,
      &capture_set_bits,
      &capture_refresh,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.mask = static_cast<std::uint8_t>(vector.mask);
  current.coordinate = static_cast<std::uint16_t>(vector.coordinate);
  current.events.clear();
  for (std::uint32_t index = 0U; index < current.text.size(); ++index) {
    current.text[index] = static_cast<std::uint8_t>(
        vector.text_seed + index * 7U);
  }

  using namespace caocao::native;
  reset_action_restore_unit_dependencies();
  action_restore_unit_dependencies() = dependencies();
  apply_restored_unit_action_45965d(
      current.text.data(), vector.action_index);
  reset_action_restore_unit_dependencies();

  return "name=" + vector.name + " events=" + current.events +
      "mask=" + hex8(current.mask);
}

}  // namespace action_unit_restore_test_support
