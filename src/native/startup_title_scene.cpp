#include <caocao/native/startup_title_scene.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_text.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_text_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

void unused_no_arg() noexcept {}

void unused_menu_load(void*, std::uint32_t, std::uint32_t) noexcept {}

std::uint32_t unused_menu_replace(void*, void*, std::uint32_t) noexcept {
  return 1;
}

void __fastcall unused_method(void*, void*) noexcept {}

void __fastcall unused_method_value(
    void*, void*, std::uint32_t) noexcept {}

void unused_audio_config(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {}

void __cdecl post_native_left_click() noexcept {
  (void)get_send_message_entry()(
      native_pointer(static_cast<std::uint32_t>(game_window_handle_4b6a68())),
      0x0202U, 0U, 0);
}

std::uint32_t __fastcall read_window_width(void* object, void*) noexcept {
  return field_u32_455e44(object);
}

std::uint32_t __fastcall read_window_height(void* object, void*) noexcept {
  return field_u32_455e6b(object);
}

void __fastcall configure_text_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_text_shadow(
    void*, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor_492f38(), value);
}

void __fastcall configure_text_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_text_tail_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor_492f38(), x, y);
}

void __fastcall show_title_cursor(void* object, void*) noexcept {
  show_tracker_cursor_426066(object);
}

void __fastcall pop_title_window(void* object, void*) noexcept {
  draw_dialog_window_top_layer_473623(object, nullptr);
}

std::uint8_t __fastcall read_title_action_byte(void* object, void*) noexcept {
  return field_u8_41c330(object);
}

constexpr TitleSceneDrawDependencies kDefaultDrawDependencies = {
    &string_length_47fc5a,
    &global_byte_4ac63c_equals_3_40b922,
    &read_window_width,
    &read_window_height,
    &update_game_window_cursor_42b81b,
    &drain_renderer_messages_before_delay_42c557,
    &show_title_cursor,
    &post_native_left_click,
    &retain_render_frame_41e5db,
    &draw_dialog_window_4735bb,
    &configure_text_state,
    &configure_text_shadow,
    &configure_text_color,
    &configure_text_tail_color,
    &move_text,
    &process_text_bytes_40fa1a,
    &release_render_frame_41e5f6,
    &read_title_action_byte,
    &run_cursor_hold_iterations_42c646,
    &pop_title_window,
    &wait_for_cursor_interaction_end_42c600,
};

TitleSceneDrawDependencies draw_dependencies = kDefaultDrawDependencies;

StartupTitleSceneDependencies title_scene_dependencies = {
    &format_title_text_42f190,
    &wait_for_cursor_interaction_end_42c600,
    &drain_renderer_messages_before_delay_42c557,
    &unused_menu_load,
    &unused_menu_replace,
    &draw_title_menu_42f433,
    &post_native_left_click,
};

TitleSceneExitDependencies title_exit_dependencies = {
    &wait_for_cursor_interaction_end_42c600,
    &unused_no_arg,
    &unused_method,
    &unused_method,
    &drain_renderer_messages_before_delay_42c557,
    &unused_method_value,
    &unused_method_value,
    &unused_no_arg,
    &unused_audio_config,
    &unused_no_arg,
};

std::uint32_t scene_available_48e7d0 = 0;

}  // namespace

StartupTitleSceneDependencies& startup_title_scene_dependencies() noexcept {
  return title_scene_dependencies;
}

void reset_startup_title_scene_dependencies() noexcept {
  title_scene_dependencies = {
      &format_title_text_42f190,
      &wait_for_cursor_interaction_end_42c600,
      &drain_renderer_messages_before_delay_42c557,
      &unused_menu_load,
      &unused_menu_replace,
      &draw_title_menu_42f433,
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
      &wait_for_cursor_interaction_end_42c600,
      &unused_no_arg,
      &unused_method,
      &unused_method,
      &drain_renderer_messages_before_delay_42c557,
      &unused_method_value,
      &unused_method_value,
      &unused_no_arg,
      &unused_audio_config,
      &unused_no_arg,
  };
}

