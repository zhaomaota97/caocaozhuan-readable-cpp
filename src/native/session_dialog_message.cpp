#include <caocao/native/session_dialog_message.hpp>

namespace caocao::native {
namespace {

std::uint32_t __stdcall unavailable_window_proc(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

std::uint8_t __fastcall unavailable_hit_test(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0xFFU;
}

void __fastcall unavailable_selection(void*, void*, std::uint32_t) noexcept {}
void __fastcall unavailable_action(void*, void*) noexcept {}

std::uint8_t __fastcall unavailable_read_index(void*, void*) noexcept {
  return 0xFFU;
}

void* fixed_session_dialog = nullptr;

const SessionDialogMessageDependencies kDefaultDependencies = {
    &fixed_session_dialog,
    &unavailable_window_proc,
    &unavailable_window_proc,
    &unavailable_hit_test,
    &unavailable_selection,
    &unavailable_action,
    &unavailable_read_index,
    &unavailable_selection,
    &unavailable_action,
};

SessionDialogMessageDependencies dependencies = kDefaultDependencies;

}  // namespace

SessionDialogMessageDependencies&
session_dialog_message_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  fixed_session_dialog = nullptr;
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
