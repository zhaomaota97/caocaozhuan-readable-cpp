#pragma once

#include <cstdint>

namespace caocao::native {

using TitleSceneNoArgEntry = void(__cdecl*)() noexcept;
using TitleSceneTextEntry = void(__cdecl*)(const std::uint32_t*) noexcept;
using TitleSceneMenuLoadEntry = void(__cdecl*)(
    void* text, std::uint32_t first, std::uint32_t second) noexcept;
using TitleSceneMenuReplaceEntry = std::uint32_t(__cdecl*)(
    void* text, void* unused, std::uint32_t mode) noexcept;
using TitleSceneMenuDrawEntry = void(__cdecl*)(std::uint8_t* text) noexcept;
using TitleSceneMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using TitleSceneMethodValueEntry = void(__fastcall*)(
    void*, void*, std::uint32_t value) noexcept;
using TitleSceneStringLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using TitleScenePredicateEntry = bool(__cdecl*)() noexcept;
using TitleSceneSizeEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
using TitleSceneCursorUpdateEntry = void(__cdecl*)(std::int32_t index) noexcept;
using TitleSceneTextValueEntry = void(__fastcall*)(
    void*, void*, std::uint32_t value) noexcept;
using TitleSceneDrawWindowEntry = void(__fastcall*)(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept;
using TitleSceneMoveTextEntry = void(__fastcall*)(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept;
using TitleSceneProcessTextEntry = std::uint32_t(__cdecl*)(
    void* object, const std::uint8_t* text) noexcept;
using TitleSceneObjectByteEntry = std::uint8_t(__fastcall*)(void*, void*) noexcept;
using TitleSceneDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;
using TitleSceneAudioConfigEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept;

struct StartupTitleSceneDependencies {
  TitleSceneTextEntry format_text_startup_title_scene_dependencies;
  TitleSceneNoArgEntry pump_mouse;
  TitleSceneNoArgEntry drain_renderer_input;
  TitleSceneMenuLoadEntry load_menu;
  TitleSceneMenuReplaceEntry replace_menu;
  TitleSceneMenuDrawEntry draw_menu;
  TitleSceneNoArgEntry post_left_click;
};

struct TitleSceneExitDependencies {
  TitleSceneNoArgEntry pump_mouse;
  TitleSceneNoArgEntry control_audio_with_zero;
  TitleSceneMethodEntry close_fixed_menu;
  TitleSceneMethodEntry stop_sound;
  TitleSceneNoArgEntry drain_renderer_input;
  TitleSceneMethodValueEntry configure_text_title_scene_exit_dependencies_slot_1;
  TitleSceneMethodValueEntry configure_text_title_scene_exit_dependencies_slot_2;
  TitleSceneNoArgEntry finish_scene;
  TitleSceneAudioConfigEntry configure_audio;
  TitleSceneNoArgEntry initialize_text;
};

struct TitleSceneDrawDependencies {
  TitleSceneStringLengthEntry measure_text;
  TitleScenePredicateEntry editor_mode;
  TitleSceneSizeEntry window_width_title_scene_draw_dependencies;
  TitleSceneSizeEntry window_height_title_scene_draw_dependencies;
  TitleSceneCursorUpdateEntry update_cursor_write_state_stream;
  TitleSceneNoArgEntry drain_input;
  TitleSceneMethodEntry show_cursor;
  TitleSceneNoArgEntry post_left_click;
  TitleSceneNoArgEntry retain_frame;
  TitleSceneDrawWindowEntry draw_window;
  TitleSceneTextValueEntry configure_state;
  TitleSceneTextValueEntry configure_shadow;
  TitleSceneTextValueEntry configure_color;
  TitleSceneTextValueEntry configure_tail_color;
  TitleSceneMoveTextEntry move_text;
  TitleSceneProcessTextEntry process_text;
  TitleSceneNoArgEntry release_frame;
  TitleSceneObjectByteEntry action_byte_title_scene_draw_dependencies;
  TitleSceneDelayEntry delay;
  TitleSceneMethodEntry pop_window;
  TitleSceneNoArgEntry wait_cursor;
};

StartupTitleSceneDependencies& startup_title_scene_dependencies() noexcept;
void reset_startup_title_scene_dependencies() noexcept;
TitleSceneExitDependencies& title_scene_exit_dependencies() noexcept;
void reset_title_scene_exit_dependencies() noexcept;
TitleSceneDrawDependencies& title_scene_draw_dependencies() noexcept;
void reset_title_scene_draw_dependencies() noexcept;

std::uint32_t& title_scene_available() noexcept;

// Format the title string, quiesce mouse input and
// dispatch one of the three native menu update modes before posting a click.
std::uint32_t __cdecl execute_title_menu_action(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept;

// Pack a native title message into the same inline argument block that the
// original caller places on the stack before invoking the shared title action.
std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format) noexcept;
std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format, std::uint32_t argument) noexcept;
std::uint32_t __cdecl execute_title_message(
    std::uint32_t mode, const void* format, std::uint32_t first_argument,
    std::uint32_t second_argument) noexcept;

// Lay out the native two-byte title string into
// one or more 0x30-pixel rows, install the dialog window and text state, draw
// the string, wait for the title interaction and pop the dialog layer.
void __cdecl draw_title_menu(std::uint8_t* text) noexcept;

// Tear down and reconfigure the visual/audio state
// when the fixed title-scene availability flag is nonzero.
void __cdecl exit_title_scene(std::uint32_t mode) noexcept;

}  // namespace caocao::native
