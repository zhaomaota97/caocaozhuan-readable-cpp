#include <caocao/native/save_prompt_sequence.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/save_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSavePromptMode = 0x004AC63CU;
constexpr std::uintptr_t kSavePromptText = 0x0048E210U;

std::uint32_t __cdecl default_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action(mode, arguments);
}

void __cdecl default_save_state() noexcept {
  (void)save_state_dialog();
}

constexpr SavePromptSequenceDependencies kDefaultDependencies = {
    &refresh_selected_surface,
    &refresh_loaded_palette,
    &store_u8_invoke_slot_7,
    &default_title_action,
    &default_save_state,
    &fade_palette_to_black,
};

SavePromptSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

SavePromptSequenceDependencies&
save_prompt_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_save_prompt_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl prompt_and_save_state() noexcept {
  auto& access = save_prompt_sequence_dependencies();
  access.refresh_surface_save_prompt_sequence_dependencies();
  access.refresh_palette();
  access.store_mode(
      reinterpret_cast<void*>(kSavePromptMode), 4U);
  const std::array<std::uint32_t, 1> arguments = {
      static_cast<std::uint32_t>(kSavePromptText),
  };
  if (access.run_title_action(1U, arguments.data()) != 0U) {
    access.save_state();
  }
  access.initialize_text();
}

}  // namespace caocao::native
