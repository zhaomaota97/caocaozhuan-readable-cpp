#include <caocao/native/campaign_transition_overlay.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr char kBattleTitle[] = {
    '\xC8', '\xAB', '\xB3', '\xCC', '\xD7', '\xF7', '\xD5', '\xBD',
    '\xBD', '\xE1', '\xCA', '\xF8', '\0'};
constexpr char kFullCampaignTitle[] = {
    '\xD7', '\xF7', '\xD5', '\xBD', '\xBD', '\xE1', '\xCA', '\xF8', '\0'};
constexpr char kUnificationMessage[] = {
    '\xB9', '\xA7', '\xBA', '\xD8', '\xC4', '\xFA', '\xCA', '\xB5',
    '\xCF', '\xD6', '\xCD', '\xB3', '\xD2', '\xBB', '\xB4', '\xF3',
    '\xD2', '\xB5', '\0'};
constexpr char kRewardFormat[] = {
    '\xB3', '\xEA', '\xBD', '\xF0', ' ', ' ', ' ', '%', '5', 'u', '\0'};
constexpr char kBattleBegin[] = {
    '\xBF', '\xAA', '\xCA', '\xBC', '\xD7', '\xF7', '\xD5', '\xBD', '\0'};
constexpr char kVictoryConditionTitle[] = {
    '\xCA', '\xA4', '\xC0', '\xFB', '\xCC', '\xF5', '\xBC', '\xFE', '\0'};
constexpr char kTurnLimitFormat[] = {
    '\xCF', '\xDE', '\xD6', '\xC6', '\xBB', '\xD8', '\xBA', '\xCF',
    '\xCA', '\xFD', '%', '3', 'u', '\0'};

constexpr std::uint32_t kTimingObject = 0x004B69B8U;

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::int32_t as_i32(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t wrapping_add(std::int32_t value, std::uint32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(std::bit_cast<std::uint32_t>(value) + amount);
}

std::uint32_t __fastcall default_width(const void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint32_t __fastcall default_height(const void* object, void*) noexcept {
  return field_u32_default_height(object);
}

void __fastcall default_initialize_checkerboard(
    void* object, void*, std::uint32_t value) noexcept {
  initialize_secondary_checkerboard(object, value);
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
  render_offset_text(
      left, top, right, bottom, width, offset, surface_mode, text, text_flag);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface(state, color, tail_color);
}

void __cdecl default_draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  draw_splash_text(
      rectangle, half_width, height, text, center_horizontal, top_left, length);
}

void __fastcall default_set_deadline(
    void* object, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(object, nullptr, amount);
}

std::int32_t __cdecl default_format_reward(
    char* output, const char* format, std::uint32_t value) noexcept {
  return ::wsprintfA(output, format, value);
}

void __fastcall default_forward_timing(
    void* object, void*, std::uint32_t value) noexcept {
  (void)forward_default_forward_audio(object, nullptr, value);
}

void __fastcall default_replace_camera_marker(void* object, void*) noexcept {
  set_byte_ff_default_replace_camera_marker(object);
}

CampaignTransitionDependencies dependencies = {
    &default_width,
    &default_height,
    &default_initialize_checkerboard,
    &pump_window_message,
    &refresh_map_subregion,
    &default_forward_timing,
    &default_get_client_rectangle,
    &retain_render_frame,
    &default_render_offset_text,
    &default_configure_surface,
    &default_draw_text,
    &release_render_frame,
    &default_set_deadline,
    &wait_for_timing,
    &default_format_reward,
    &default_replace_camera_marker,
    &refresh_map_region_default_refresh_map,
    &render_item_card_overlay,
    &run_cursor_hold_iterations,
};

}  // namespace

CampaignTransitionDependencies&
campaign_transition_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_dependencies() noexcept {
  dependencies = {
      &default_width,
      &default_height,
      &default_initialize_checkerboard,
      &pump_window_message,
      &refresh_map_subregion,
      &default_forward_timing,
      &default_get_client_rectangle,
      &retain_render_frame,
      &default_render_offset_text,
      &default_configure_surface,
      &default_draw_text,
      &release_render_frame,
      &default_set_deadline,
      &wait_for_timing,
      &default_format_reward,
      &default_replace_camera_marker,
      &refresh_map_region_default_refresh_map,
      &render_item_card_overlay,
      &run_cursor_hold_iterations,
  };
}

