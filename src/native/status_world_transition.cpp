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

#include <array>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusRecordSourceContainer = 0x004AF490U;
constexpr std::uintptr_t kStatusSceneState = 0x004B0770U;

std::uint8_t __fastcall default_read_scene_byte(void*, void*) noexcept {
  return field_u8_refresh_sequence_record(global_state());
}

std::uint32_t __cdecl default_container_extent(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void* __cdecl default_record_at(std::uint16_t index) noexcept {
  return status_record_object(index);
}

void __fastcall default_unpack_unit_status(
    void* destination, void*, const std::uint16_t* source) noexcept {
  (void)unpack_unit_status(destination, nullptr, source);
}

std::uint16_t __fastcall default_read_field(
    void* object, void*, std::uint32_t offset) noexcept {
  switch (offset) {
    case 0x00: return field_u16_default_read_word_slot_1(object);
    case 0x04: return field_u16_sort_status_objects_slot_1(object);
    case 0x06: return field_u16_sort_status_objects_slot_3(object);
    case 0x08: return field_u16_sort_status_objects_slot_4(object);
    case 0x0A: return field_u16_default_read_width(object);
    case 0x0C: return field_u16_default_read_height(object);
    case 0x0E: return field_u16_default_read_field_slot_1(object);
    case 0x28: return field_u16_select_status_objects(object);
    case 0x2C: return field_u16_default_read_field_slot_2(object);
    case 0x2E: return field_u16_default_read_word_slot_2(object);
    case 0x3A: return field_u16_lookup_status_record(object);
    default: return 0;
  }
}

void __fastcall default_clear_field(
    void* object, void*, std::uint32_t offset) noexcept {
  if (offset == 0x28U) clear_word_reset_game_status_objects(object);
}

std::uint32_t __cdecl default_high_nibble(
    std::uint32_t encoded_value) noexcept {
  return high_nibble_status_world_transition_dependencies(encoded_value);
}

std::uint32_t __cdecl default_create_with_fallback(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t field_2c) noexcept {
  return create_status_record_with_fallback(
      identifier, x, y, field_08, field_0a, field_0c, field_0e,
      field_2e, field_2c);
}

void __cdecl default_switch_status_mode(std::uint16_t mode) noexcept {
  switch_status_mode(mode);
}

void __cdecl default_render_status_map() noexcept {
  render_status_map_frame();
}

void __cdecl default_restore_palette() noexcept {
  restore_loaded_palette();
}

void __cdecl default_render_action_text(char* text) noexcept {
  render_action_window_text(text);
}

void __cdecl default_render_notice_text(char* text) noexcept {
  render_notice_window_text(text);
}

std::uint32_t __cdecl default_execute_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action(mode, arguments);
}

void __fastcall default_initialize_status_windows(
    void* object, void*, std::int32_t wait_after_each) noexcept {
  initialize_status_windows(object, nullptr, wait_after_each);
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

void __cdecl finish_status_world_transition() noexcept {
  auto& access = status_world_transition_dependencies();
  auto* const sentinel = status_sentinel_object();
  const std::uint16_t zero = 0U;
  std::memcpy(sentinel, &zero, sizeof(zero));

  if (scene_status_mode() == 1U) {
    auto* const scene_state = reinterpret_cast<void*>(kStatusSceneState);
    const auto first_byte = access.read_scene_byte(scene_state, nullptr);
    const auto second_byte = access.read_scene_byte(scene_state, nullptr);
    const auto quotient = static_cast<std::uint16_t>(first_byte / 20U);
    const auto half_remainder =
        static_cast<std::uint16_t>((second_byte % 20U) / 2U);
    const auto packed_index = static_cast<std::uint16_t>(
        quotient * 10U + half_remainder);
    (void)packed_index;

    auto* const container = reinterpret_cast<void*>(kStatusRecordSourceContainer);
    auto source = access.container_extent(
        container, 0x2DCU, 0U, 4U);
    auto* destination = access.record_at(0U);
    for (std::uint16_t index = 0; index < 0x80U; ++index) {
      access.unpack_unit_status(
          destination, nullptr,
          reinterpret_cast<const std::uint16_t*>(
              static_cast<std::uintptr_t>(source)));
      destination = static_cast<std::uint8_t*>(destination) + 0x40U;
      source += 0x24U;
    }

    (void)access.container_extent(container, 0x2DCU, 0U, 4U);
    auto* record = access.record_at(0U);
    for (std::uint16_t index = 0; index < 0x80U; ++index) {
      const auto marker = access.read_field(record, nullptr, 0x28U);
      access.clear_field(record, nullptr, 0x28U);
      if ((marker & 0x8000U) != 0U) {
        const auto identifier = access.read_field(record, nullptr, 0x3AU);
        if ((access.high_nibble_status_world_transition_dependencies(identifier) & 0xFFFFU) == 0x1000U) {
          (void)access.read_field(record, nullptr, 0x00U);
          const auto field_2c = access.read_field(record, nullptr, 0x2CU);
          const auto field_2e = access.read_field(record, nullptr, 0x2EU);
          const auto field_0e = access.read_field(record, nullptr, 0x0EU);
          const auto field_0c = access.read_field(record, nullptr, 0x0CU);
          const auto field_0a = access.read_field(record, nullptr, 0x0AU);
          const auto field_08 = access.read_field(record, nullptr, 0x08U);
          const auto field_06 = access.read_field(record, nullptr, 0x06U);
          const auto field_04 = access.read_field(record, nullptr, 0x04U);
          const auto created = access.create_with_fallback(
              identifier, field_04, field_06, field_08, field_0a, field_0c,
              field_0e, field_2e, field_2c);
          (void)access.record_at(static_cast<std::uint16_t>(created));
        }
      }
      record = static_cast<std::uint8_t*>(record) + 0x40U;
    }

    access.switch_status_mode(1U);
    set_scene_status_mode(0U);
    access.render_status_map_finish_status_world_transition();
    access.restore_palette();
    access.render_action_text(action_text_buffer().data());
    access.render_notice_text(notice_text_buffer().data());
    const std::array<std::uint32_t, 1> title_arguments = {
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            notice_text_buffer().data())),
    };
    access.execute_title_action(2U, title_arguments.data());
    access.initialize_status_windows(
        fixed_zero_state().data(), nullptr, 0);
  } else {
    access.switch_status_mode(0U);
    access.render_status_map_finish_status_world_transition();
  }
}

}  // namespace caocao::native
