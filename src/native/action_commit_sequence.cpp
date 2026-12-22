#include <caocao/native/action_commit_sequence.hpp>

#include <caocao/native/action_form_animation.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kRecordState = 0x004B3D08U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

std::uint32_t __fastcall default_field_20(
    const void* object, void*) noexcept {
  return read_object_controller_field(object);
}

std::uint32_t __fastcall default_state_zero(
    const void* object, void*) noexcept {
  return byte_is_zero(object);
}

std::uint32_t __fastcall default_action_index(
    const void* object, void*) noexcept {
  return field_u32_add_available_actions(object);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint32_t __fastcall default_refresh_map(
    void* object, void*) noexcept {
  return forward_default_refresh_map(object, nullptr);
}

std::uint32_t __fastcall default_refresh_action_map(
    void* object, void*) noexcept {
  refresh_action_map(object, nullptr);
  return 0U;
}

std::uint8_t __cdecl default_action_record_is_clear(
    std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear(action_index) ? 1U : 0U;
}

std::uint8_t __fastcall default_record_byte_29(
    const void* record, void*) noexcept {
  return field_u8_default_record_byte_29(record);
}

std::uint32_t __cdecl default_saturating_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  return saturating_byte_sum(first, second, limit);
}

void __fastcall default_store_record_byte_29(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_default_store_record_byte_29(object, value);
}

void __fastcall default_store_record_byte_0c(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_default_store_record_byte_0c(object, value);
}

void __fastcall default_initialize_map(void* object, void*) noexcept {
  initialize_map_render(object, nullptr);
}

void __cdecl default_toggle_action(std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

void __fastcall default_refresh_action_image(
    void* object, void*, std::uint32_t value) noexcept {
  refresh_action_image(object, nullptr, value);
}

std::uint8_t __fastcall default_unit_class(
    const void* unit, void*) noexcept {
  return field_u8_default_source_target_index(unit);
}

std::uint8_t __fastcall default_unit_status(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

void __fastcall default_store_unit_class(
    void* unit, void*, std::uint32_t value) noexcept {
  store_u8_default_store_unit_class(unit, value);
}

void __fastcall default_store_unit_status(
    void* unit, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven(unit, value);
}

constexpr ActionCommitDependencies kDefaultDependencies = {
    &default_field_20,
    &default_state_zero,
    &restore_disabled_action,
    &default_action_index,
    &set_map_origin,
    &align_camera_to_unit,
    &default_play_sound,
    &animate_action_form,
    &default_refresh_map,
    &default_refresh_action_map,
    &default_action_record_is_clear,
    &default_record_byte_29,
    &default_saturating_sum,
    &default_store_record_byte_29,
    &default_store_record_byte_0c,
    &default_initialize_map,
    &default_toggle_action,
    &default_refresh_action_image,
    &default_unit_class,
    &default_unit_status,
    &default_store_unit_class,
    &default_store_unit_status,
};

ActionCommitDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCommitDependencies& action_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall reset_action_state(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& hooks = action_commit_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (configuration_byte_0c(bytes) != 2U) return;

  const auto action_index = *reinterpret_cast<const std::uint32_t*>(bytes);
  const auto selected_class = bytes[4];
  auto* const map = reinterpret_cast<void*>(kMapReceiver);

  if (first != 0U) {
    hooks.align_map(map, nullptr, selected_class, 0U);
    hooks.set_action_form(receiver, nullptr, 1U);
    hooks.refresh_map_reset_action_state(receiver, nullptr);
    hooks.refresh_action_map(receiver, nullptr);
  } else {
    if (hooks.field_20(receiver, nullptr) != 0U &&
        hooks.state_zero(receiver, nullptr) != 0U) {
      hooks.restore_disabled_action(action_index);
    }

    if (second == 0U &&
        hooks.action_index(receiver, nullptr) != 0U) {
      hooks.align_map(map, nullptr, selected_class, 0U);
      hooks.play_sound(
          reinterpret_cast<void*>(kSoundState), nullptr, 0x10, 1);
      hooks.set_action_form(receiver, nullptr, 0U);
    } else {
      hooks.configure_map(map, nullptr, bytes[6], bytes[7]);
      hooks.set_action_form(receiver, nullptr, 2U);
    }

    hooks.refresh_map_reset_action_state(receiver, nullptr);
    hooks.refresh_action_map(receiver, nullptr);
    if (hooks.action_record_is_clear(action_index) != 0U) {
      auto* const action_record = reinterpret_cast<void*>(
          kActionRecords +
          static_cast<std::uintptr_t>(action_index) * kActionRecordStride);
      const auto current = hooks.record_byte_29(
          action_record, nullptr);
      const auto updated = hooks.saturating_sum_action_commit_dependencies(
          current, 1U, 0xFFU);
      hooks.store_record_byte_29(
          action_record, nullptr, updated);
    }
  }

  hooks.store_record_byte_0c(receiver, nullptr, 3U);
  bytes[0x1EU] = 0U;
  hooks.initialize_map_action_commit_dependencies(
      reinterpret_cast<void*>(kRecordState), nullptr);
  hooks.toggle_action(
      hooks.action_index(receiver, nullptr));
  hooks.refresh_action_image(receiver, nullptr, 0U);

  for (std::uint8_t index = 0U; index < 0x73U; ++index) {
    auto* const unit = reinterpret_cast<void*>(
        kUnitRecords +
        static_cast<std::uint32_t>(index) * kUnitRecordStride);
    if (hooks.unit_class_action_commit_dependencies(unit, nullptr) != selected_class) continue;

    const auto status = hooks.unit_status(unit, nullptr);
    const bool matches = status == 0U ||
        (hooks.unit_status(unit, nullptr) == 4U);
    if (!matches) continue;

    hooks.store_unit_class(unit, nullptr, 0xFFU);
    hooks.store_unit_status(unit, nullptr, 1U);
  }
}

}  // namespace caocao::native
