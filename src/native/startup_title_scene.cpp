#include <caocao/native/startup_title_scene.hpp>

#include <caocao/native/avi_playback.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_text.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_text_helpers.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

void show_title_dialog(
    void* text, std::uint32_t caption, std::uint32_t field) noexcept {
  show_main_window_dialog(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text)),
      caption, field);
}

std::uint32_t confirm_title_dialog(
    void* text, void* caption, std::uint32_t field) noexcept {
  return show_exit_confirmation(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(caption)),
      field) ? 1U : 0U;
}

void __fastcall close_title_cd_audio(void* receiver, void*) noexcept {
  (void)stop_cd_audio(receiver);
}

void __fastcall stop_title_direct_sound(
    void* receiver, void*) noexcept {
  stop_direct_sound_play_direct_sound(
      static_cast<DirectSoundState*>(receiver));
}

void __fastcall configure_title_text_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_title_text_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void configure_title_audio(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      reinterpret_cast<void*>(game_window_handle()),
      static_cast<std::uint16_t>(first), static_cast<std::int32_t>(second),
      static_cast<std::int32_t>(third), static_cast<std::int32_t>(fourth),
      0U, fifth);
}

void disable_title_game_menu() noexcept {
  enable_game_menu(0U);
}

constexpr std::uintptr_t kNativeSceneAvailable = 0x0048E7D0U;

void __cdecl post_native_left_click() noexcept {
  (void)get_send_message_entry()(
      native_pointer(static_cast<std::uint32_t>(game_window_handle())),
      0x0202U, 0U, 0);
}

std::uint32_t __fastcall read_window_width(void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint32_t __fastcall read_window_height(void* object, void*) noexcept {
  return field_u32_default_height(object);
}

void __fastcall configure_text_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_text_shadow(
    void*, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor(), value);
}

void __fastcall configure_text_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_text_tail_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

void __fastcall show_title_cursor(void* object, void*) noexcept {
  show_tracker_cursor(object);
}

void __fastcall pop_title_window(void* object, void*) noexcept {
  draw_dialog_window_top_layer(object, nullptr);
}

std::uint8_t __fastcall read_title_action_byte(void* object, void*) noexcept {
  return field_u8_default_action_mode(object);
}

constexpr TitleSceneDrawDependencies kDefaultDrawDependencies = {
    &string_length,
    &configuration_byte_is_three,
    &read_window_width,
    &read_window_height,
    &update_game_window_cursor,
    &drain_renderer_messages_before_delay,
    &show_title_cursor,
    &post_native_left_click,
    &retain_render_frame,
    &draw_dialog_window,
    &configure_text_state,
    &configure_text_shadow,
    &configure_text_color,
    &configure_text_tail_color,
    &move_text,
    &process_text_bytes,
    &release_render_frame,
    &read_title_action_byte,
    &run_cursor_hold_iterations,
    &pop_title_window,
    &wait_for_cursor_interaction_end,
};

TitleSceneDrawDependencies draw_dependencies = kDefaultDrawDependencies;

StartupTitleSceneDependencies title_scene_dependencies = {
    &format_title_text,
    &wait_for_cursor_interaction_end,
    &drain_renderer_messages_before_delay,
    &show_title_dialog,
    &confirm_title_dialog,
    &draw_title_menu,
    &post_native_left_click,
};

TitleSceneExitDependencies title_exit_dependencies = {
    &wait_for_cursor_interaction_end,
    &disable_title_game_menu,
    &close_title_cd_audio,
    &stop_title_direct_sound,
    &drain_renderer_messages_before_delay,
    &configure_title_text_state,
    &configure_title_text_color,
    &refresh_selected_surface,
    &configure_title_audio,
    &fade_palette_to_black,
};

// The native scene-availability word is initialized to one in the shipped
// image. The readable runtime normally uses local storage instead of the
// mapped executable, so the fallback must preserve that PE initializer or
// title/scenario teardown incorrectly treats the scene as unavailable.
std::uint32_t scene_available = 1;

std::uint32_t& scene_available_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeSceneAvailable);
  }
  return scene_available;
}

}  // namespace

StartupTitleSceneDependencies& startup_title_scene_dependencies() noexcept {
  return title_scene_dependencies;
}

void reset_startup_title_scene_dependencies() noexcept {
  title_scene_dependencies = {
      &format_title_text,
      &wait_for_cursor_interaction_end,
      &drain_renderer_messages_before_delay,
      &show_title_dialog,
      &confirm_title_dialog,
      &draw_title_menu,
      &post_native_left_click,
  };
}

TitleSceneExitDependencies& title_scene_exit_dependencies() noexcept {
  return title_exit_dependencies;
}

TitleSceneDrawDependencies& title_scene_draw_dependencies() noexcept {
  return draw_dependencies;
}

void reset_title_scene_draw_dependencies() noexcept {
  draw_dependencies = kDefaultDrawDependencies;
}

void reset_title_scene_exit_dependencies() noexcept {
  title_exit_dependencies = {
      &wait_for_cursor_interaction_end,
      &disable_title_game_menu,
      &close_title_cd_audio,
      &stop_title_direct_sound,
      &drain_renderer_messages_before_delay,
      &configure_title_text_state,
      &configure_title_text_color,
      &refresh_selected_surface,
      &configure_title_audio,
      &fade_palette_to_black,
  };
}

