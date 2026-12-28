#include <caocao/native/game_window_procedure.hpp>

#include <caocao/native/application_event_dispatch.hpp>
#include <caocao/native/application_menu_extensions.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/suspend_resume.hpp>
#include <caocao/native/text_dialog_confirmation.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

#include <cstddef>
#include <cstdio>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kHiddenChildFlagStorage = 0;
constexpr std::uintptr_t kApplicationWindowHandle = 0x004B6A8CU;
constexpr std::uintptr_t kDefaultWindowProcedureSlot = 0x00486378U;
constexpr std::uintptr_t kDefaultConfigurationRecord = 0x00497FB0U;
constexpr std::uintptr_t kMouseState = 0x00497FB0U;
constexpr std::uintptr_t kNativeHiddenChildFlag = 0x004B6A74U;
constexpr std::uint32_t kSetRecordedCursorMessage = 0x804AU;
constexpr std::uint32_t kClearRecordedCursorMessage = 0x804BU;
constexpr std::uint32_t kCompleteActiveSelectionMessage = 0x804CU;
constexpr std::int32_t kProgressListControl = 1487;
constexpr std::uint32_t kSelectionUpdateNotification = 9U;
constexpr std::uint32_t kSelectionCompleteNotification = 0xFFFFFDD9U;
constexpr char kExtensionCommandTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'w', 'm', '-', 'c', 'o', 'm', 'm', 'a',
    'n', 'd', 0};

std::uint32_t hidden_child_flag = kHiddenChildFlagStorage;

std::uint32_t& hidden_child_flag_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeHiddenChildFlag);
  }
  return hidden_child_flag;
}

void complete_active_selection_for_trace(
    void* window, std::uint32_t item) noexcept {
  (void)window;
  std::fprintf(stderr, "trace selection-hook begin item=%lu\n",
               static_cast<unsigned long>(item));
  std::fflush(stderr);
  HWND popup = nullptr;
  for (auto candidate = ::FindWindowExA(
           nullptr, nullptr, nullptr, nullptr);
       candidate != nullptr;
       candidate = ::FindWindowExA(
           nullptr, candidate, nullptr, nullptr)) {
    DWORD owner = 0;
    (void)::GetWindowThreadProcessId(candidate, &owner);
    if (owner == ::GetCurrentProcessId() &&
        ::IsWindowVisible(candidate) != FALSE &&
        ::GetDlgItem(candidate, kProgressListControl) != nullptr) {
      popup = candidate;
      break;
    }
  }
  if (popup == nullptr) {
    std::fprintf(stderr, "trace selection-hook popup-not-found\n");
    std::fflush(stderr);
    return;
  }
  const auto list = ::GetDlgItem(popup, kProgressListControl);
  if (list == nullptr) {
    std::fprintf(stderr, "trace selection-hook list-not-found\n");
    std::fflush(stderr);
    return;
  }
  std::fprintf(stderr, "trace selection-hook dialog=%p list=%p\n",
               static_cast<void*>(popup), static_cast<void*>(list));
  std::fflush(stderr);

  LVITEMA selection{};
  selection.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
  selection.state = LVIS_SELECTED | LVIS_FOCUSED;
  (void)::SendMessageA(
      list, LVM_SETITEMSTATE, static_cast<WPARAM>(item),
      reinterpret_cast<LPARAM>(&selection));

  NMHDR notification{};
  notification.hwndFrom = list;
  notification.idFrom = kProgressListControl;
  notification.code = kSelectionUpdateNotification;
  const auto update_result = ::SendMessageA(
      popup, WM_NOTIFY, kProgressListControl,
      reinterpret_cast<LPARAM>(&notification));
  notification.code = kSelectionCompleteNotification;
  const auto complete_result = ::SendMessageA(
      popup, WM_NOTIFY, kProgressListControl,
      reinterpret_cast<LPARAM>(&notification));
  std::fprintf(stderr, "trace selection-hook notify=%ld complete=%ld\n",
               static_cast<long>(update_result),
               static_cast<long>(complete_result));
  std::fflush(stderr);

  const auto receiver = list_control_lookup(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(popup)));
  if (receiver == 0U) {
    std::fprintf(stderr, "trace selection-hook receiver-not-found\n");
    std::fflush(stderr);
    return;
  }
  std::fprintf(stderr, "trace selection-hook confirm receiver=%08lx\n",
               static_cast<unsigned long>(receiver));
  std::fflush(stderr);
  confirm_text_dialog(
      static_cast<std::uint8_t*>(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(receiver))) +
          0x0CU,
      nullptr, item);
  std::fprintf(stderr, "trace selection-hook confirm returned\n");
  std::fflush(stderr);
}

