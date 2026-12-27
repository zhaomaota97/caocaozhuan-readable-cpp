#include <caocao/native/record_validation.hpp>

#include <array>
#include <cstdarg>
#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace {

constexpr std::uintptr_t kEntryBase = 0x004A1140U;
constexpr std::uintptr_t kEntryStride = 0x19U;
constexpr std::uintptr_t kUnitBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitStride = 0x24U;
constexpr std::uintptr_t kTypeValueBase = 0x004AF4C0U;
constexpr std::uintptr_t kTypeValueStride = 0x46U;

struct Entry {
  std::uint8_t byte_11 = 0;
  std::uint8_t byte_14 = 0;
  std::uint8_t byte_15 = 0;
  std::uint8_t byte_16 = 0;
  std::uint8_t early = 0;
};

struct Fixture {
  std::array<Entry, 0x68> entries{};
  std::uint32_t action_index = 0;
  std::uint32_t field_10 = 0;
  std::uint8_t direction = 0;
  std::uint8_t has_marker = 0;
  std::uint8_t marker_value = 0;
  std::uint32_t message_count = 0;
  std::uint32_t message_type = 0;
  std::uint32_t message_entry = 0;
  std::uint32_t last_unit = 0;
};

Fixture fixture;

std::uint32_t entry_index(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  const auto local = reinterpret_cast<std::uintptr_t>(fixture.entries.data());
  if (value >= local && value < local + sizeof(Entry) * 0x68U) {
    return static_cast<std::uint32_t>((value - local) / sizeof(Entry));
  }
  if (value >= kEntryBase && value < kEntryBase + kEntryStride * 0x68U) {
    return static_cast<std::uint32_t>((value - kEntryBase) / kEntryStride);
  }
  return 0xFFFFFFFFU;
}

std::uint8_t __fastcall triple(
    const void* record, void*, std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2E + (index & 0xFFU) * 3U];
}

std::uint8_t __fastcall early(const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  return index < 0x68U ? fixture.entries[index].early : 0;
}

std::uint32_t __fastcall object_field_00(
    const void* pointer, void*) noexcept {
  fixture.last_unit = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(pointer) - kUnitBase) / kUnitStride);
  return fixture.action_index;
}

std::uint32_t __fastcall object_field_10(
    const void*, void*) noexcept {
  return fixture.field_10;
}

std::uint8_t __fastcall direction(const void*, void*) noexcept {
  return fixture.direction;
}

std::uint32_t __fastcall marker_present(
    void*, void*, std::int32_t) noexcept {
  return fixture.has_marker;
}

std::uint8_t __fastcall marker_value(
    void*, void*, std::int32_t) noexcept {
  return fixture.marker_value;
}

std::uint8_t __fastcall entry_11(const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  return index < 0x68U ? fixture.entries[index].byte_11 : 0;
}

std::uint8_t __fastcall entry_14(const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  return index < 0x68U ? fixture.entries[index].byte_14 : 0;
}

std::uint8_t __fastcall entry_15(const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  return index < 0x68U ? fixture.entries[index].byte_15 : 0;
}

std::uint8_t __fastcall entry_16(const void* pointer, void*) noexcept {
  const auto index = entry_index(pointer);
  return index < 0x68U ? fixture.entries[index].byte_16 : 0;
}

std::uintptr_t __fastcall identity(const void* pointer, void*) noexcept {
  return reinterpret_cast<std::uintptr_t>(pointer);
}

std::uint32_t __cdecl message(
    std::int32_t, const char*, ...) noexcept {
  ++fixture.message_count;
  return 1;
}

void install() {
  caocao::native::reset_record_validation_dependencies();
  auto& hooks = caocao::native::record_validation_dependencies();
  hooks.object_field_00 = &object_field_00;
  hooks.object_field_10 = &object_field_10;
  hooks.direction_entry = &direction;
  hooks.marker_present = &marker_present;
  hooks.marker_value = &marker_value;
  hooks.triple_byte = &triple;
  hooks.entry_byte_11 = &entry_11;
  hooks.entry_byte_14 = &entry_14;
  hooks.entry_byte_15 = &entry_15;
  hooks.entry_byte_16 = &entry_16;
  hooks.early_state = &early;
  hooks.identity = &identity;
  hooks.message = &message;
}

