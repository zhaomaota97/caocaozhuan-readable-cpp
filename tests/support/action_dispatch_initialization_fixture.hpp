#pragma once
#include <caocao/native/action_dispatch_initialization.hpp>
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
namespace action_dispatch_initialization_test_support {
struct Fixture {
  std::array<std::uint8_t, 0x2000> receiver{};
  std::array<std::uint8_t, 0x80> unit{};
  std::uint8_t action_class{};
  std::uint8_t action_branch{};
  std::uint32_t linked{};
  std::string trace;
};
inline Fixture fixture;
inline std::uint8_t* __cdecl unit_record(std::uint32_t index) noexcept {
  fixture.trace += "unit=" + std::to_string(index) + ";";
  return fixture.unit.data();
}
inline std::uint32_t __fastcall record_index(const void* unit, void*) noexcept {
  const auto value = static_cast<const std::uint8_t*>(unit)[0];
  fixture.trace += "record=" + std::to_string(value) + ";";
  return value;
}
inline std::uint32_t __fastcall class_zero(const void* unit, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit)[5] == 0 ? 1U : 0U;
}
inline std::uint8_t __fastcall status(const void* unit, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit)[0x0E];
}
inline std::uint8_t __fastcall class_byte(const void*, void*) noexcept {
  return fixture.action_class;
}
inline std::uint8_t __fastcall class_branch(const void*, void*) noexcept {
  return fixture.action_branch;
}
inline void __fastcall fill(std::uint8_t* destination, void*, std::uint32_t count,
                            std::uint32_t value) noexcept {
  const auto offset = static_cast<std::uint32_t>(destination - fixture.receiver.data());
  fixture.trace += "fill=" + std::to_string(offset) + "," + std::to_string(count) +
                   "," + std::to_string(value) + ";";
  std::memset(destination, static_cast<int>(value), count);
}
inline void __fastcall link(void*, void*, std::uint32_t value) noexcept {
  fixture.linked = value;
}
inline std::uint32_t u32(std::size_t offset) noexcept {
  std::uint32_t value{};
  std::memcpy(&value, fixture.receiver.data() + offset, sizeof(value));
  return value;
}
inline std::string run(std::uint8_t action, std::uint8_t index,
                       std::uint8_t record, std::uint8_t class_selector,
                       std::uint8_t unit_status, std::uint8_t action_class_value,
                       std::uint8_t branch) {
  fixture = {};
  fixture.unit[0] = record;
  fixture.unit[5] = class_selector;
  fixture.unit[0x0E] = unit_status;
  fixture.action_class = action_class_value;
  fixture.action_branch = branch;
  caocao::native::action_dispatch_initialization_dependencies() = {
      &unit_record, &record_index, &class_zero, &status, &class_byte,
      &class_branch, &fill, &link,
  };
  caocao::native::initialize_action_dispatch_state(
      fixture.receiver.data(), nullptr, action, index);
  caocao::native::reset_action_dispatch_initialization_dependencies();
  return "linked=" + std::to_string(fixture.linked) +
         " flag=" + std::to_string(u32(0x4A8)) +
         " class=" + std::to_string(fixture.receiver[0x2C9]) +
         " branch=" + std::to_string(fixture.receiver[0x2CA]) +
         " trace=" + fixture.trace;
}
inline bool filled(std::size_t offset, std::size_t count, std::uint8_t value) {
  for (std::size_t index = 0; index < count; ++index) {
    if (fixture.receiver[offset + index] != value) return false;
  }
  return true;
}
inline const void* pointer(std::size_t offset) noexcept {
  const void* value = nullptr;
  std::memcpy(&value, fixture.receiver.data() + offset, sizeof(value));
  return value;
}
inline std::string snapshot(const std::string& name, std::uint8_t action,
                            std::uint8_t index, std::uint8_t record,
                            std::uint8_t class_selector, std::uint8_t unit_status,
                            std::uint8_t action_class_value, std::uint8_t branch) {
  fixture = {};
  fixture.unit[0] = record;
  fixture.unit[5] = class_selector;
  fixture.unit[0x0E] = unit_status;
  fixture.action_class = action_class_value;
  fixture.action_branch = branch;
  caocao::native::action_dispatch_initialization_dependencies() = {
      &unit_record, &record_index, &class_zero, &status, &class_byte,
      &class_branch, &fill, &link,
  };
  caocao::native::initialize_action_dispatch_state(
      fixture.receiver.data(), nullptr, action, index);
  caocao::native::reset_action_dispatch_initialization_dependencies();
  const auto action_record_offset = reinterpret_cast<std::uintptr_t>(
      pointer(0x04)) - 0x004A1B68U;
  return "name=" + name +
         " action=" + std::to_string(fixture.receiver[0]) +
         " index=" + std::to_string(fixture.receiver[1]) +
         " sentinel=" + std::to_string(fixture.receiver[0x0C]) +
         " unitBound=" + std::to_string(pointer(0x08) == fixture.unit.data()) +
         " recordOffset=" + std::to_string(action_record_offset) +
         " flag=" + std::to_string(u32(0x4A8)) +
         " class=" + std::to_string(fixture.receiver[0x2C9]) +
         " branch=" + std::to_string(fixture.receiver[0x2CA]) +
         " result=" + std::to_string(u32(0x4AC)) +
         " zeroA=" + std::to_string(u32(0x2D0)) +
         " zeroB=" + std::to_string(u32(0x2D4)) +
         " clearA=" + std::to_string(filled(0x2D8, 0x74, 0)) +
         " clearB=" + std::to_string(filled(0x0D, 0x74, 0xFF)) +
         " clearC=" + std::to_string(filled(0x84, 0x74, 0)) +
         " clearD=" + std::to_string(filled(0x255, 0x74, 0)) +
         " linked=" + std::to_string(fixture.linked);
}
}  // namespace action_dispatch_initialization_test_support