void __fastcall render_campaign_transition(
    void* receiver, void*, std::uint32_t reward, const std::uint8_t* slots,
    std::int32_t alternate_path) noexcept {
  auto& hooks = dependencies;
  auto* const camera = window_layout_object();
  const auto columns = static_cast<std::uint8_t>(
      as_i32(hooks.width_campaign_transition_dependencies(camera, nullptr)) / 0x30);
  const auto rows = static_cast<std::uint8_t>(
      as_i32(hooks.height_campaign_transition_dependencies(camera, nullptr)) / 0x30);
  const auto* const title = alternate_path == 0
      ? kFullCampaignTitle : kBattleTitle;

  hooks.initialize_checkerboard(camera, nullptr, 0x1FU);

  for (std::uint8_t index = 0U; index < columns / 2U; ++index) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(camera, nullptr, index, 0U, 1U, rows);
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr,
        static_cast<std::uint8_t>(columns - static_cast<std::uint8_t>(index + 1U)),
        0U, 1U, rows);
  }
  if ((columns & 1U) != 0U) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, static_cast<std::uint8_t>(columns / 2U), 0U, 1U,
        rows);
  }

  (void)hooks.forward_default_forward_audio(
      native_pointer(kTimingObject), nullptr, 9U);

  const auto border_width = static_cast<std::uint32_t>(columns) * 0x30U;
  const auto width = border_width >= 0x2D0U ? 0x40 : 0x30;
  ItemCardRectangle rectangle;
  (void)hooks.get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &rectangle);

  hooks.retain_frame();
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 2U, 0x18U, title, 1U);
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 1U, 0x15U, title, 1U);
  hooks.configure_surface_render_campaign_transition(4U, 0x12U, 0U);
  hooks.draw_text_render_campaign_transition(
      reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
      width, title, 1U, 0U, 0U);
  hooks.release_frame();

  hooks.set_deadline(
      timing_deadline_object(), nullptr,
      alternate_path == 0 ? 0x14U : 0x0AU);
  hooks.wait_for_deadline();

  rectangle.top = wrapping_add(
      rectangle.top, static_cast<std::uint32_t>(width) * 4U);

  if (alternate_path != 0) {
    hooks.retain_frame();
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 2U, 0xADU, kUnificationMessage, 1U);
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 1U, 0x25U, kUnificationMessage, 1U);
    hooks.configure_surface_render_campaign_transition(4U, 0x43U, 0U);
    hooks.draw_text_render_campaign_transition(
        reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
        width, kUnificationMessage, 1U, 0U, 0U);
    hooks.release_frame();
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 0x14U);
    hooks.wait_for_deadline();
    hooks.delay(0x1EU);
  } else {
    std::array<char, 16> reward_text{};
    (void)hooks.format_reward(
        reward_text.data(), kRewardFormat, reward);
    hooks.retain_frame();
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 2U, 0xADU, reward_text.data(), 1U);
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 1U, 0x25U, reward_text.data(), 1U);
    hooks.configure_surface_render_campaign_transition(4U, 0x43U, 0U);
    hooks.draw_text_render_campaign_transition(
        reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
        width, reward_text.data(), 1U, 0U, 0U);
    hooks.release_frame();
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 0x14U);
    hooks.wait_for_deadline();
    hooks.delay(0x1EU);
    hooks.render_item_card(
        receiver, nullptr, &rectangle, width, slots);
  }

  hooks.restore_camera(camera, nullptr);
  for (std::uint8_t row = rows; row != 0U; --row) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, 0U, static_cast<std::uint8_t>(row - 1U), columns,
        1U);
  }
  hooks.refresh_map_select_unit_action(camera, nullptr);
}

void __fastcall render_battle_begin_overlay(void*, void*) noexcept {
  auto& hooks = dependencies;
  auto* const camera = window_layout_object();
  const auto columns = static_cast<std::uint8_t>(
      as_i32(hooks.width_campaign_transition_dependencies(camera, nullptr)) / 0x30);
  const auto rows = static_cast<std::uint8_t>(
      as_i32(hooks.height_campaign_transition_dependencies(camera, nullptr)) / 0x30);

  hooks.initialize_checkerboard(camera, nullptr, 0x1FU);

  for (std::uint8_t index = 0U; index < columns / 2U; ++index) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(camera, nullptr, index, 0U, 1U, rows);
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr,
        static_cast<std::uint8_t>(columns - static_cast<std::uint8_t>(index + 1U)),
        0U, 1U, rows);
  }
  if ((columns & 1U) != 0U) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, static_cast<std::uint8_t>(columns / 2U), 0U, 1U,
        rows);
  }

  const auto border_width = static_cast<std::uint32_t>(columns) * 0x30U;
  const auto width = border_width >= 0x2D0U ? 0x40 : 0x30;
  ItemCardRectangle rectangle;
  (void)hooks.get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &rectangle);

  hooks.retain_frame();
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 2U, 0x18U, kBattleBegin, 1U);
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 1U, 0x15U, kBattleBegin, 1U);
  hooks.configure_surface_render_campaign_transition(4U, 0x12U, 0U);
  hooks.draw_text_render_campaign_transition(
      reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
      width, kBattleBegin, 1U, 0U, 0U);
  hooks.release_frame();
  hooks.set_deadline(
      timing_deadline_object(), nullptr, 0x14U);
  hooks.wait_for_deadline();

  hooks.restore_camera(camera, nullptr);
  for (std::uint8_t row = 0U; row < rows; ++row) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, 0U, row, columns, 1U);
  }
  hooks.refresh_map_select_unit_action(camera, nullptr);
}

