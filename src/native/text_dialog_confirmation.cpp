#include <caocao/native/text_dialog_confirmation.hpp>

#include <caocao/native/rich_edit_message_helpers.hpp>
#include <caocao/native/text_dialog_save_load.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

template <typename T>
T read_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_gate_vtable_20(
    void* object, void*, std::uint32_t value) noexcept {
  return dispatch_vtable_20_u32(object, value);
}

void __fastcall default_play_click_sound(void*, void*) noexcept {
  play_fixed_click_sound();
}

std::uint32_t __fastcall default_confirm_mode_zero(
    void* object, void*, std::uint32_t value) noexcept {
  return load_text_dialog_progress(object, nullptr, value);
}

std::uint32_t __fastcall default_confirm_mode_nonzero(
    void* object, void*, std::uint32_t value) noexcept {
  return save_text_dialog_progress(object, nullptr, value);
}

std::intptr_t __stdcall default_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return window_control_dependencies().end_dialog(window, result);
}

constexpr TextDialogConfirmationDependencies kDefaultDependencies = {
    &default_gate_vtable_20,
    &default_play_click_sound,
    &default_confirm_mode_zero,
    &default_confirm_mode_nonzero,
    &default_end_dialog,
};

TextDialogConfirmationDependencies dependencies = kDefaultDependencies;

}  // namespace

TextDialogConfirmationDependencies&
text_dialog_confirmation_dependencies() noexcept {
  return dependencies;
}

void reset_text_dialog_confirmation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall confirm_text_dialog(
    void* object, void*, std::uint32_t value) noexcept {
  auto& hooks = dependencies;
  if (hooks.gate_vtable_20(object, nullptr, value) == 0U) return;

  hooks.play_click_sound(object, nullptr);
  const std::uint32_t accepted =
      read_value<std::int32_t>(object, 0x26CU) == 0
          ? hooks.confirm_mode_zero(object, nullptr, value)
          : hooks.confirm_mode_nonzero(object, nullptr, value);
  if (accepted == 0U) return;

  (void)hooks.end_dialog(
      read_value<void*>(object, 0x0CU),
      static_cast<std::intptr_t>(value));
}

}  // namespace caocao::native
