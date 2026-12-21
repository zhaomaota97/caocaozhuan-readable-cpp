#include <caocao/native/map_phase_transition.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr char kFriendlyStage[] = {
    '\xCE', '\xD2', '\xBE', '\xFC', '\xBD', '\xD7', '\xB6', '\xCE', '\0'};
constexpr char kEnemyStage[] = {
    '\xB5', '\xD0', '\xBE', '\xFC', '\xBD', '\xD7', '\xB6', '\xCE', '\0'};
constexpr char kFinalRound[] = {
    '\xD7', '\xEE', '\xD6', '\xD5', '\xBB', '\xD8', '\xBA', '\xCF', '\0'};
constexpr char kRoundPrefix[] = {'\xB5', '\xDA'};
constexpr char kRoundSuffix[] = {'\xBB', '\xD8', '\xBA', '\xCF'};

std::int32_t wrapping_signed_add(
    std::int32_t value, std::uint32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) + amount);
}

void __fastcall default_initialize_checkerboard(
    void* object, void*, std::uint32_t value) noexcept {
  initialize_secondary_checkerboard_451cea(object, value);
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return get_get_client_rectangle_entry()(window, rectangle);
}

void __cdecl default_render_offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept {
  render_offset_text_41ecf8(
      left, top, right, bottom, width, offset, surface_mode, text, text_flag);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface_47d239(state, color, tail_color);
}

void __cdecl default_draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  draw_splash_text_41e9b4(
      rectangle, half_width, height, text, center_horizontal, top_left, length);
}

void __fastcall default_set_deadline(
    void* object, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_403340(object, nullptr, amount);
}

void __fastcall default_clear_unit_action(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_render_map(void* state, void* unused_edx) noexcept {
  initialize_map_render_44a88a(state, unused_edx);
}

void __fastcall default_restore_camera(void* object, void*) noexcept {
  set_byte_ff_451dab(object);
}

void __cdecl default_format_stage_title(
    char* output, std::uint32_t stage, std::uint8_t maximum_stage) noexcept {
  std::memset(output, 0, 16U);
  if (stage >= maximum_stage) {
    std::memcpy(output, kFinalRound, sizeof(kFinalRound));
    return;
  }

  std::memcpy(output, kRoundPrefix, sizeof(kRoundPrefix));
  std::size_t cursor = sizeof(kRoundPrefix);
  if (stage < 10U) {
    output[cursor++] = ' ';
    output[cursor++] = static_cast<char>('0' + stage);
  } else if (stage < 100U) {
    output[cursor++] = static_cast<char>('0' + stage / 10U);
    output[cursor++] = static_cast<char>('0' + stage % 10U);
  } else {
    output[cursor++] = static_cast<char>('0' + stage / 100U);
    output[cursor++] = static_cast<char>('0' + (stage / 10U) % 10U);
    output[cursor++] = static_cast<char>('0' + stage % 10U);
  }
  std::memcpy(output + cursor, kRoundSuffix, sizeof(kRoundSuffix));
  output[cursor + sizeof(kRoundSuffix)] = '\0';
}

MapPhaseTransitionDependencies dependencies = {
    &default_initialize_checkerboard,
    &pump_window_message_47eac4,
    &refresh_map_subregion_453b48,
    &default_get_client_rectangle,
    &retain_render_frame_41e5db,
    &default_render_offset_text,
    &default_configure_surface,
    &default_draw_text,
    &release_render_frame_41e5f6,
    &default_set_deadline,
    &wait_for_timing_42c4e0,
    &default_clear_unit_action,
    &default_render_map,
    &default_restore_camera,
    &default_format_stage_title,
};

}  // namespace

MapPhaseTransitionDependencies& map_phase_transition_dependencies() noexcept {
  return dependencies;
}

