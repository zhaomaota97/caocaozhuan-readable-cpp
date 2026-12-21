#include <caocao/native/rich_edit_choice_dialog.hpp>

#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kFirstSelectionOffset = 0x0cU;
constexpr std::size_t kSecondSelectionOffset = 0x0eU;
constexpr std::size_t kThirdSelectionOffset = 0x0fU;
constexpr std::size_t kEmbeddedEditorOffset = 0x14U;
constexpr std::uint32_t kDefaultItemMessage = 0x2bU;
constexpr std::uint32_t kChoiceMessage = 0x405U;
constexpr std::int32_t kCompactResultLimit = 200;

void __cdecl draw_default_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  draw_window_list_item_default_471fde(item, mode, point);
}

std::uint32_t __fastcall insert_choice(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  return draw_state_wrapper_dependencies().insert_40d79c(
      object, unused_edx, first, second, third);
}

std::int32_t __stdcall end_dialog(
    void* window, std::int32_t result) noexcept {
  return static_cast<std::int32_t>(::EndDialog(
      static_cast<HWND>(window), static_cast<INT_PTR>(result)));
}

constexpr EmbeddedChoiceDialogDependencies kDefaultDependencies = {
    &draw_default_item,
    &insert_choice,
    &end_dialog,
};

EmbeddedChoiceDialogDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(object) + offset);
}

}  // namespace

EmbeddedChoiceDialogDependencies&
embedded_choice_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_embedded_choice_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall handle_embedded_choice_dialog_message_46f0ac(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto window = load_u32(receiver, kWindowOffset);
  auto* const embedded_editor =
      static_cast<std::uint8_t*>(receiver) + kEmbeddedEditorOffset;
  if (dispatch_vtable_u32x4_return_at(
          embedded_editor, 0x24U, window, message, wparam, lparam) != 0U) {
    return 1U;
  }

  if (message == kDefaultItemMessage) {
    hooks.draw_default_item(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)), 1U,
        nullptr);
  } else if (message == kChoiceMessage) {
    if (static_cast<std::int32_t>(lparam) < kCompactResultLimit) {
      const auto first = load_u8(receiver, kFirstSelectionOffset);
      const auto second = load_u8(receiver, kSecondSelectionOffset);
      const auto third = load_u8(receiver, kThirdSelectionOffset);
      (void)hooks.insert_choice(
          global_state_4b0770(), nullptr, first, second, third);
    }
    (void)hooks.end_dialog(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
        static_cast<std::int32_t>(lparam));
  }

  return dispatch_vtable_u32x3_return_at(
      receiver, 0x04U, message, wparam, lparam);
}

}  // namespace caocao::native