std::uintptr_t __stdcall default_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  using Entry = std::uintptr_t(__stdcall*)(
      void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
  const auto entry = *reinterpret_cast<Entry const*>(
      kDefaultWindowProcedureSlot);
  return entry(window, message, wparam, lparam);
}

void __cdecl default_handle_window_size(
    void* window, std::uintptr_t wparam, std::uint32_t lparam) noexcept {
  handle_window_size_message(window, wparam, lparam);
}

std::int32_t __cdecl default_configuration_byte_is_three() noexcept {
  return configuration_byte_is_three() ? 1 : 0;
}

std::uint32_t __cdecl default_configuration_height(
    const void*) noexcept {
  return field_u32_default_y(
      reinterpret_cast<const void*>(kDefaultConfigurationRecord));
}

void __cdecl default_center_fixed_video_overlay(void* window) noexcept {
  center_fixed_avi_overlay(window);
}

void __cdecl default_choose_window_placement(
    void* window, void* placement) noexcept {
  (void)choose_window_placement(window, placement);
}

void __cdecl default_suspend_audio_and_preserve_layout(void*) noexcept {
  suspend_audio_and_preserve_layout();
}

void __cdecl default_preserve_window_layout_extents(void*) noexcept {
  preserve_window_layout_extents();
}

void __cdecl default_resume_audio_and_preserve_layout(void*) noexcept {
  resume_audio_and_preserve_layout();
}

void __cdecl default_destroy_fixed_run_slot_two() noexcept {
  (void)destroy_fixed_run_slot_2();
}

void __cdecl default_repaint_window(
    void* window, std::uintptr_t wparam) noexcept {
  (void)wparam;
  repaint_window_default_refresh_window(window);
}

void __fastcall default_update_mouse_button_state(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t coordinates) noexcept {
  update_mouse_button_state(
      object, static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(window)),
      static_cast<std::int32_t>(message),
      static_cast<std::uint32_t>(coordinates));
}

std::uint32_t __cdecl default_dispatch_application_event(
    void* window, std::uint32_t unused, std::uint32_t message) noexcept {
  return dispatch_application_event(window, unused, message);
}

void __cdecl default_match_fixed_string(
    std::uint32_t first, std::uint32_t second) noexcept {
  match_fixed_string_state(first, second);
}

std::int32_t __stdcall default_get_window_long(
    void* window, std::int32_t index) noexcept {
  return get_get_window_long_entry()(window, index);
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::intptr_t __stdcall default_send_fixed_child_message(
    std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto* const child = *reinterpret_cast<void* const*>(
      kApplicationWindowHandle);
  return get_send_message_entry()(child, message, wparam, lparam);
}

std::uintptr_t __cdecl default_game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return window_proc_game_window_proc(window, message, wparam, lparam);
}

