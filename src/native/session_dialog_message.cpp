#include <caocao/native/session_dialog_message.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_selection.hpp>
#include <caocao/native/session_dialog_ui.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSessionSlot = 0x004b5e84U;

std::uint32_t __stdcall default_def_window_proc(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::uint32_t>(::DefWindowProcA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

std::uint32_t __stdcall default_game_window_proc(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::uint32_t>(window_proc_game_window_proc(
      window, message, static_cast<std::uintptr_t>(wparam),
      static_cast<std::intptr_t>(static_cast<std::int32_t>(lparam))));
}

std::uint8_t __fastcall default_hit_test(
    void* dialog, void*, std::uint32_t x, std::uint32_t y) noexcept {
  return grid_byte_main_slot_1(dialog, x, y);
}

void __fastcall default_apply_selection(
    void* dialog, void*, std::uint32_t selection) noexcept {
  apply_session_dialog_selection(dialog, nullptr, selection);
}

void __fastcall default_prepare_selection(void* dialog, void*) noexcept {
  saturate_field(dialog);
}

std::uint8_t __fastcall default_read_selected_index(
    void* dialog, void*) noexcept {
  return field_u8_invoke_slot_1(dialog);
}

void __fastcall default_toggle_selection(
    void* dialog, void*, std::uint32_t selection) noexcept {
  toggle_session_dialog_selection(dialog, nullptr, selection);
}

void __fastcall default_finalize_selection(void* dialog, void*) noexcept {
  finalize_session_selection(dialog);
}

const SessionDialogMessageDependencies kDefaultDependencies = {
    reinterpret_cast<void**>(kSessionSlot),
    &default_def_window_proc,
    &default_game_window_proc,
    &default_hit_test,
    &default_apply_selection,
    &default_prepare_selection,
    &default_read_selected_index,
    &default_toggle_selection,
    &default_finalize_selection,
};

SessionDialogMessageDependencies dependencies = kDefaultDependencies;

}  // namespace

SessionDialogMessageDependencies&
session_dialog_message_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __stdcall dispatch_session_dialog_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = session_dialog_message_dependencies();
  if (message == 0x111U) {
    return hooks.call_def_window_proc(window, message, wparam, lparam);
  }

  void* const dialog = *hooks.session_dialog;
  if (message == 0x200U) {
    if (dialog != nullptr) {
      const auto x = lparam & 0xFFFFU;
      const auto y = (lparam >> 16U) & 0xFFFFU;
      const auto selection = hooks.hit_test(dialog, nullptr, x, y);
      hooks.apply_selection(dialog, nullptr, selection);
    }
  } else if (message == 0x202U) {
    if (dialog != nullptr) {
      hooks.prepare_selection(dialog, nullptr);
      const auto selected = hooks.read_selected_index(dialog, nullptr);
      if (selected != 0xFFU) {
        const auto selected_again = hooks.read_selected_index(dialog, nullptr);
        hooks.toggle_selection(dialog, nullptr, selected_again);
      }
    }
  } else if (message == 0x205U) {
    if (dialog != nullptr) hooks.finalize_selection(dialog, nullptr);
  }

  return hooks.call_default_window_proc(window, message, wparam, lparam);
}

}  // namespace caocao::native
