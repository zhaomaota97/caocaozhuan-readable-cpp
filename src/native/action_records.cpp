#include <caocao/native/action_records.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* action_record(std::int32_t selection) noexcept {
  const auto index = static_cast<std::uint32_t>(selection);
  return address_pointer(
      kActionRecordBase + index * kActionRecordStride);
}

const void* unit_record(std::uint32_t index) noexcept {
  return address_pointer(kUnitRecordBase + index * kUnitRecordStride);
}

std::uint8_t __fastcall default_record_byte_2c(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_unit_field_00(
    const void* record, void*) noexcept {
  return field_u32_45f670(record);
}

constexpr ActionRecordDependencies kDefaultDependencies = {
    &default_record_byte_2c,
    &default_unit_field_00,
};

ActionRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordDependencies& action_record_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall selected_action_record_byte_43e3f0(
    const std::int32_t* selection) noexcept {
  auto& hooks = action_record_dependencies();
  const auto* const record = action_record(selection[0]);
  const auto byte = hooks.record_byte_2c(record, nullptr);
  const auto selection_low = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(selection));
  return (selection_low & 0xFFFFFF00U) | byte;
}

std::uint32_t __cdecl unit_index_by_field_43e4d6(
    std::uint32_t value) noexcept {
  auto& hooks = action_record_dependencies();
  for (std::uint32_t index = 0; index < kUnitRecordCount; ++index) {
    const auto field = hooks.unit_field_00(unit_record(index), nullptr);
    if (field == value) {
      return (field & 0xFFFFFF00U) | index;
    }
  }
  return 0xFFU;
}

}  // namespace caocao::native
