#include <caocao/native/text_dialog_dispatch.hpp>

#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_fragment_render.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/list_control_message_pump.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/quantity_dialog_initialization.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedState496f38 = 0x00496F38U;
constexpr std::uint32_t kAlternateTextMode1 = 0x00486E78U;
constexpr std::uint32_t kAlternateTextMode2 = 0x00486E80U;
constexpr std::uint32_t kQuantityDialogResource = 0x015AU;

std::uint32_t __cdecl default_editor_mode() noexcept {
  return global_byte_4ac63c_equals_3() ? 1U : 0U;
}

std::uint32_t __fastcall default_fixed_state_is_zero(
    const void* object, void*) noexcept {
  return first_u32_is_zero(object);
}

std::int32_t __stdcall default_get_window_rect(
    void* window, void* rectangle) noexcept {
  return get_get_window_rectangle_entry()(window, rectangle);
}

std::uint32_t __cdecl default_confirm_fixed(
    void* window, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  return confirm_fixed_dialog(
             window, field_10, field_14, field_0c)
             ? 1U
             : 0U;
}

void* __fastcall default_construct_text(void* object, void*) noexcept {
  return initialize_text_composite_default_construct_text(object);
}

void* __fastcall default_construct_composite(void* object, void*) noexcept {
  return initialize_composite(object, nullptr);
}

std::intptr_t __fastcall default_create_child(
    void* object, void*, void* parent, void* field_24) noexcept {
  return open_dialog_default_create(object, nullptr, parent, field_24);
}

void __fastcall default_render_fragment(
    void*, void*, const std::uint8_t* text) noexcept {
  render_dialog_fragment(nullptr, nullptr, text);
}

std::int32_t __fastcall default_initialize_quantity(
    void* object, void*, std::uint32_t resource, void* parent,
    const std::uint8_t* text, std::uint32_t flag) noexcept {
  return initialize_quantity_dialog_default_initialize(
      object, nullptr, resource, parent, text, flag);
}

constexpr TextDialogDispatchDependencies kDefaultDependencies = {
    &default_editor_mode,
    &default_fixed_state_is_zero,
    &default_get_window_rect,
    &show_fixed_dialog,
    &default_confirm_fixed,
    &default_construct_text,
    &default_construct_composite,
    &default_create_child,
    &default_render_fragment,
    &pump_list_control_messages,
    &destroy_list_control_window,
    &destroy_destroy_lambda_members,
    &default_initialize_quantity,
    &destroy_lambda_members,
};

TextDialogDispatchDependencies dependencies = kDefaultDependencies;

void* fixed_pointer(std::uintptr_t value) noexcept {
  return reinterpret_cast<void*>(value);
}

}  // namespace

TextDialogDispatchDependencies& text_dialog_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_text_dialog_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_text_dialog(
    void* window, std::uint32_t field_2, const std::uint16_t* text,
    std::int32_t mode) noexcept {
  std::uint32_t result = 0;
  auto& hooks = dependencies;

  bool quantity_path = hooks.editor_mode() == 0U;
  if (quantity_path) {
    quantity_path =
        hooks.fixed_state_is_zero(
            fixed_pointer(kFixedState496f38), nullptr) == 0U;
  }

  if (!quantity_path) {
    const auto text_value = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(text));
    if (mode == 0) {
      hooks.show_fixed(window, text_value, 0U, 1U);
      return result;
    }

    std::uint32_t alternate_text = 0U;
    if (mode == 1) {
      alternate_text = kAlternateTextMode1;
    } else if (mode == 2) {
      alternate_text = kAlternateTextMode2;
    }
    return hooks.confirm_fixed(
        window, text_value, alternate_text, 1U);
  }

  if (mode == 0) {
    alignas(8) std::array<std::uint8_t, 0x50> text_object{};
    (void)hooks.construct_text(text_object.data(), nullptr);
    NativeWindowRectangle rectangle{};
    (void)hooks.get_window_rect(window, &rectangle);
    (void)hooks.create_child(
        text_object.data(), nullptr, window,
        fixed_pointer(static_cast<std::uintptr_t>(field_2)));
    hooks.render_fragment(
        text_object.data(), nullptr,
        reinterpret_cast<const std::uint8_t*>(text));
    (void)hooks.pump_quantity_dialog_initialization_dependencies(text_object.data());
    hooks.destroy_child_text_dialog_dispatch_dependencies(text_object.data());
    (void)hooks.destroy_base_text_dialog_dispatch_dependencies(text_object.data(), nullptr);
    return result;
  }

  alignas(8) std::array<std::uint8_t, 0x60> composite{};
  (void)hooks.construct_composite(composite.data(), nullptr);
  if (mode == 1 || mode == 2) {
    result = static_cast<std::uint32_t>(hooks.initialize_quantity(
        composite.data(), nullptr, kQuantityDialogResource, window,
        reinterpret_cast<const std::uint8_t*>(text), mode == 1 ? 1U : 0U));
  }
  hooks.destroy_members(composite.data(), nullptr);
  return result;
}

}  // namespace caocao::native
