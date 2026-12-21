#include <caocao/native/save_prompt_sequence.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/save_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSavePromptMode4ac63c = 0x004AC63CU;
constexpr std::uintptr_t kSavePromptText48e210 = 0x0048E210U;

std::uint32_t __cdecl default_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action_42f699(mode, arguments);
}

void __cdecl default_save_state() noexcept {
  (void)save_state_dialog_41a466();
}

constexpr SavePromptSequenceDependencies kDefaultDependencies = {
    &refresh_selected_surface_41e68f,
    &refresh_loaded_palette_41e1e9,
    &store_u8_40be00,
    &default_title_action,
    &default_save_state,
    &fade_palette_to_black_41e222,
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

void __cdecl prompt_and_save_state_44ed5b() noexcept {
  auto& access = save_prompt_sequence_dependencies();
  access.refresh_surface_41e68f();
  access.refresh_palette_41e1e9();
  access.store_mode_40be00(
      reinterpret_cast<void*>(kSavePromptMode4ac63c), 4U);
  const auto* const prompt = reinterpret_cast<const std::uint32_t*>(
      kSavePromptText48e210);
  if (access.run_title_action_42f699(1U, prompt) != 0U) {
    access.save_state_41a466();
  }
  access.initialize_text_41e222();
}

}  // namespace caocao::native
