#include <caocao/native/action_record_count.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionRecordBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordStride = 0x19U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kScannedActionRecords = 0xAEU;

std::uint32_t __fastcall system_condition_band(
    const void* condition_record) noexcept {
  return nested_state_band_40c6ea(condition_record);
}

std::int32_t __cdecl system_configuration_clear(
    std::uint32_t index) noexcept {
  return action_record_configuration_is_clear_41a190(index) ? 1 : 0;
}

std::uint32_t __fastcall system_record_triple(
    const void* action_record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(action_record), index);
}

constexpr ActionRecordCountDependencies kDefaultDependencies = {
    &system_condition_band,
    &system_configuration_clear,
    &system_record_triple,
};

ActionRecordCountDependencies dependencies = kDefaultDependencies;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

}  // namespace

ActionRecordCountDependencies& action_record_count_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_count_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl count_action_records_467676(
    std::uint32_t selection) noexcept {
  auto& hooks = action_record_count_dependencies();
  const auto condition_address =
      kConditionRecordBase + selection * kConditionRecordStride;
  const auto band = static_cast<std::uint8_t>(
      hooks.condition_band(address_pointer(condition_address)));

  std::uint8_t count = 0;
  for (std::uint32_t index = 0; index < kScannedActionRecords; ++index) {
    if ((hooks.configuration_clear(index) & 0xFF) == 0) continue;
    const auto record_address =
        kActionRecordBase + index * kActionRecordStride;
    const auto value = hooks.record_triple(
        address_pointer(record_address), nullptr, band);
    if ((value & 0xFFU) == selection) ++count;
  }
  return count;
}

}  // namespace caocao::native
