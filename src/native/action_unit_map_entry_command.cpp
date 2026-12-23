#include <caocao/native/action_unit_map_entry_command.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_unit_identity_placement.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/unit_map_position.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kFixedUnitHolder = 0x004b5df0U;
constexpr std::uintptr_t kMapEntryRecordBase = 0x00492f90U;
constexpr std::uintptr_t kFixedSoundState = 0x004b69b0U;
constexpr std::uintptr_t kFixedMapCamera = 0x004b4250U;
constexpr std::uintptr_t kFixedMapRenderer = 0x004b3d08U;
constexpr std::uintptr_t kFixedTimingState = 0x004b1b18U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kMaximumMapEntry = 0x0fU;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kDefaultMode = 0xffffU;
constexpr std::uint8_t kMapEntryConfigurationType = 1U;
constexpr std::uint32_t kMapEntryImageFlag = 8U;
constexpr std::uint32_t kMapEntrySound = 0x0fU;
constexpr std::uint32_t kMapEntrySoundRestart = 1U;
constexpr std::uint32_t kMapEntryDebounceTicks = 4U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::int32_t __fastcall default_place_selected_identity(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept {
  return place_action_unit_identity(
      receiver, unused_edx, identity, first, second);
}

std::uint8_t __fastcall default_configuration_type(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __fastcall default_lookup_map_entry(
    void* record, void*, std::uint32_t index) noexcept {
  return configuration_nested_record(
      static_cast<std::uint8_t*>(record), index);
}

std::uint32_t __fastcall default_apply_map_position(
    void* record, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update) noexcept {
  return apply_unit_map_position(
      record, nullptr, x, y, image_flags, skip_state_update);
}

void __fastcall default_play_sound_reset(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_set_map_origin(
    void* state, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(state, nullptr, x, y);
}

void __fastcall default_refresh_action_map(
    void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

void __fastcall default_initialize_map(
    void* state, void*) noexcept {
  initialize_map_render(state, nullptr);
}

void __fastcall default_set_timing_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __cdecl default_wait_for_timing() noexcept {
  wait_for_timing();
}

constexpr ActionUnitMapEntryCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_place_selected_identity,
    &default_configuration_type,
    &default_lookup_map_entry,
    &default_apply_map_position,
    &default_play_sound_reset,
    &default_set_map_origin,
    &default_refresh_action_map,
    &default_initialize_map,
    &default_set_timing_deadline,
    &default_wait_for_timing,
};

ActionUnitMapEntryCommandDependencies dependencies = kDefaultDependencies;

void* configuration_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kConfigurationRecordBase + index * kConfigurationRecordStride);
}

}  // namespace

ActionUnitMapEntryCommandDependencies&
action_unit_map_entry_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_map_entry_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_map_entry_command(
    void* const command) noexcept {
  auto& hooks = dependencies;

  auto mode = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x40U));
  if (mode == kWordSentinel) return 5U;

  const auto identity = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 2U));
  if (identity == kWordSentinel) return 5U;

  const auto index = hooks.select_value(command, nullptr, 4U);
  if (index == kDwordSentinel) return 5U;

  if (mode == kDefaultMode) mode = 0U;
  if (hooks.configuration_is_three() == 0U) return 0U;

  if (mode == 0U) {
    (void)hooks.place_selected_identity(
        reinterpret_cast<void*>(kFixedUnitHolder), nullptr,
        identity, 0U, 0U);
  } else if (mode == 1U && index < kMaximumMapEntry) {
    auto* const configuration = configuration_record(index);
    if (hooks.configuration_type(configuration, nullptr) ==
        kMapEntryConfigurationType) {
      auto* const map_entry = hooks.lookup_map_entry(
          reinterpret_cast<void*>(kMapEntryRecordBase), nullptr, index);
      const auto x = map_entry[4];
      const auto y = map_entry[5];
      const auto image_flags =
          *reinterpret_cast<const std::uint32_t*>(map_entry + 8) &
          kMapEntryImageFlag;

      (void)hooks.apply_map_position(
          configuration, nullptr, x, y, image_flags, 0U);
      hooks.play_sound_reset(
          reinterpret_cast<void*>(kFixedSoundState), nullptr,
          kMapEntrySound, kMapEntrySoundRestart);
      hooks.set_map_origin(
          reinterpret_cast<void*>(kFixedMapCamera), nullptr, x, y);
      hooks.refresh_action_map(configuration, nullptr);
      hooks.initialize_map(
          reinterpret_cast<void*>(kFixedMapRenderer), nullptr);
      hooks.set_timing_deadline(
          reinterpret_cast<void*>(kFixedTimingState), nullptr,
          kMapEntryDebounceTicks);
      hooks.wait_for_timing();
    }
  }

  return 1U;
}

}  // namespace caocao::native
