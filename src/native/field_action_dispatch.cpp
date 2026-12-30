#include <caocao/native/field_action_dispatch.hpp>

#include <caocao/native/action_option_dialogs.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/field_action_start.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {

namespace {

std::uint32_t __fastcall default_query_mask(
    void* state, void*, std::uint8_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(state), mask);
}

std::uint32_t __fastcall default_query_completion(
    void* state, void*, std::uint8_t mask) noexcept {
  return byte_mask_is_set(state, mask);
}

std::uint8_t __cdecl default_read_action(void* state) noexcept {
  return show_layout_text_dialog(state);
}

void __fastcall default_start_action(
    void* state, void*, std::uint8_t action) noexcept {
  start_field_action(static_cast<FieldActionState*>(state), nullptr, action);
}

void __fastcall default_stop_sound(
    void* state, void*, std::uint32_t sound,
    std::uint32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), static_cast<std::int32_t>(sound),
      static_cast<std::int32_t>(restart));
}

std::uint32_t __cdecl default_set_title_mode(std::uint32_t mode) noexcept {
  constexpr std::uint32_t kTitleFormat = 0x0048E01CU;
  const std::array<std::uint32_t, 1> arguments = {kTitleFormat};
  return execute_title_menu_action(mode, arguments.data());
}

constexpr FieldActionDispatchDependencies kDefaultDependencies = {
    &default_query_mask,
    &default_query_completion,
    &default_read_action,
    &default_start_action,
    &default_stop_sound,
    &default_set_title_mode,
};

FieldActionDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

FieldActionDispatchDependencies&
field_action_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_field_action_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall dispatch_field_actions(
    FieldActionDispatchState* state) noexcept {
  auto& hooks = field_action_dispatch_dependencies();
  if (hooks.query_mask(state, nullptr, 4U) != 0U) {
    hooks.stop_sound(reinterpret_cast<void*>(0x004B69B0U), nullptr, 2U, 1U);
    (void)hooks.set_title_mode(2U);
    return;
  }

  while (hooks.query_completion(state, nullptr, 2U) == 0U) {
    const auto action = hooks.read_action(state);
    if (action == 0xFFU) return;
    hooks.start_action(state, nullptr, action);
  }
}

}  // namespace caocao::native

