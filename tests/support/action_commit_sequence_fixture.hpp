#pragma once

#include <caocao/native/action_commit_sequence.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_commit_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t record_mode;
  std::uint32_t first;
  std::uint32_t second;
  std::uint32_t action_index;
  std::uint32_t selected_class;
  std::uint32_t coordinate_x;
  std::uint32_t coordinate_y;
  std::uint32_t field_20;
  std::uint32_t state_zero;
  std::uint32_t selector;
  std::uint32_t action_flag;
  std::uint32_t record_byte_29;
  std::uint32_t saturating_result;
  std::uint32_t match_0;
  std::uint32_t match_1;
  std::uint32_t match_2;
  std::uint32_t match_3;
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
    std::array<std::string, 17> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.record_mode = parse_hex(fields[0]);
    vector.first = parse_hex(fields[1]);
    vector.second = parse_hex(fields[2]);
    vector.action_index = parse_hex(fields[3]);
    vector.selected_class = parse_hex(fields[4]);
    vector.coordinate_x = parse_hex(fields[5]);
    vector.coordinate_y = parse_hex(fields[6]);
    vector.field_20 = parse_hex(fields[7]);
    vector.state_zero = parse_hex(fields[8]);
    vector.selector = parse_hex(fields[9]);
    vector.action_flag = parse_hex(fields[10]);
    vector.record_byte_29 = parse_hex(fields[11]);
    vector.saturating_result = parse_hex(fields[12]);
    vector.match_0 = parse_hex(fields[13]);
    vector.match_1 = parse_hex(fields[14]);
    vector.match_2 = parse_hex(fields[15]);
    vector.match_3 = parse_hex(fields[16]);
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

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* receiver = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t unit_index(const void* pointer) {
  const auto address = address_of(pointer);
  if (address < 0x004B2C50U) return 0xFFFFFFFFU;
  const auto difference = address - 0x004B2C50U;
  return difference % 0x24U == 0U ? difference / 0x24U : 0xFFFFFFFFU;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == current.receiver) return "object";
  if (pointer == current.receiver + 6U) return "coordinate";
  const auto address = address_of(pointer);
  if (address == 0x004B4250U) return "map";
  if (address == 0x004B69B0U) return "sound";
  if (address >= 0x004B2C50U && address < 0x004B2C50U + 0x73U * 0x24U) {
    return "unit:" + hex8(unit_index(pointer));
  }
  return hex32(address);
}

inline bool matched_unit(std::uint32_t index) {
  const auto& vector = *context().vector;
  return index == vector.match_0 || index == vector.match_1 ||
      index == vector.match_2 || index == vector.match_3;
}

inline std::uint8_t unit_status(std::uint32_t index) {
  if (index == 0x72U || index % 3U == 0U) return 0U;
  if (index % 3U == 1U) return 4U;
  return 2U;
}

inline std::uint32_t __fastcall capture_field_20(
    const void* object, void*) noexcept {
  const auto result = context().vector->field_20;
  context().events += "field20:" + label(object) + ":result=" +
      hex32(result) + ";";
  return result;
}

inline std::uint32_t __fastcall capture_state_zero(
    const void* object, void*) noexcept {
  const auto result = context().vector->state_zero;
  context().events += "state-zero:" + label(object) + ":result=" +
      hex32(result) + ";";
  return result;
}

inline void __cdecl capture_restore_action(std::uint32_t action_index) noexcept {
  context().events += "restore-action:index=" + hex32(action_index) + ";";
}

inline std::uint32_t __fastcall capture_action_index(
    const void* object, void*) noexcept {
  const auto result = context().vector->selector;
  context().events += "action-index:" + label(object) + ":result=" +
      hex32(result) + ";";
  return result;
}

inline void __fastcall capture_configure(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().events += "configure:" + label(map) + ":x=" + hex8(x) +
      ":y=" + hex8(y) + ";";
}

inline void __fastcall capture_align(
    void* map, void*, std::uint32_t index, std::uint32_t selection) noexcept {
  context().events += "align:" + label(map) + ":unit=" + hex32(index & 0xFFU) +
      ":selection=" + hex32(selection) + ";";
}

inline void __fastcall capture_sound(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  context().events += "sound:" + label(state) + ":sound=" + hex32(
      static_cast<std::uint32_t>(sound)) + ":restart=" + hex32(
          static_cast<std::uint32_t>(restart)) + ";";
}

inline void __fastcall capture_form(
    void* receiver, void*, std::uint8_t mode) noexcept {
  context().events += "form:" + label(receiver) + ":mode=" + hex8(mode) + ";";
}

inline std::uint32_t __fastcall capture_refresh_map(
    void* object, void*) noexcept {
  context().events += "refresh-map:" + label(object) + ";";
  return 0U;
}

inline std::uint32_t __fastcall capture_refresh_action_map(
    void* object, void*) noexcept {
  context().events += "refresh-action-map:" + label(object) + ";";
  return 0U;
}

