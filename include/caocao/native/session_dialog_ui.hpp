#pragma once

#include <cstdint>

namespace caocao::native {

using SessionGetDialogItemEntry = void* (__stdcall*)(
    void* window, std::int32_t item) noexcept;
using SessionEnableWindowEntry = int (__stdcall*)(
    void* window, int enable) noexcept;
using SessionSendMessageEntry = std::uintptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
using SessionPointInRectangleEntry = int (__stdcall*)(
    const void* rectangle, std::int32_t x, std::int32_t y) noexcept;
using SessionFormatStatusTextEntry = int (__cdecl*)(
    char* buffer, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept;
using SessionSendDialogItemMessageEntry = std::uintptr_t (__stdcall*)(
    void* window, std::int32_t item, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

struct SessionDialogUiDependencies {
  SessionGetDialogItemEntry get_dialog_item;
  SessionEnableWindowEntry enable_window;
  SessionSendMessageEntry send_message;
  SessionPointInRectangleEntry point_in_rectangle;
  SessionFormatStatusTextEntry format_status_text;
  SessionSendDialogItemMessageEntry send_dialog_item_message;
  const std::uint8_t* point_rectangles;
};

SessionDialogUiDependencies& session_dialog_ui_dependencies() noexcept;
void reset_session_dialog_ui_dependencies() noexcept;

void set_session_selection_45c085(
    void* object, std::uint8_t selection) noexcept;
void attach_session_dialog_window_45c528(
    void* object, void* window) noexcept;
void send_session_previous_command_45d275(void* object) noexcept;
void send_session_next_command_45d299(void* object) noexcept;
std::uint8_t session_hover_region_45df3c(const void* point) noexcept;
void update_session_status_text_45daa5(void* object) noexcept;

}  // namespace caocao::native
