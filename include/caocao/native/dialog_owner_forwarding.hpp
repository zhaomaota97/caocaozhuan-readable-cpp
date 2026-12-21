#pragma once

#include <cstdint>

namespace caocao::native {

using DialogOwnerSendMessageEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using DialogOwnerGetActiveWindowEntry = void* (__stdcall*)() noexcept;
using DialogOwnerSetActiveWindowEntry = void* (__stdcall*)(void* window) noexcept;
using DialogOwnerFindEntry = void* (__cdecl*)(std::int32_t window) noexcept;
using DialogOwnerWindowEntry = void* (__fastcall*)(void* owner) noexcept;

struct DialogOwnerForwardingDependencies {
  DialogOwnerSendMessageEntry send_message;
  DialogOwnerGetActiveWindowEntry get_active_window;
  DialogOwnerSetActiveWindowEntry set_active_window;
  DialogOwnerFindEntry find_owner;
  DialogOwnerWindowEntry owner_window;
};

DialogOwnerForwardingDependencies&
dialog_owner_forwarding_dependencies() noexcept;
void reset_dialog_owner_forwarding_dependencies() noexcept;

// Native function 0x0046E3C8. Forward system-command notifications, special
// child messages, owner/editor activation, and otherwise dispatch virtual slot
// +0x04 with the complete message arguments.
std::uint32_t __fastcall handle_dialog_owner_message_46e3c8(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
