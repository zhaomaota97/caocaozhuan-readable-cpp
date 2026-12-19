#pragma once

#include <cstdint>

namespace caocao::native {

using IsWindowVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ShowWindowEntry = std::int32_t(__stdcall*)(void*, std::int32_t) noexcept;
using SendMessageEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;

struct AuxiliaryWindowSnapshot {
  std::uintptr_t auxiliary_window_4b5fdc;
  std::uintptr_t popup_window_4b5fd8;
  std::uintptr_t secondary_window_4b7508;
};

void set_is_window_visible_entry(IsWindowVisibleEntry entry) noexcept;
IsWindowVisibleEntry get_is_window_visible_entry() noexcept;
void set_show_window_entry(ShowWindowEntry entry) noexcept;
ShowWindowEntry get_show_window_entry() noexcept;
void set_send_message_entry(SendMessageEntry entry) noexcept;
SendMessageEntry get_send_message_entry() noexcept;

void set_auxiliary_window_handle_4b5fdc(std::uintptr_t handle) noexcept;
void set_popup_window_handle_4b5fd8(std::uintptr_t handle) noexcept;
void set_secondary_window_handle_4b7508(std::uintptr_t handle) noexcept;
AuxiliaryWindowSnapshot auxiliary_window_snapshot() noexcept;

void hide_auxiliary_windows_47c0e9() noexcept;

}  // namespace caocao::native