GameWindowProcedureDependencies dependencies = {
    &default_window_proc,
    &default_handle_window_size,
    &default_configuration_byte_is_three,
    &default_configuration_height,
    &default_center_fixed_video_overlay,
    &default_choose_window_placement,
    &default_suspend_audio_and_preserve_layout,
    &default_preserve_window_layout_extents,
    &default_resume_audio_and_preserve_layout,
    &default_destroy_fixed_run_slot_two,
    &default_repaint_window,
    &default_update_mouse_button_state,
    &default_dispatch_application_event,
    &default_match_fixed_string,
    &default_get_window_long,
    &default_is_window_visible,
    &default_show_window,
    &default_send_fixed_child_message,
    &default_game_window_proc,
    reinterpret_cast<void*>(child_window_handle()),
    &hidden_child_flag,
};

constexpr const char* notification_text(std::uint32_t identifier) noexcept {
  switch (identifier) {
    case 0x65U: return reinterpret_cast<const char*>(0x0048E8D0U);
    case 0x66U: return reinterpret_cast<const char*>(0x0048E8D8U);
    case 0x68U: return reinterpret_cast<const char*>(0x0048E8C4U);
    case 0x69U: return reinterpret_cast<const char*>(0x0048E8ECU);
    case 0x6aU: return reinterpret_cast<const char*>(0x0048E924U);
    case 0x6bU: return reinterpret_cast<const char*>(0x0048E8E0U);
    case 0x6cU: return reinterpret_cast<const char*>(0x0048E940U);
    case 0x6dU: return reinterpret_cast<const char*>(0x0048E94CU);
    case 0x6eU: return reinterpret_cast<const char*>(0x0048E930U);
    case 0x9cd3U: return reinterpret_cast<const char*>(0x0048E8F8U);
    case 0x9cd6U: return reinterpret_cast<const char*>(0x0048E908U);
    case 0x9cd7U: return reinterpret_cast<const char*>(0x0048E918U);
    default: return nullptr;
  }
}

std::uintptr_t fall_back_to_game_proc(
    const GameWindowProcedureDependencies& hooks, void* window,
    std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return hooks.game_window_proc(window, message, wparam, lparam);
}

}  // namespace

GameWindowProcedureDependencies&
game_window_procedure_dependencies() noexcept {
  dependencies.persistent_child_window =
      reinterpret_cast<void*>(child_window_handle());
  dependencies.persistent_child_hidden_flag = &hidden_child_flag_state();
  return dependencies;
}

void reset_game_window_procedure_dependencies() noexcept {
  hidden_child_flag_state() = kHiddenChildFlagStorage;
  dependencies = {
      &default_window_proc,
      &default_handle_window_size,
      &default_configuration_byte_is_three,
      &default_configuration_height,
      &default_center_fixed_video_overlay,
      &default_choose_window_placement,
      &default_suspend_audio_and_preserve_layout,
      &default_preserve_window_layout_extents,
      &default_resume_audio_and_preserve_layout,
      &default_destroy_fixed_run_slot_two,
      &default_repaint_window,
      &default_update_mouse_button_state,
      &default_dispatch_application_event,
      &default_match_fixed_string,
      &default_get_window_long,
      &default_is_window_visible,
      &default_show_window,
      &default_send_fixed_child_message,
      &default_game_window_proc,
      reinterpret_cast<void*>(child_window_handle()),
      &hidden_child_flag_state(),
  };
}

std::uintptr_t __stdcall route_game_main_window_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return route_game_main_window_message_with_hooks(
      window, message, wparam, lparam,
      game_window_procedure_dependencies());
}