inline std::uint8_t __cdecl capture_action_clear(
    std::uint32_t action_index) noexcept {
  const auto result = static_cast<std::uint8_t>(context().vector->action_flag);
  context().events += "action-clear:index=" + hex32(action_index) +
      ":result=" + hex8(result) + ";";
  return result;
}

inline std::uint8_t __fastcall capture_record_byte_29(
    const void* record, void*) noexcept {
  const auto result = static_cast<std::uint8_t>(context().vector->record_byte_29);
  context().events += "record-byte29:" + label(record) + ":result=" +
      hex8(result) + ";";
  return result;
}

inline std::uint32_t __cdecl capture_saturating(
    std::uint32_t first, std::uint32_t second, std::uint32_t limit) noexcept {
  const auto result = context().vector->saturating_result;
  context().events += "saturating:first=" + hex32(first & 0xFFU) +
      ":second=" + hex32(second & 0xFFU) + ":limit=" + hex32(limit & 0xFFU) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall capture_store_record_byte_29(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "store-byte29:" + label(object) + ":value=" +
      hex8(value) + ";";
}

inline void __fastcall capture_store_record_byte_0c(
    void* object, void*, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[0x0CU] = static_cast<std::uint8_t>(value);
  context().events += "store-byte0c:" + label(object) + ":value=" +
      hex8(value) + ";";
}

inline void __fastcall capture_initialize_map(void* object, void*) noexcept {
  context().events += "initialize-map:" + label(object) + ";";
}

inline void __cdecl capture_toggle_action(std::uint32_t index) noexcept {
  context().events += "toggle-action:index=" + hex32(index) + ";";
}

inline void __fastcall capture_refresh_action_image(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "refresh-action-image:" + label(object) + ":value=" +
      hex32(value) + ";";
}

inline std::uint8_t __fastcall capture_unit_class(
    const void* unit, void*) noexcept {
  const auto index = unit_index(unit);
  const auto result = static_cast<std::uint8_t>(matched_unit(index)
      ? context().vector->selected_class
      : context().vector->selected_class ^ 0xFFU);
  context().events += "unit-class:" + label(unit) + ":result=" +
      hex8(result) + ";";
  return result;
}

inline std::uint8_t __fastcall capture_unit_status(
    const void* unit, void*) noexcept {
  const auto index = unit_index(unit);
  const auto result = unit_status(index);
  context().events += "unit-status:" + label(unit) + ":result=" +
      hex8(result) + ";";
  return result;
}

inline void __fastcall capture_store_unit_class(
    void* unit, void*, std::uint32_t value) noexcept {
  context().events += "store-unit-class:" + label(unit) + ":value=" +
      hex8(value) + ";";
}

inline void __fastcall capture_store_unit_status(
    void* unit, void*, std::uint32_t value) noexcept {
  context().events += "store-unit-status:" + label(unit) + ":value=" +
      hex8(value) + ";";
}

inline caocao::native::ActionCommitDependencies dependencies() {
  return {
      &capture_field_20,
      &capture_state_zero,
      &capture_restore_action,
      &capture_action_index,
      &capture_configure,
      &capture_align,
      &capture_sound,
      &capture_form,
      &capture_refresh_map,
      &capture_refresh_action_map,
      &capture_action_clear,
      &capture_record_byte_29,
      &capture_saturating,
      &capture_store_record_byte_29,
      &capture_store_record_byte_0c,
      &capture_initialize_map,
      &capture_toggle_action,
      &capture_refresh_action_image,
      &capture_unit_class,
      &capture_unit_status,
      &capture_store_unit_class,
      &capture_store_unit_status,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 32> receiver{};
  receiver.fill(0xCCU);
  receiver[0] = static_cast<std::uint8_t>(vector.action_index);
  receiver[1] = static_cast<std::uint8_t>(vector.action_index >> 8U);
  receiver[2] = static_cast<std::uint8_t>(vector.action_index >> 16U);
  receiver[3] = static_cast<std::uint8_t>(vector.action_index >> 24U);
  receiver[4] = static_cast<std::uint8_t>(vector.selected_class);
  receiver[6] = static_cast<std::uint8_t>(vector.coordinate_x);
  receiver[7] = static_cast<std::uint8_t>(vector.coordinate_y);
  receiver[0x0CU] = static_cast<std::uint8_t>(vector.record_mode);
  receiver[0x1EU] = 0xA5U;
  current.receiver = receiver.data();

  using namespace caocao::native;
  reset_action_commit_dependencies();
  action_commit_dependencies() = dependencies();
  reset_action_state_441744(
      receiver.data(), nullptr, vector.first, vector.second);
  reset_action_commit_dependencies();

  std::ostringstream object;
  object << std::hex << std::setfill('0');
  for (const auto byte : receiver) object << std::setw(2) << unsigned(byte);
  return "name=" + vector.name + " events=" + current.events +
      "object=" + object.str();
}

}  // namespace action_commit_sequence_test_support