std::uint32_t& title_scene_available() noexcept {
  return scene_available_storage();
}

std::uint32_t __cdecl execute_title_menu_action(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept {
  auto& access = startup_title_scene_dependencies();
  auto result = 1U;

  access.format_text_startup_title_scene_dependencies(format_arguments);
  access.pump_mouse();
  access.drain_renderer_input();

  if (mode == 0U) {
    access.load_menu(title_text_buffer(), 0U, 1U);
    access.post_left_click();
  } else if (mode == 1U) {
    result = access.replace_menu(
        title_text_buffer(), nullptr, 1U);
    access.post_left_click();
  } else if (mode == 2U) {
    access.draw_menu(reinterpret_cast<std::uint8_t*>(
        title_text_buffer()));
    access.post_left_click();
  }
  return result;
}

std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format) noexcept {
  const std::array<std::uint32_t, 1> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
  };
  return execute_title_menu_action(mode, arguments.data());
}

std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format,
    std::uint32_t argument) noexcept {
  const std::array<std::uint32_t, 2> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
      argument,
  };
  return execute_title_menu_action(mode, arguments.data());
}

std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format,
    std::uint32_t first_argument,
    std::uint32_t second_argument) noexcept {
  const std::array<std::uint32_t, 3> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
      first_argument,
      second_argument,
  };
  return execute_title_menu_action(mode, arguments.data());
}

void __cdecl draw_title_menu(std::uint8_t* text) noexcept {
  auto& access = title_scene_draw_dependencies();
  auto length = access.measure_text(
      reinterpret_cast<const char*>(text));
  std::uint32_t center_x = 0x140U;
  std::uint32_t center_y = 0xa0U;

  if (access.editor_mode()) {
    center_x = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(access.window_width_title_scene_draw_dependencies(
            native_pointer(0x004B4250U), nullptr)) / 2);
    center_y = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(access.window_height_title_scene_draw_dependencies(
            native_pointer(0x004B4250U), nullptr)) / 2 - 0x30);
  }

  length = (length >> 1U) + (length & 1U);
  const auto remainder = length % 3U;
  std::uint32_t left = 0U;
  std::uint32_t rows = 0U;
  if (remainder == 0U) {
    left = 0x18U;
    rows = length / 3U + 1U;
  } else if (remainder == 1U) {
    left = 0x10U;
    rows = length / 3U + 1U;
  } else if (remainder == 2U) {
    left = 0x20U;
    rows = length / 3U + 2U;
  }
  if (rows < 2U) rows = 2U;

  const std::uint32_t width = rows * 0x30U;
  const std::uint32_t x = center_x - (width >> 1U);
  const std::uint32_t text_x = x + left;
  const std::uint32_t text_y = center_y + 0x10U;

  access.update_cursor_write_state_stream(0);
  access.drain_input();
  access.show_cursor(native_pointer(0x00497FB0U), nullptr);
  access.post_left_click();
  access.retain_frame();
  access.draw_window(
      native_pointer(0x004B6930U), nullptr, x, center_y, width, 0x30U, 0U);
  access.configure_state(
      native_pointer(0x00492F38U), nullptr, 4U);
  access.configure_shadow(
      native_pointer(0x00492F38U), nullptr, 0U);
  access.configure_color(
      native_pointer(0x00492F38U), nullptr, 0xACU);
  access.configure_tail_color(
      native_pointer(0x00492F38U), nullptr, 0U);
  access.move_text(
      native_pointer(0x00492F38U), nullptr, text_x >> 3U, text_y);
  (void)access.process_text(
      native_pointer(0x00492F38U), text);
  access.release_frame();
  const auto action = access.action_byte_title_scene_draw_dependencies(
      native_pointer(0x004B0770U), nullptr);
  access.delay(
      static_cast<std::int32_t>((action + 1U) * 10U));
  access.pop_window(native_pointer(0x004B6930U), nullptr);
  access.wait_cursor();
}

void __cdecl exit_title_scene(std::uint32_t mode) noexcept {
  if (scene_available_storage() == 0U) return;

  auto& access = title_scene_exit_dependencies();
  access.pump_mouse();
  access.control_audio_with_zero();
  access.close_fixed_menu(native_pointer(0x004B69B8U), nullptr);
  access.stop_sound(native_pointer(0x004B69B0U), nullptr);
  access.drain_renderer_input();
  access.configure_text_title_scene_exit_dependencies_slot_1(native_pointer(0x00492F38U), nullptr, 4U);
  access.configure_text_title_scene_exit_dependencies_slot_2(native_pointer(0x00492F38U), nullptr, 0x12U);
  access.finish_scene();

  if (mode == 1U) {
    access.configure_audio(1U, 0U, 0U, 0U, 0U);
  } else if (mode < 4U) {
    access.configure_audio(
        static_cast<std::uint16_t>(mode), 0U, 1U, 0U, 0U);
  }
  access.initialize_text();
}

}  // namespace caocao::native
