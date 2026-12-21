#include <caocao/native/action_commit_sequence.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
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

void __fastcall unavailable_configure(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  (void)map;
  (void)x;
  (void)y;
}

void __fastcall unavailable_align(
    void* map, void*, std::uint32_t unit_index,
    std::uint32_t selection) noexcept {
  (void)map;
  (void)unit_index;
  (void)selection;
}

void __cdecl unavailable_action(std::uint32_t action_index) noexcept {
  (void)action_index;
}

void __fastcall unavailable_form(
    void* receiver, void*, std::uint8_t mode) noexcept {
  (void)receiver;
  (void)mode;
}

std::uint32_t __fastcall default_field_20(
    const void* object, void*) noexcept {
  return field_u32_472f30(object);
}

std::uint32_t __fastcall default_state_zero(
    const void* object, void*) noexcept {
  return byte_is_zero_43ff54(object);
}

std::uint32_t __fastcall default_action_index(
    const void* object, void*) noexcept {
  return field_u32_45f670(object);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint32_t __fastcall default_refresh_map(
    void* object, void*) noexcept {
  return forward_442ae4(object, nullptr);
}

std::uint32_t __fastcall default_refresh_action_map(
    void* object, void*) noexcept {
  refresh_action_map_43fcc9(object, nullptr);
  return 0U;
}

std::uint8_t __cdecl default_action_record_is_clear(
    std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear_41a190(action_index) ? 1U : 0U;
}

std::uint8_t __fastcall default_record_byte_29(
    const void* record, void*) noexcept {
  return field_u8_4327c0(record);
}

std::uint32_t __cdecl default_saturating_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  return saturating_byte_sum_47fab5(first, second, limit);
}

void __fastcall default_store_record_byte_29(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_443100(object, value);
}

void __fastcall default_store_record_byte_0c(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_443120(object, value);
}

void __fastcall default_initialize_map(void* object, void*) noexcept {
  initialize_map_render_44a88a(object, nullptr);
}

void __cdecl default_toggle_action(std::uint32_t action_index) noexcept {
  toggle_action_selection_479a01(action_index);
}

void __fastcall default_refresh_action_image(
    void* object, void*, std::uint32_t value) noexcept {
  refresh_action_image_43fd34(object, nullptr, value);
}

std::uint8_t __fastcall default_unit_class(
    const void* unit, void*) noexcept {
  return field_u8_41c310(unit);
}

std::uint8_t __fastcall default_unit_status(
    const void* unit, void*) noexcept {
  return field_u8_425ad0(unit);
}

void __fastcall default_store_unit_class(
    void* unit, void*, std::uint32_t value) noexcept {
  store_u8_443140(unit, value);
}

void __fastcall default_store_unit_status(
    void* unit, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven_442669(unit, value);
}

constexpr ActionCommitDependencies kDefaultDependencies = {
    &default_field_20,
    &default_state_zero,
    &unavailable_action,
    &default_action_index,
    &unavailable_configure,
    &unavailable_align,
    &default_play_sound,
    &unavailable_form,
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

void __fastcall reset_action_state_441744(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& hooks = action_commit_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (configuration_byte_0c(bytes) != 2U) return;

  const auto action_index = *reinterpret_cast<const std::uint32_t*>(bytes);
  const auto selected_class = bytes[4];
  auto* const map = reinterpret_cast<void*>(kMapReceiver);

  if (first != 0U) {
    hooks.align_map_454f10(map, nullptr, selected_class, 0U);
    hooks.set_action_form_4419b6(receiver, nullptr, 1U);
    hooks.refresh_map_442ae4(receiver, nullptr);
    hooks.refresh_action_map_43fcc9(receiver, nullptr);
  } else {
    if (hooks.field_20_472f30(receiver, nullptr) != 0U &&
        hooks.state_zero_43ff54(receiver, nullptr) != 0U) {
      hooks.restore_disabled_action_44197b(action_index);
    }

    if (second == 0U &&
        hooks.action_index_45f670(receiver, nullptr) != 0U) {
      hooks.align_map_454f10(map, nullptr, selected_class, 0U);
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(kSoundState), nullptr, 0x10, 1);
      hooks.set_action_form_4419b6(receiver, nullptr, 0U);
    } else {
      hooks.configure_map_45503f(map, nullptr, bytes[6], bytes[7]);
      hooks.set_action_form_4419b6(receiver, nullptr, 2U);
    }

    hooks.refresh_map_442ae4(receiver, nullptr);
    hooks.refresh_action_map_43fcc9(receiver, nullptr);
    if (hooks.action_record_is_clear_41a190(action_index) != 0U) {
      auto* const action_record = reinterpret_cast<void*>(
          kActionRecords +
          static_cast<std::uintptr_t>(action_index) * kActionRecordStride);
      const auto current = hooks.record_byte_29_4327c0(
          action_record, nullptr);
      const auto updated = hooks.saturating_sum_47fab5(
          current, 1U, 0xFFU);
      hooks.store_record_byte_29_443100(
          action_record, nullptr, updated);
    }
  }

  hooks.store_record_byte_0c_443120(receiver, nullptr, 3U);
  bytes[0x1EU] = 0U;
  hooks.initialize_map_44a888(
      reinterpret_cast<void*>(kRecordState), nullptr);
  hooks.toggle_action_479a01(
      hooks.action_index_45f670(receiver, nullptr));
  hooks.refresh_action_image_43fd34(receiver, nullptr, 0U);

  for (std::uint8_t index = 0U; index < 0x73U; ++index) {
    auto* const unit = reinterpret_cast<void*>(
        kUnitRecords +
        static_cast<std::uint32_t>(index) * kUnitRecordStride);
    if (hooks.unit_class_41c310(unit, nullptr) != selected_class) continue;

    const auto status = hooks.unit_status_425ad0(unit, nullptr);
    const bool matches = status == 0U ||
        (hooks.unit_status_425ad0(unit, nullptr) == 4U);
    if (!matches) continue;

    hooks.store_unit_class_443140(unit, nullptr, 0xFFU);
    hooks.store_unit_status_442669(unit, nullptr, 1U);
  }
}

}  // namespace caocao::native
