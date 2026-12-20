#include <caocao/native/startup_title_scene.hpp>

#include <caocao/native/mouse_input.hpp>
#include <caocao/native/startup_title_text.hpp>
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

void unused_menu_draw(std::uint8_t*) noexcept {}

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

StartupTitleSceneDependencies title_scene_dependencies = {
    &format_title_text_42f190,
    &wait_for_cursor_interaction_end_42c600,
    &drain_renderer_messages_before_delay_42c557,
    &unused_menu_load,
    &unused_menu_replace,
    &unused_menu_draw,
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
      &unused_menu_draw,
      &post_native_left_click,
  };
}

TitleSceneExitDependencies& title_scene_exit_dependencies() noexcept {
  return title_exit_dependencies;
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
