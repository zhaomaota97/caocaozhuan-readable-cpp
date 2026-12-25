#include <caocao/native/session_input_message.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_selection.hpp>
#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/session_hover_release.hpp>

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

void* __stdcall default_get_capture() noexcept {
  return ::GetCapture();
}

void __fastcall default_track_hover(
    void* session, void*, const SessionInputPoint* point) noexcept {
  (void)track_session_hover(session, point);
}

void __fastcall default_enter_hover(
    void* session, void*, const SessionInputPoint* point) noexcept {
  (void)enter_session_hover(session, point);
}

void __fastcall default_release_hover(
    void* session, void*, const SessionInputPoint* point) noexcept {
  (void)release_session_hover_selection(session, nullptr, point);
}

std::uint8_t __fastcall default_hit_test(
    void* session, void*, std::uint32_t x, std::uint32_t y) noexcept {
  return grid_byte_main_slot_2(session, x, y);
}

void __fastcall default_apply_selection(
    void* session, void*, std::uint32_t selection) noexcept {
  apply_session_dialog_selection(session, nullptr, selection);
}

void __fastcall default_prepare_selection(void* session, void*) noexcept {
  saturate_field(session);
}

std::uint8_t __fastcall default_read_selected_index(
    void* session, void*) noexcept {
  return field_u8_invoke_slot_1(session);
}

void __fastcall default_toggle_selection(
    void* session, void*, std::uint32_t selection) noexcept {
  toggle_session_dialog_selection(session, nullptr, selection);
}

void __fastcall default_finalize_selection(void* session, void*) noexcept {
  finalize_session_selection(session);
}

const SessionInputMessageDependencies kDefaultDependencies = {
    reinterpret_cast<void**>(kSessionSlot),
    &default_def_window_proc,
    &default_game_window_proc,
    &default_get_capture,
    &default_track_hover,
    &default_enter_hover,
    &default_release_hover,
    &default_hit_test,
    &default_apply_selection,
    &default_prepare_selection,
    &default_read_selected_index,
    &default_toggle_selection,
    &default_finalize_selection,
};

SessionInputMessageDependencies dependencies = kDefaultDependencies;

SessionInputPoint unpack_point(std::uint32_t lparam) noexcept {
  return {
      static_cast<std::int32_t>(lparam & 0xFFFFU),
      static_cast<std::int32_t>((lparam >> 16U) & 0xFFFFU),
  };
}

}  // namespace

SessionInputMessageDependencies&
session_input_message_dependencies() noexcept {
  return dependencies;
}

void reset_session_input_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __stdcall dispatch_session_input_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = session_input_message_dependencies();
  void* session = *hooks.session;

  if (message < 0x201U) {
    if (message == 0x200U) {
      if (session != nullptr) {
        const auto point = unpack_point(lparam);
        if (hooks.get_capture() == window) {
          hooks.track_hover(session, nullptr, &point);
        } else {
          const auto selection = hooks.hit_test(
              session, nullptr, static_cast<std::uint32_t>(point.x),
              static_cast<std::uint32_t>(point.y));
          hooks.apply_selection(session, nullptr, selection);
        }
      }
    } else if (message == 0x111U) {
      return hooks.call_def_window_proc(window, 0x111U, wparam, lparam);
    }
  } else {
    switch (message) {
      case 0x201U: {
        const auto point = unpack_point(lparam);
        hooks.enter_hover(session, nullptr, &point);
        break;
      }
      case 0x202U:
        if (session != nullptr) {
          const auto point = unpack_point(lparam);
          if (hooks.get_capture() == window) {
            hooks.release_hover(session, nullptr, &point);
          } else {
            hooks.prepare_selection(session, nullptr);
            const auto selected = hooks.read_selected_index(session, nullptr);
            if (selected != 0xFFU) {
              const auto selected_again =
                  hooks.read_selected_index(session, nullptr);
              hooks.toggle_selection(session, nullptr, selected_again);
            }
          }
        }
        break;
      case 0x205U:
        if (session != nullptr) {
          hooks.finalize_selection(session, nullptr);
        }
        break;
      case 0x215U: {
        const SessionInputPoint point{-1, -1};
        hooks.release_hover(session, nullptr, &point);
        break;
      }
      default:
        break;
    }
  }

  return hooks.call_default_window_proc(window, message, wparam, lparam);
}

}  // namespace caocao::native