std::uintptr_t __stdcall route_game_main_window_message_with_hooks(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const GameWindowProcedureDependencies& hooks) noexcept {
  if (message == 5U) {
    hooks.handle_window_size(window, wparam, static_cast<std::uint32_t>(lparam));
    return hooks.default_window_proc(window, message, wparam, lparam);
  }
  if (message == 0x14U) return 0;
  if (message == 0x21U) {
    if (hooks.configuration_byte_is_three() != 0 &&
        hooks.configuration_height(
            reinterpret_cast<const void*>(kDefaultConfigurationRecord)) >
            0x38U) {
      return 2;
    }
  } else if (message == 0x24U) {
    hooks.choose_window_placement(window, reinterpret_cast<void*>(lparam));
    return 0;
  } else if (message == 0x47U) {
    hooks.center_fixed_video_overlay(window);
  } else if (message == 0xa3U) {
    if (wparam == 2U &&
        (static_cast<std::uint32_t>(hooks.get_window_long(window, -16)) &
         0x10000U) != 0x10000U) {
      return 0;
    }
  } else if (message == 0x4eU) {
    auto* const header = reinterpret_cast<std::uint8_t*>(lparam);
    if (*reinterpret_cast<std::uint32_t*>(header + 8U) == 0xfffffdf8U) {
      const auto identifier =
          *reinterpret_cast<std::uint32_t*>(header + 4U);
      if (const auto* text = notification_text(identifier); text != nullptr) {
        *reinterpret_cast<const char**>(header + 0x0cU) = text;
      }
    }
  } else if (message == 0x111U) {
    const auto command = static_cast<std::uint32_t>(wparam) & 0xffffU;
    if (command >= 0xc100U && command <= 0xc104U &&
        readable_runtime_trace_enabled()) {
      (void)std::fputs(kExtensionCommandTrace, stderr);
      (void)std::fputc(10, stderr);
      (void)std::fflush(stderr);
    }
    if (dispatch_application_menu_extension(
            window, command)) {
      return 0;
    }
    return hooks.dispatch_application_event(window, message, wparam);
  } else if (message == 0x112U) {
    if (wparam == 0xf020U) {
      hooks.suspend_audio_and_preserve_layout(window);
      if (hooks.is_window_visible(hooks.persistent_child_window) != 0) {
        *hooks.persistent_child_hidden_flag = 1U;
        (void)hooks.show_window(hooks.persistent_child_window, 0);
      }
    } else if (wparam == 0xf030U) {
      hooks.preserve_window_layout_extents(window);
    } else if (wparam == 0xf120U) {
      hooks.resume_audio_and_preserve_layout(window);
      if (*hooks.persistent_child_hidden_flag != 0U) {
        *hooks.persistent_child_hidden_flag = 0U;
        (void)hooks.show_window(hooks.persistent_child_window, 5);
      }
    }
  } else if (message == 0x113U) {
    hooks.destroy_fixed_run_slot_two();
  } else if (message == kSetRecordedCursorMessage) {
    const auto coordinates = static_cast<std::uint32_t>(lparam);
    if (readable_runtime_trace_enabled()) {
      std::fputs("recorded-cursor set\n", stderr);
      std::fflush(stderr);
    }
    set_recorded_input_cursor_position(
        static_cast<std::int16_t>(coordinates & 0xffffU),
        static_cast<std::int16_t>((coordinates >> 16U) & 0xffffU));
    return 0;
  } else if (message == kClearRecordedCursorMessage) {
    clear_recorded_input_cursor_position();
    return 0;
  } else if (message == kCompleteActiveSelectionMessage) {
    if (readable_runtime_trace_enabled() ||
        readable_native_diagnostic_enabled()) {
      complete_active_selection_for_trace(
          window, static_cast<std::uint32_t>(wparam));
    }
    return 0;
  } else if (message >= 0x200U && message <= 0x206U) {
    hooks.update_mouse_button_state(
        reinterpret_cast<void*>(kMouseState), nullptr, window, message,
        static_cast<std::uintptr_t>(lparam));
  } else if (message == 0x311U) {
    hooks.repaint_window(window, wparam);
  } else if (message == 0x3b9U) {
    hooks.match_fixed_string(
        static_cast<std::uint32_t>(wparam),
        static_cast<std::uint32_t>(lparam));
  } else if (message == 0x401U) {
    (void)hooks.send_fixed_child_message(
        5U, wparam, lparam);
  }

  return fall_back_to_game_proc(hooks, window, message, wparam, lparam);
}

}  // namespace caocao::native
