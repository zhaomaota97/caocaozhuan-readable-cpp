#include <caocao/native/cursor_initialization.hpp>

#include <caocao/native/window_state.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCursorTableAddress497ff0 = 0x00497FF0U;

std::int32_t __stdcall system_client_to_screen(
    void* window, void* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          static_cast<LPPOINT>(point));
}

std::int32_t __stdcall system_set_cursor_position(
    std::int32_t x, std::int32_t y) noexcept {
  return ::SetCursorPos(x, y);
}

void* __stdcall system_set_cursor(void* cursor) noexcept {
  return ::SetCursor(static_cast<HCURSOR>(cursor));
}

const CursorInitializationDependencies kDefaultDependencies = {
    reinterpret_cast<void* const*>(kCursorTableAddress497ff0),
    &system_client_to_screen,
    &system_set_cursor_position,
    &system_set_cursor,
};

CursorInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

CursorInitializationDependencies&
cursor_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_cursor_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_cursor_position_425fe0(
    void* receiver, void*) noexcept {
  auto& access = cursor_initialization_dependencies();
  auto* const fields = static_cast<std::uint32_t*>(receiver);
  auto* const game_window = reinterpret_cast<void*>(game_window_handle_4b6a68());
  fields[0] = static_cast<std::uint32_t>(game_window_handle_4b6a68());
  fields[2] = 0U;
  fields[3] = 0U;
  fields[6] = 0x140U;
  fields[7] = 0xF0U;
  fields[4] = 0x140U;
  fields[5] = 0xF0U;

  (void)access.client_to_screen(game_window, &fields[4]);
  (void)access.set_cursor_position(static_cast<std::int32_t>(fields[4]),
                                   static_cast<std::int32_t>(fields[5]));
  return access.set_cursor(access.cursor_table[0]);
}

}  // namespace caocao::native
