#include <caocao/native/action_unit_facing_update.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kTimingReceiver = 0x004B1B18U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionIdentityLimit = 0x200U;
constexpr std::uint32_t kWaitTicks = 8U;

std::uint32_t __fastcall default_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint8_t __fastcall default_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_direction(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0f];
}

std::uint8_t __fastcall default_unit(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x04];
}

std::uintptr_t __fastcall default_coordinate_pointer(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint32_t __fastcall default_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask);
}

void __fastcall default_set_direction(
    void* record, void*, std::uint32_t value) noexcept {
  set_record_byte_0f(static_cast<std::uint8_t*>(record), value);
}

void __fastcall default_clear_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_set_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  set_record_bits_1e(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_refresh_action_map(
    const void* record, void*) noexcept {
  refresh_action_map(const_cast<void*>(record), nullptr);
}

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t index,
    std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state), index, restart);
}

void __fastcall default_refresh_image(
    void* record, void*, std::uint32_t state) noexcept {
  refresh_action_image(record, nullptr, state);
}

constexpr ActionUnitFacingDependencies kDefaultDependencies = {
    &default_identity,
    &default_state,
    &default_direction,
    &default_unit,
    &default_coordinate_pointer,
    &evaluate_unit_relative_direction,
    &select_unit_action_image,
    &default_set_direction,
    &default_mask,
    &default_clear_bits,
    &default_set_bits,
    &default_refresh_action_map,
    &set_map_origin,
    &default_set_deadline,
    &wait_for_timing,
    &default_play_sound,
    &default_refresh_image,
};

ActionUnitFacingDependencies dependencies = kDefaultDependencies;

void* record_at(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecordTable +
      static_cast<std::uintptr_t>(index) * kUnitRecordStride);
}

void* find_active_record(
    std::uint32_t identity,
    ActionUnitFacingDependencies& hooks) noexcept {
  for (std::uint8_t index = 0U; index < kUnitRecordCount; ++index) {
    void* const record = record_at(index);
    if (hooks.identity(record, nullptr) == identity) return record;
  }
  return nullptr;
}

void wait_with_camera(
    const std::uint8_t* coordinates,
    ActionUnitFacingDependencies& hooks) noexcept {
  hooks.set_map_origin(
      reinterpret_cast<void*>(kMapReceiver), nullptr,
      coordinates[0], coordinates[1]);
  hooks.set_deadline(
      reinterpret_cast<void*>(kTimingReceiver), nullptr, kWaitTicks);
  hooks.wait();
}

void refresh_after_direction_change(
    void* record,
    ActionUnitFacingDependencies& hooks) noexcept {
  if (hooks.mask(record, nullptr, 2U) != 0U &&
      hooks.mask(record, nullptr, 4U) != 0U) {
    hooks.clear_bits(record, nullptr, 6U);
    hooks.refresh_action_map(record, nullptr);
    hooks.set_bits(record, nullptr, 6U);
  } else {
    hooks.refresh_action_map(record, nullptr);
  }
}

void finish_update(
    void* record,
    std::int32_t wait_after,
    ActionUnitFacingDependencies& hooks) noexcept {
  refresh_after_direction_change(record, hooks);
  if (wait_after != 0) {
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingReceiver), nullptr, kWaitTicks);
    hooks.wait();
  }
}

}  // namespace

ActionUnitFacingDependencies& action_unit_facing_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_facing_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_unit_facing(
    void*, void*, std::uint32_t action_identity,
    std::int32_t target_identity, std::uint32_t direction,
    std::int32_t rotate_relative, std::int32_t center_map,
    std::int32_t wait_after) noexcept {
  if (action_identity >= kActionIdentityLimit) return;

  auto& hooks = dependencies;
  void* const current = find_active_record(action_identity, hooks);
  if (current == nullptr || hooks.state(current, nullptr) != 2U) return;

  const auto current_direction = hooks.direction(current, nullptr);
  const auto* const coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.coordinate_pointer(current, nullptr));

  if (target_identity == 0xFFFF) {
    if (current_direction == static_cast<std::uint8_t>(direction)) return;
    if (center_map != 0) wait_with_camera(coordinates, hooks);

    hooks.play_sound(
        reinterpret_cast<void*>(kSoundState), nullptr, 6, 1);
    hooks.set_direction(current, nullptr, direction);
    hooks.select_action_image(hooks.unit(current, nullptr), 0xFFU);
    finish_update(current, wait_after, hooks);
    return;
  }

  if (action_identity >= kActionIdentityLimit) return;
  void* const target = find_active_record(
      static_cast<std::uint32_t>(target_identity), hooks);
  if (target == nullptr || hooks.state(target, nullptr) != 2U) return;

  const auto relative_direction = hooks.relative_direction(
      hooks.unit(current, nullptr), hooks.unit(target, nullptr), 0, 0, 0);
  if (relative_direction == current_direction) return;
  if (center_map != 0) wait_with_camera(coordinates, hooks);

  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 6, 1);
  hooks.select_action_image(
      hooks.unit(current, nullptr), hooks.unit(target, nullptr));

  if (rotate_relative != 0) {
    switch (hooks.direction(current, nullptr)) {
      case 0:
        hooks.set_direction(current, nullptr, 2U);
        break;
      case 1:
        hooks.set_direction(current, nullptr, 3U);
        hooks.refresh_image(current, nullptr, 0U);
        break;
      case 2:
        hooks.set_direction(current, nullptr, 0U);
        break;
      case 3:
        hooks.set_direction(current, nullptr, 1U);
        hooks.refresh_image(current, nullptr, 1U);
        break;
      default:
        break;
    }
  }

  finish_update(current, wait_after, hooks);
}

}  // namespace caocao::native