void __fastcall render_victory_condition_overlay(
    void* receiver, void*, const char* condition) noexcept {
  auto& hooks = dependencies;
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "battle-victory-condition turn-limit=%u text=",
                 static_cast<unsigned int>(
                     static_cast<const std::uint8_t*>(receiver)[3]));
    for (const auto* cursor = condition; *cursor != '\0'; ++cursor) {
      std::fprintf(stderr, "%02x",
                   static_cast<unsigned int>(
                       static_cast<unsigned char>(*cursor)));
    }
    std::fprintf(stderr, "\n");
    std::fflush(stderr);
  }
  auto* const camera = window_layout_object();
  const auto columns = static_cast<std::uint8_t>(
      as_i32(hooks.width_campaign_transition_dependencies(camera, nullptr)) / 0x30);
  const auto rows = static_cast<std::uint8_t>(
      as_i32(hooks.height_campaign_transition_dependencies(camera, nullptr)) / 0x30);

  hooks.initialize_checkerboard(camera, nullptr, 0x1FU);
  for (std::uint8_t row = 0U; row < rows; ++row) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, 0U, row, columns, 1U);
  }

  const auto border_width = static_cast<std::uint32_t>(columns) * 0x30U;
  std::int32_t width = 0x20;
  if (border_width >= 0x3C0U) {
    width = 0x40;
  } else if (border_width >= 0x2D0U) {
    width = 0x30;
  }

  ItemCardRectangle rectangle;
  (void)hooks.get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &rectangle);
  rectangle.top = wrapping_add(rectangle.top, 0x48U);
  rectangle.bottom = wrapping_add(
      rectangle.top, static_cast<std::uint32_t>(width));

  hooks.retain_frame();
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 2U, 0x2AU, kVictoryConditionTitle, 0U);
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 1U, 0x28U, kVictoryConditionTitle, 0U);
  hooks.configure_surface_render_campaign_transition(4U, 0x12U, 0U);
  hooks.draw_text_render_campaign_transition(
      reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
      width, kVictoryConditionTitle, 0U, 0U, 0U);
  hooks.release_frame();
  hooks.set_deadline(
      timing_deadline_object(), nullptr, 0x14U);
  hooks.wait_for_deadline();

  while (*condition != '\0') {
    std::array<char, 32> line{};
    std::uint8_t index = 0U;
    while (index < 0x1EU) {
      if (index < 2U) {
        line[index] = ' ';
      } else {
        if (*condition == '\0') break;
        if (*condition == '\n') {
          ++condition;
          break;
        }
        line[index] = *condition++;
      }
      ++index;
    }
    line[index] = '\0';

    rectangle.top = wrapping_add(
        rectangle.top, static_cast<std::uint32_t>(width) + 0x10U);
    rectangle.bottom = wrapping_add(
        rectangle.bottom, static_cast<std::uint32_t>(width) + 0x10U);
    hooks.retain_frame();
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 2U, 0x18U, line.data(), 0U);
    hooks.render_offset_text(
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
        width, 1U, 0x15U, line.data(), 0U);
    hooks.configure_surface_render_campaign_transition(4U, 0x12U, 0U);
    hooks.draw_text_render_campaign_transition(
        reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
        width, line.data(), 0U, 0U, 0U);
    hooks.release_frame();
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 0x14U);
    hooks.wait_for_deadline();
  }

  rectangle.top = wrapping_add(
      rectangle.top, static_cast<std::uint32_t>(width) + 0x40U);
  rectangle.bottom = wrapping_add(
      rectangle.bottom, static_cast<std::uint32_t>(width) + 0x40U);
  std::array<char, 32> turn_limit{};
  (void)hooks.format_reward(
      turn_limit.data(), kTurnLimitFormat,
      static_cast<std::uint8_t*>(receiver)[3]);
  hooks.retain_frame();
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 2U, 0x1FU, turn_limit.data(), 0U);
  hooks.render_offset_text(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      width, 1U, 0x18U, turn_limit.data(), 0U);
  hooks.configure_surface_render_campaign_transition(4U, 0x12U, 0U);
  hooks.draw_text_render_campaign_transition(
      reinterpret_cast<const std::int32_t*>(&rectangle), width / 2,
      width, turn_limit.data(), 0U, 0U, 0U);
  hooks.release_frame();
  hooks.set_deadline(
      timing_deadline_object(), nullptr, 0x14U);
  hooks.wait_for_deadline();
  hooks.delay(0x14);

  hooks.restore_camera(camera, nullptr);
  for (std::uint8_t row = 0U; row < rows; ++row) {
    hooks.pump_messages_render_campaign_transition();
    hooks.refresh_map_region_render_campaign_transition(
        camera, nullptr, 0U, row, columns, 1U);
  }
  hooks.refresh_map_select_unit_action(camera, nullptr);
}

}  // namespace caocao::native
