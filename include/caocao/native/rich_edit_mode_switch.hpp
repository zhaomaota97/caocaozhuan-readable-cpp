#pragma once

#include <cstdint>

namespace caocao::native {

using RichEditSendMessageEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using RichEditWindowVisibleEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using RichEditShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using RichEditBoldUpdateEntry = void (__cdecl*)() noexcept;
using RichEditEmbeddedWindowEntry = std::uint32_t (__fastcall*)(void* object) noexcept;

struct RichEditModeDependencies {
  RichEditSendMessageEntry send_message;
  RichEditWindowVisibleEntry is_window_visible;
  RichEditShowWindowEntry show_window;
  RichEditBoldUpdateEntry update_char_bold;
  RichEditEmbeddedWindowEntry embedded_window;
};

RichEditModeDependencies& rich_edit_mode_dependencies() noexcept;
void reset_rich_edit_mode_dependencies() noexcept;

// Native function 0x0046EDBA. Hide one embedded rich-edit window and show the
// other, refreshing the bold command state when the window being hidden was
// visible. Mode zero targets +0x68 first; mode one targets +0x18 first.
void __fastcall switch_rich_edit_mode_46edba(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;

// Native function 0x0046EBC7. Offer messages to the nested editors at +0x18 and
// +0x68, handle the exact 0xFFFFFDD9 notification, then fall through to the
// outer virtual message method.
std::uint32_t __fastcall handle_rich_edit_message_46ebc7(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
