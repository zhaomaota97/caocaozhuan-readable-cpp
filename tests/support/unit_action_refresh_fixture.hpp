#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_action_refresh.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_action_refresh_test_support {

struct Vector {
  std::string name;
  std::array<std::uint8_t, 5> modes{};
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
    std::array<std::string, 5> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      vector.modes[index] = static_cast<std::uint8_t>(parse_hex(fields[index]));
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

constexpr std::array<std::uint32_t, 5> kSelectedIndices = {0U, 1U, 2U, 0x72U, 0x73U};

inline std::uint32_t unit_index(const void* unit) {
  for (std::uint32_t index = 0; index <= 0x73U; ++index) {
    if (unit == caocao::native::differential_unit_record(index)) return index;
  }
  return 0xFFFFFFFFU;
}

inline std::string unit_label(const void* unit) {
  const auto index = unit_index(unit);
  return index == 0xFFFFFFFFU ? hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(unit))) : "unit:" + hex8(index);
}

inline std::string receiver_label(const void* receiver) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  if (address == 0x004B4250U) return "map-region";
  if (address == 0x004B3D08U) return "map-render";
  return hex32(address);
}

struct Context {
  std::uint32_t current_action_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t __fastcall configuration_mode(
    const void* unit, void*) noexcept {
  const auto result = static_cast<const std::uint8_t*>(unit)[0x0CU];
  context().events += "mode:" + unit_label(unit) + ":result=" + hex8(result) + ";";
  return result;
}

inline void __fastcall clear_action_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  bytes[0x0DU] = static_cast<std::uint8_t>(bytes[0x0DU] & ~mask);
  context().events += "clear-action:" + unit_label(unit) + ":mask=" + hex8(mask) + ";";
}

inline void __fastcall clear_status_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  bytes[0x1EU] = static_cast<std::uint8_t>(bytes[0x1EU] & ~mask);
  context().events += "clear-status:" + unit_label(unit) + ":mask=" + hex8(mask) + ";";
}

inline std::uint32_t __fastcall action_index(
    const void* unit, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(unit);
  const auto result = static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
  context().current_action_index = result;
  context().events += "action-index:" + unit_label(unit) + ":result=" + hex32(result) + ";";
  return result;
}

inline std::uint32_t __fastcall action_score(
    const void* action_record, void*) noexcept {
  (void)action_record;
  const auto unit = context().current_action_index - 0x20U;
  const auto result = 0x100U + unit * 3U;
  context().events += "action-score:unit=" + hex8(unit) + ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall apply_score_cap(
    void* unit, void*, std::uint32_t limit) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  bytes[0x10] = static_cast<std::uint8_t>(limit);
  bytes[0x11] = static_cast<std::uint8_t>(limit >> 8U);
  bytes[0x12] = static_cast<std::uint8_t>(limit >> 16U);
  bytes[0x13] = static_cast<std::uint8_t>(limit >> 24U);
  context().events += "apply-cap:" + unit_label(unit) + ":limit=" + hex32(limit) + ";";
}

inline void __fastcall refresh_map_region(void* receiver, void*) noexcept {
  context().events += "refresh-map-region:" + receiver_label(receiver) + ";";
}

inline void __fastcall rebuild_map_render(void* receiver, void*) noexcept {
  context().events += "rebuild-map-render:" + receiver_label(receiver) + ";";
}

inline std::uint32_t load_u32(const std::uint8_t* bytes) {
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  seed_differential_unit_records(0xCCU);
  for (std::uint32_t index = 0; index <= 0x73U; ++index) {
    auto* const unit = differential_unit_record(index);
    unit[0x0CU] = 0U;
    unit[0x0DU] = 0xF6U;
    unit[0x10U] = 0xCCU;
    unit[0x11U] = 0xCCU;
    unit[0x12U] = 0xCCU;
    unit[0x13U] = 0xCCU;
    unit[0x1EU] = 0xFFU;
    const auto action = 0x20U + index;
    unit[0] = static_cast<std::uint8_t>(action);
    unit[1] = static_cast<std::uint8_t>(action >> 8U);
    unit[2] = static_cast<std::uint8_t>(action >> 16U);
    unit[3] = static_cast<std::uint8_t>(action >> 24U);
  }
  for (std::size_t index = 0; index < kSelectedIndices.size(); ++index) {
    differential_unit_record(kSelectedIndices[index])[0x0CU] = vector.modes[index];
  }

  auto& current = context();
  current.current_action_index = 0U;
  current.events.clear();
  reset_unit_action_refresh_dependencies();
  unit_action_refresh_dependencies() = {
      &configuration_mode,
      &clear_action_bits,
      &clear_status_bits,
      &action_index,
      &action_score,
      &apply_score_cap,
      &refresh_map_region,
      &rebuild_map_render,
  };
  const auto result = refresh_configured_unit_actions_and_map();
  reset_unit_action_refresh_dependencies();

  std::ostringstream records;
  records << std::hex << std::setfill('0');
  for (const auto index : kSelectedIndices) {
    const auto* const unit = differential_unit_record(index);
    records << hex8(index) << ':' << hex8(unit[0x0DU]) << ':'
            << hex8(unit[0x1EU]) << ':' << hex32(load_u32(unit + 0x10U)) << ';';
  }
  return "name=" + vector.name + " events=" + current.events +
      "return=" + hex32(result) + " records=" + records.str();
}

}  // namespace unit_action_refresh_test_support
