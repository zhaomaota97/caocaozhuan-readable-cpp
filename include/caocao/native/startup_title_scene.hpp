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
using TitleSceneAudioConfigEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept;

struct StartupTitleSceneDependencies {
  TitleSceneTextEntry format_text_42f190;
  TitleSceneNoArgEntry pump_mouse_42c600;
  TitleSceneNoArgEntry drain_renderer_input_42c557;
  TitleSceneMenuLoadEntry load_menu_474b59;
  TitleSceneMenuReplaceEntry replace_menu_474af0;
  TitleSceneMenuDrawEntry draw_menu_42f433;
  TitleSceneNoArgEntry post_left_click;
};

struct TitleSceneExitDependencies {
  TitleSceneNoArgEntry pump_mouse_42c600;
  TitleSceneNoArgEntry control_audio_4759bc_zero;
  TitleSceneMethodEntry close_fixed_menu_474619;
  TitleSceneMethodEntry stop_sound_474652;
  TitleSceneNoArgEntry drain_renderer_input_42c557;
  TitleSceneMethodValueEntry configure_text_40ed36;
  TitleSceneMethodValueEntry configure_text_40ec84;
  TitleSceneNoArgEntry finish_scene_41e68f;
  TitleSceneAudioConfigEntry configure_audio_41f862;
  TitleSceneNoArgEntry initialize_text_41e222;
};

StartupTitleSceneDependencies& startup_title_scene_dependencies() noexcept;
void reset_startup_title_scene_dependencies() noexcept;
TitleSceneExitDependencies& title_scene_exit_dependencies() noexcept;
void reset_title_scene_exit_dependencies() noexcept;

std::uint32_t& title_scene_available_48e7d0() noexcept;

// Native function 0x0042F699. Format the title string, quiesce mouse input and
// dispatch one of the three native menu update modes before posting a click.
std::uint32_t __cdecl execute_title_menu_action_42f699(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept;

// Native function 0x0042F754. Tear down and reconfigure the visual/audio state
// when the fixed title-scene availability flag is nonzero.
void __cdecl exit_title_scene_42f754(std::uint32_t mode) noexcept;

}  // namespace caocao::native