void check_impl(bool value, int line) {
  if (!value) {
    std::cerr << "record-validation check failed at line " << line << '\n';
    std::exit(1);
  }
}

#define check(value) check_impl((value), __LINE__)

}  // namespace

int main() {
  using namespace caocao::native;
  install();
  std::array<std::uint8_t, 0x40> record{};

  record[0x2E] = 0xFF;
  record[0x31] = 0xFF;
  record[0x34] = 0x04;
  fixture.entries[4] = {0x20, 0, 0, 0, 0};
  check(record_has_marker(record.data(), nullptr, 0x20) == 1);

  record[0x2E] = 0x02;
  record[0x34] = 0xFF;
  fixture.entries[2] = {0, 0x20, 0, 0x77, 1};
  check(record_has_marker(record.data(), nullptr, 0x20) == 1);
  check(record_marker_value(record.data(), nullptr, 0x20) == 0x77);

  fixture.entries[2].early = 0;
  check(record_has_marker(record.data(), nullptr, 0x20) == 0);
  check(record_marker_value(record.data(), nullptr, 0x20) == 0);

  // FUN_004065F0 reads action-record marker IDs from the three-byte
  // slots at +0x2E, not the adjacent +0x2F fields used by other readers.
  reset_record_validation_dependencies();
  const auto default_triple = record_validation_dependencies().triple_byte;
  install();
  record_validation_dependencies().triple_byte = default_triple;
  record.fill(0xFF);
  record[0x2E] = 0x02;
  record[0x2F] = 0x03;
  fixture.entries[2] = {0, 0x20, 0, 0, 1};
  fixture.entries[3] = {0, 0, 0, 0, 1};
  check(record_has_marker(record.data(), nullptr, 0x20) == 1);
  record[0x2E] = 0x03;
  record[0x2F] = 0x02;
  check(record_has_marker(record.data(), nullptr, 0x20) == 0);

  fixture = Fixture{};
  record.fill(0);
  fixture.direction = 1;
  check(validate_record_action(0, 0x101, 0) == 1);
  check(fixture.last_unit == 1);

  fixture.direction = 2;
  check(validate_record_action(4, 0, 0) == 0);
  check(fixture.message_count == 0);
  check(validate_record_action(4, 0, 1) == 0);
  check(fixture.message_count == 1);

  fixture.field_10 = 2;
  check(validate_record_action(0x3E, 0, 0) == 0);
  fixture.field_10 = 3;
  check(validate_record_action(0x3E, 0, 0) == 1);

  fixture.has_marker = 1;
  fixture.marker_value = 0x40;
  fixture.direction = 2;
  check(validate_record_action(0x40, 0, 0) == 1);
  fixture.direction = 1;
  check(validate_record_action(0x40, 0, 0) == 0);

  fixture.marker_value = 0x41;
  fixture.direction = 0;
  check(validate_record_action(0x41, 0, 0) == 1);
  fixture.direction = 1;
  check(validate_record_action(0x41, 0, 0) == 0);

  fixture.marker_value = 0x42;
  fixture.direction = 1;
  check(validate_record_action(0x42, 0, 0) == 1);
  fixture.direction = 0;
  check(validate_record_action(0x42, 0, 0) == 0);

  fixture.marker_value = 0x43;
  fixture.direction = 0xFF;
  check(validate_record_action(0x43, 0, 0) == 1);

  fixture.has_marker = 0;
  fixture.entries[3] = {0x32, 0, 0x43, 0, 0};
  fixture.message_count = 0;
  check(validate_record_action(0x43, 0, 1) == 0);
  check(fixture.message_count == 1);

  reset_record_validation_dependencies();
  return 0;
}
