#pragma once

#include <cstdint>

namespace caocao::native {

struct SessionInputPoint {
  std::int32_t x;
  std::int32_t y;
};

using SessionInputWindowProcEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using SessionInputGetCaptureEntry = void*(__stdcall*)() noexcept;
using SessionInputPointEntry = void(__fastcall*)(
    void* session, void*, const SessionInputPoint* point) noexcept;
using SessionInputHitEntry = std::uint8_t(__fastcall*)(
    void* session, void*, std::uint32_t x, std::uint32_t y) noexcept;
using SessionInputSelectionEntry = void(__fastcall*)(
    void* session, void*, std::uint32_t selection) noexcept;
using SessionInputActionEntry = void(__fastcall*)(void* session, void*) noexcept;
using SessionInputReadIndexEntry = std::uint8_t(__fastcall*)(
    void* session, void*) noexcept;

struct SessionInputMessageDependencies {
  void** session;
  SessionInputWindowProcEntry call_def_window_proc;
  SessionInputWindowProcEntry call_default_window_proc;
  SessionInputGetCaptureEntry get_capture;
  SessionInputPointEntry track_hover;
  SessionInputPointEntry enter_hover;
  SessionInputPointEntry release_hover;
  SessionInputHitEntry hit_test;
  SessionInputSelectionEntry apply_selection;
  SessionInputActionEntry prepare_selection;
  SessionInputReadIndexEntry read_selected_index;
  SessionInputSelectionEntry toggle_selection;
  SessionInputActionEntry finalize_selection;
};

SessionInputMessageDependencies& session_input_message_dependencies() noexcept;
void reset_session_input_message_dependencies() noexcept;

// Dispatch the native session input window messages in their exact signed
// message-range, capture-ownership, repeated-read and fallback order.
std::uint32_t __stdcall dispatch_session_input_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

}  // namespace caocao::native
