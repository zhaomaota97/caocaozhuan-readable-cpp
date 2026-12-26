#include <caocao/native/battle_unit_selection.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_unit_camera_focus.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kUnitCount = 0x23U;
constexpr std::uintptr_t kRoundTrigger = 0x004B4238U;
constexpr std::uintptr_t kMapObject = 0x004B4250U;

const void* unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecords + index * kUnitRecordStride));
}

void* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

std::uint32_t __fastcall default_test_record_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask);
}

std::uint8_t __fastcall default_read_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_read_status(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0e];
}

std::uint32_t __fastcall default_primary_available(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x05] == 0U ? 1U : 0U;
}

std::uint32_t __fastcall default_test_record_bits(
    const void* record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(record), mask);
}

std::uint8_t __cdecl default_read_round_trigger() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kRoundTrigger);
}

void __cdecl default_write_round_trigger(std::uint8_t value) noexcept {
  *reinterpret_cast<std::uint8_t*>(kRoundTrigger) = value;
}

void __fastcall default_refresh_map(void* map, void* edx) noexcept {
  refresh_map_state(map, edx);
}

void __fastcall default_focus_unit(
    void* map, void* edx, std::uint32_t unit_index) noexcept {
  focus_map_on_unit(map, edx, unit_index);
}

constexpr BattleUnitSelectionDependencies kDefaultDependencies = {
    &default_test_record_mask,
    &default_read_configuration,
    &default_read_status,
    &default_primary_available,
    &default_test_record_bits,
    &default_read_round_trigger,
    &default_write_round_trigger,
    &execute_title_menu_action,
    &default_refresh_map,
    &default_focus_unit,
};

BattleUnitSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

BattleUnitSelectionDependencies&
battle_unit_selection_dependencies() noexcept {
  return dependencies;
}

void reset_battle_unit_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl rotate_available_unit_selection() noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, kUnitCount> candidates{};
  std::uint8_t count = 0U;

  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    const void* const record = unit_record(index);
    if (hooks.test_record_mask(record, nullptr, 2U) != 0U) continue;
    if (hooks.test_record_mask(record, nullptr, 4U) != 0U) continue;
    if (hooks.read_configuration(record, nullptr) != 2U) continue;
    if (hooks.read_status(record, nullptr) != 7U) continue;
    if (hooks.primary_available(record, nullptr) == 0U) continue;
    if (hooks.test_record_bits(record, nullptr, 8U) != 0U) continue;
    candidates[count++] = static_cast<std::uint8_t>(index);
  }

  if (count == 0U) {
    const std::array<std::uint32_t, 1> arguments = {0U};
    (void)hooks.execute_title_action(0U, arguments.data());
    return 1U;
  }

  auto trigger = static_cast<std::uint8_t>(hooks.read_round_trigger() + 1U);
  if (trigger >= count) trigger = 0U;
  hooks.write_round_trigger(trigger);

  void* const map = native_pointer(kMapObject);
  hooks.refresh_map(map, nullptr);
  hooks.focus_unit(map, nullptr, candidates[trigger]);
  return 0U;
}

}  // namespace caocao::native