std::uint32_t& title_scene_available_48e7d0() noexcept {
  return scene_available_48e7d0;
}

std::uint32_t __cdecl execute_title_menu_action_42f699(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept {
  auto& access = startup_title_scene_dependencies();
  auto result = 1U;

  access.format_text_42f190(format_arguments);
  access.pump_mouse_42c600();
  access.drain_renderer_input_42c557();

  if (mode == 0U) {
    access.load_menu_474b59(title_text_buffer_4b1a18(), 0U, 1U);
    access.post_left_click();
  } else if (mode == 1U) {
    result = access.replace_menu_474af0(
        title_text_buffer_4b1a18(), nullptr, 1U);
    access.post_left_click();
  } else if (mode == 2U) {
    access.draw_menu_42f433(reinterpret_cast<std::uint8_t*>(
        title_text_buffer_4b1a18()));
    access.post_left_click();
  }
  return result;
}

void __cdecl draw_title_menu_42f433(std::uint8_t* text) noexcept {
  auto& access = title_scene_draw_dependencies();
  auto length = access.measure_text_47fc5a(
      reinterpret_cast<const char*>(text));
  std::uint32_t center_x = 0x140U;
  std::uint32_t center_y = 0xa0U;

  if (access.editor_mode_40b922()) {
    center_x = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(access.window_width_455e44(
            native_pointer(0x004B4250U), nullptr)) / 2);
    center_y = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(access.window_height_455e6b(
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

  access.update_cursor_42b81b(0);
  access.drain_input_42c557();
  access.show_cursor_426066(native_pointer(0x00497FB0U), nullptr);
  access.post_left_click();
  access.retain_frame_41e5db();
  access.draw_window_4735bb(
      native_pointer(0x004B6930U), nullptr, x, center_y, width, 0x30U, 0U);
  access.configure_state_40ed36(
      native_pointer(0x00492F38U), nullptr, 4U);
  access.configure_shadow_40ed0a(
      native_pointer(0x00492F38U), nullptr, 0U);
  access.configure_color_40ec84(
      native_pointer(0x00492F38U), nullptr, 0xACU);
  access.configure_tail_color_40ecbc(
      native_pointer(0x00492F38U), nullptr, 0U);
  access.move_text_40ebd7(
      native_pointer(0x00492F38U), nullptr, text_x >> 3U, text_y);
  (void)access.process_text_40fa1a(
      native_pointer(0x00492F38U), text);
  access.release_frame_41e5f6();
  const auto action = access.action_byte_41c330(
      native_pointer(0x004B0770U), nullptr);
  access.delay_42c646(
      static_cast<std::int32_t>((action + 1U) * 10U));
  access.pop_window_473623(native_pointer(0x004B6930U), nullptr);
  access.wait_cursor_42c600();
}

void __cdecl exit_title_scene_42f754(std::uint32_t mode) noexcept {
  if (scene_available_48e7d0 == 0U) return;

  auto& access = title_scene_exit_dependencies();
  access.pump_mouse_42c600();
  access.control_audio_4759bc_zero();
  access.close_fixed_menu_474619(native_pointer(0x004B69B8U), nullptr);
  access.stop_sound_474652(native_pointer(0x004B69B0U), nullptr);
  access.drain_renderer_input_42c557();
  access.configure_text_40ed36(native_pointer(0x00492F38U), nullptr, 4U);
  access.configure_text_40ec84(native_pointer(0x00492F38U), nullptr, 0x12U);
  access.finish_scene_41e68f();

  if (mode == 1U) {
    access.configure_audio_41f862(1U, 0U, 0U, 0U, 0U);
  } else if (mode < 4U) {
    access.configure_audio_41f862(
        static_cast<std::uint16_t>(mode), 0U, 1U, 0U, 0U);
  }
  access.initialize_text_41e222();
}

}  // namespace caocao::native
