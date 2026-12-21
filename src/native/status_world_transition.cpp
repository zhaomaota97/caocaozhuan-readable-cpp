#include <caocao/native/status_world_transition.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/startup_window_text.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/status_render.hpp>
#include <caocao/native/status_battle_layout.hpp>
#include <caocao/native/status_window_setup.hpp>
#include <caocao/native/unit_status_transfer.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusRecordSourceContainer = 0x004AF490U;
constexpr std::uintptr_t kStatusSceneState = 0x004B0770U;

std::uint8_t __fastcall default_read_scene_byte(void*, void*) noexcept {
  return field_u8_418e10(global_state_4b0770());
}

std::uint32_t __cdecl default_container_extent(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void* __cdecl default_record_at(std::uint16_t index) noexcept {
  return status_record_object_426aa8(index);
}

void __fastcall default_unpack_unit_status(
    void* destination, void*, const std::uint16_t* source) noexcept {
  (void)unpack_unit_status_42a5c3(destination, nullptr, source);
}

std::uint16_t __fastcall default_read_field(
    void* object, void*, std::uint32_t offset) noexcept {
  switch (offset) {
    case 0x00: return field_u16_42a990(object);
    case 0x04: return field_u16_42aa20(object);
    case 0x06: return field_u16_42add0(object);
    case 0x08: return field_u16_42adf0(object);
    case 0x0A: return field_u16_42acf0(object);
    case 0x0C: return field_u16_42ad10(object);
    case 0x0E: return field_u16_42afd0(object);
    case 0x28: return field_u16_418e50(object);
    case 0x2C: return field_u16_42aff0(object);
    case 0x2E: return field_u16_42af70(object);
    case 0x3A: return field_u16_42ac90(object);
    default: return 0;
  }
}

void __fastcall default_clear_field(
    void* object, void*, std::uint32_t offset) noexcept {
  if (offset == 0x28U) clear_word_42abf0(object);
}

std::uint32_t __cdecl default_high_nibble(
    std::uint32_t encoded_value) noexcept {
  return high_nibble_4268aa(encoded_value);
}

std::uint32_t __cdecl default_create_with_fallback(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t field_2c) noexcept {
  return create_status_record_with_fallback_428eb0(
      identifier, x, y, field_08, field_0a, field_0c, field_0e,
      field_2e, field_2c);
}

void __cdecl default_switch_status_mode(std::uint16_t mode) noexcept {
  switch_status_mode_42739b(mode);
}

void __cdecl default_render_status_map() noexcept {
  render_status_map_frame_4281b3();
}

void __cdecl default_restore_palette() noexcept {
  restore_loaded_palette_41e405();
}

void __cdecl default_render_action_text(char* text) noexcept {
  render_action_window_text_47650f(text);
}

void __cdecl default_render_notice_text(char* text) noexcept {
  render_notice_window_text_476612(text);
}

std::uint32_t __cdecl default_execute_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action_42f699(mode, arguments);
}

void __fastcall default_initialize_status_windows(
    void* object, void*, std::int32_t wait_after_each) noexcept {
  initialize_status_windows_419d22(object, nullptr, wait_after_each);
}

constexpr StatusWorldTransitionDependencies kDefaultDependencies = {
    &default_read_scene_byte,
    &default_container_extent,
    &default_record_at,
    &default_unpack_unit_status,
    &default_read_field,
    &default_clear_field,
    &default_high_nibble,
    &default_create_with_fallback,
    &default_switch_status_mode,
    &default_render_status_map,
    &default_restore_palette,
    &default_render_action_text,
    &default_render_notice_text,
    &default_execute_title_action,
    &default_initialize_status_windows,
};

StatusWorldTransitionDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusWorldTransitionDependencies&
status_world_transition_dependencies() noexcept {
  return dependencies;
}

void reset_status_world_transition_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl finish_status_world_transition_42a054() noexcept {
  auto& access = status_world_transition_dependencies();
  auto* const sentinel = status_sentinel_object_49efa8();
  const std::uint16_t zero = 0U;
  std::memcpy(sentinel, &zero, sizeof(zero));

  if (scene_status_mode_4aab94() == 1U) {
    auto* const scene_state = reinterpret_cast<void*>(kStatusSceneState);
    const auto first_byte = access.read_scene_byte_418e10(scene_state, nullptr);
    const auto second_byte = access.read_scene_byte_418e10(scene_state, nullptr);
    const auto quotient = static_cast<std::uint16_t>(first_byte / 20U);
    const auto half_remainder =
        static_cast<std::uint16_t>((second_byte % 20U) / 2U);
    const auto packed_index = static_cast<std::uint16_t>(
        quotient * 10U + half_remainder);
    (void)packed_index;

    auto* const container = reinterpret_cast<void*>(kStatusRecordSourceContainer);
    auto source = access.container_extent_47fa40(
        container, 0x2DCU, 0U, 4U);
    auto* destination = access.record_at_426aa8(0U);
    for (std::uint16_t index = 0; index < 0x80U; ++index) {
      access.unpack_unit_status_42a5c3(
          destination, nullptr,
          reinterpret_cast<const std::uint16_t*>(
              static_cast<std::uintptr_t>(source)));
      destination = static_cast<std::uint8_t*>(destination) + 0x40U;
      source += 0x24U;
    }

    (void)access.container_extent_47fa40(container, 0x2DCU, 0U, 4U);
    auto* record = access.record_at_426aa8(0U);
    for (std::uint16_t index = 0; index < 0x80U; ++index) {
      const auto marker = access.read_field(record, nullptr, 0x28U);
      access.clear_field(record, nullptr, 0x28U);
      if ((marker & 0x8000U) != 0U) {
        const auto identifier = access.read_field(record, nullptr, 0x3AU);
        if ((access.high_nibble_4268aa(identifier) & 0xFFFFU) == 0x1000U) {
          (void)access.read_field(record, nullptr, 0x00U);
          const auto field_2c = access.read_field(record, nullptr, 0x2CU);
          const auto field_2e = access.read_field(record, nullptr, 0x2EU);
          const auto field_0e = access.read_field(record, nullptr, 0x0EU);
          const auto field_0c = access.read_field(record, nullptr, 0x0CU);
          const auto field_0a = access.read_field(record, nullptr, 0x0AU);
          const auto field_08 = access.read_field(record, nullptr, 0x08U);
          const auto field_06 = access.read_field(record, nullptr, 0x06U);
          const auto field_04 = access.read_field(record, nullptr, 0x04U);
          const auto created = access.create_with_fallback_428eb0(
              identifier, field_04, field_06, field_08, field_0a, field_0c,
              field_0e, field_2e, field_2c);
          (void)access.record_at_426aa8(static_cast<std::uint16_t>(created));
        }
      }
      record = static_cast<std::uint8_t*>(record) + 0x40U;
    }

    access.switch_status_mode_42739b(1U);
    set_scene_status_mode_4aab94(0U);
    access.render_status_map_4281b3();
    access.restore_palette_41e405();
    access.render_action_text_47650f(action_text_buffer_4a1128().data());
    access.render_notice_text_476612(notice_text_buffer_4b0758().data());
    access.execute_title_action_42f699(
        2U, reinterpret_cast<const std::uint32_t*>(
                notice_text_buffer_4b0758().data()));
    access.initialize_status_windows_419d22(
        fixed_zero_state_496f38().data(), nullptr, 0);
  } else {
    access.switch_status_mode_42739b(0U);
    access.render_status_map_4281b3();
  }
}

}  // namespace caocao::native