void reset_map_phase_transition_dependencies() noexcept {
  dependencies = {
      &default_initialize_checkerboard,
      &pump_window_message_47eac4,
      &refresh_map_subregion_453b48,
      &default_get_client_rectangle,
      &retain_render_frame_41e5db,
      &default_render_offset_text,
      &default_configure_surface,
      &default_draw_text,
      &release_render_frame_41e5f6,
      &default_set_deadline,
      &wait_for_timing_42c4e0,
      &default_clear_unit_action,
      &default_render_map,
      &default_restore_camera,
      &default_format_stage_title,
  };
}

void __fastcall render_map_phase_transition_44ac28(
    void* state, void*, std::uint8_t stage, std::int32_t enemy_phase,
    std::int32_t preserve_units) noexcept {
  auto& hooks = dependencies;
  auto* const camera = window_layout_object_4b4250();
  const auto columns = static_cast<std::uint8_t>(
      static_cast<std::int32_t>(field_u32_455e44(camera)) / 0x30);
  const auto rows = static_cast<std::uint8_t>(
      static_cast<std::int32_t>(field_u32_455e6b(camera)) / 0x30);
  const auto* const stage_text = enemy_phase == 0 ? kFriendlyStage : kEnemyStage;

  hooks.initialize_checkerboard_451cea(
      camera, nullptr, enemy_phase == 0 ? 0x2DU : 0x3FU);

  const auto scroll_once = [&]() {
    if (enemy_phase != 0) {
      for (std::uint8_t index = columns; index != 0U; --index) {
        hooks.pump_messages_47eac4();
        hooks.refresh_map_column_453b48(
            camera, nullptr, static_cast<std::uint8_t>(index - 1U), 0U,
            1U, rows);
      }
    } else {
      for (std::uint8_t index = 0U; index < columns; ++index) {
        hooks.pump_messages_47eac4();
        hooks.refresh_map_column_453b48(camera, nullptr, index, 0U, 1U, rows);
      }
    }
  };

  scroll_once();

  const auto border_width = static_cast<std::uint32_t>(columns) * 0x30U;
  const auto width = border_width < 0x2D0U ? 0x30 : 0x40;
  MapPhaseRectangle rectangle{};
  (void)hooks.get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), &rectangle);

  hooks.retain_frame_41e5db();
  hooks.render_offset_text_41ecf8(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 2U, enemy_phase == 0 ? 0x2AU : 0x3AU, stage_text, 1U);
  hooks.render_offset_text_41ecf8(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 1U, enemy_phase == 0 ? 0x24U : 0x35U, stage_text, 1U);
  hooks.configure_surface_47d239(4U, 0x12U, 0U);
  hooks.draw_text_41e9b4(
      reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
      static_cast<std::int32_t>(width), stage_text, 1U, 0U, 0U);
  hooks.release_frame_41e5f6();

  if (enemy_phase == 0) {
    hooks.set_deadline_403340(
        timing_deadline_object_4b1b18(), nullptr, 10U);
    hooks.wait_for_deadline_42c4e0();

    rectangle.top = wrapping_signed_add(rectangle.top, 0x10U + width * 2U);
    char title[16]{};
    hooks.format_stage_title(
        title, stage, static_cast<std::uint8_t*>(state)[3]);

    hooks.retain_frame_41e5db();
    hooks.render_offset_text_41ecf8(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 2U, 0x1FU, title, 1U);
    hooks.render_offset_text_41ecf8(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 1U, 0x18U, title, 1U);
    hooks.configure_surface_47d239(4U, 0x12U, 0U);
    hooks.draw_text_41e9b4(
        reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
        static_cast<std::int32_t>(width), title, 1U, 0U, 0U);
    hooks.release_frame_41e5f6();
  }

  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_for_deadline_42c4e0();

  if (preserve_units == 0) {
    for (std::uint32_t index = 0U; index < 0x73U; ++index) {
      hooks.clear_unit_action_406690(
          differential_unit_record_4b2c50(index), nullptr, 6U);
    }
  }

  hooks.render_map_44a88a(state, nullptr);
  hooks.restore_camera_451dab(camera, nullptr);
  scroll_once();
}

}  // namespace caocao::native
