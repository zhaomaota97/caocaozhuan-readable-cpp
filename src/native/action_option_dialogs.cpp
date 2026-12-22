#include <caocao/native/action_option_dialogs.hpp>

#include <caocao/native/action_sound_result.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t native_pointer_value(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

std::int32_t narrow_dialog_result(std::intptr_t result) noexcept {
  return static_cast<std::int32_t>(result);
}

void* __fastcall default_construct_layout(void* object, void* edx) noexcept {
  return construct_text_layout_composite(object, edx);
}

void* __fastcall default_construct_composite(void* object, void* edx) noexcept {
  (void)edx;
  return initialize_text_composite_default_construct_composite(object);
}

void __fastcall default_set_text(
    void* object, void* edx, const void* text) noexcept {
  store_nested_u32(object, edx, native_pointer_value(text));
}

std::int32_t __fastcall default_open_dialog_11a(
    void* object, void* edx, void* parent) noexcept {
  return narrow_dialog_result(open_dialog_default_open_dialog_11a(object, edx, parent));
}

std::int32_t __fastcall default_open_dialog_f2(
    void* object, void* edx, void* parent) noexcept {
  return narrow_dialog_result(open_dialog_default_open_dialog_f2(object, edx, parent));
}

void __fastcall default_destroy_layout(void* object, void* edx) noexcept {
  destroy_layout_windows(object, edx);
}

void __fastcall default_destroy_composite(void* object, void* edx) noexcept {
  destroy_composite_subobjects(object, edx);
}

const ActionOptionTextDialogDependencies kDefaultTextDialogDependencies = {
    &default_construct_layout,
    &default_set_text,
    &default_open_dialog_11a,
    &default_destroy_layout,
    &default_construct_composite,
    &default_open_dialog_f2,
    &default_destroy_composite,
};

std::uint32_t __fastcall default_test_mask(
    void* object, void* edx, std::uint32_t mask) noexcept {
  (void)edx;
  return byte_mask_is_set(object, mask);
}

std::int32_t __cdecl default_prompt(const void* text) noexcept {
  return show_composite_text_dialog(text);
}

void __fastcall default_mark_sound(
    void* object, void* edx, std::uint8_t sound) noexcept {
  mark_action_sound_result(object, edx, sound);
}

const ActionOptionLoopDependencies kDefaultLoopDependencies = {
    &default_test_mask,
    &default_prompt,
    &default_mark_sound,
};

ActionOptionTextDialogDependencies text_dialog_dependencies =
    kDefaultTextDialogDependencies;
ActionOptionLoopDependencies loop_dependencies = kDefaultLoopDependencies;

}  // namespace

ActionOptionTextDialogDependencies&
action_option_text_dialog_dependencies() noexcept {
  return text_dialog_dependencies;
}

void reset_action_option_text_dialog_dependencies() noexcept {
  text_dialog_dependencies = kDefaultTextDialogDependencies;
}

ActionOptionLoopDependencies& action_option_loop_dependencies() noexcept {
  return loop_dependencies;
}

void reset_action_option_loop_dependencies() noexcept {
  loop_dependencies = kDefaultLoopDependencies;
}

std::uint8_t __cdecl show_layout_text_dialog(const void* text) noexcept {
  auto& hooks = action_option_text_dialog_dependencies();
  alignas(16) std::array<std::uint8_t, 0x98> object{};
  (void)hooks.construct_layout(object.data(), nullptr);
  hooks.set_text(object.data(), nullptr, text);
  const auto result = hooks.open_layout_dialog(
      object.data(), nullptr, dialog_parent());
  hooks.destroy_layout(object.data(), nullptr);
  return static_cast<std::uint8_t>(result);
}

std::int32_t __cdecl show_composite_text_dialog(const void* text) noexcept {
  auto& hooks = action_option_text_dialog_dependencies();
  alignas(16) std::array<std::uint8_t, 0x10c> object{};
  (void)hooks.construct_composite(object.data(), nullptr);
  hooks.set_text(object.data(), nullptr, text);
  const auto result = hooks.open_composite_dialog(
      object.data(), nullptr, dialog_parent());
  hooks.destroy_composite(object.data(), nullptr);
  return result;
}

void __fastcall dispatch_text_dialog_results(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_option_loop_dependencies();
  while (hooks.test_mask(object, nullptr, 2U) == 0U) {
    const auto result = hooks.prompt(object);
    const auto sound = static_cast<std::uint8_t>(result);
    if (sound == 0xffU) return;
    hooks.mark_sound(object, nullptr, sound);
  }
}

}  // namespace caocao::native
