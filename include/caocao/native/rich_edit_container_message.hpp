#pragma once

#include <cstdint>

namespace caocao::native {

using RichEditContainerInitializeEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using RichEditContainerDispatchEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;
using RichEditContainerSwitchEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;
using RichEditContainerSendEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using RichEditContainerEndEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;

struct RichEditContainerMessageDependencies {
  RichEditContainerInitializeEntry initialize_receiver;
  RichEditContainerDispatchEntry dispatch_primary;
  RichEditContainerDispatchEntry dispatch_secondary;
  RichEditContainerSwitchEntry switch_mode;
  RichEditContainerSendEntry send_message;
  RichEditContainerEndEntry end_dialog;
};

RichEditContainerMessageDependencies&
rich_edit_container_message_dependencies() noexcept;
void reset_rich_edit_container_message_dependencies() noexcept;

// Dispatch the rich-edit container dialog. Initialization initializes the
// receiver, forwards command 0x5B1 to the embedded +0x5C object and command
// 0x3EB to the embedded +0xDB4 object, then selects mode zero. Other messages
// are offered to those objects in the same order; selection notifications and
// the close command are handled only after both objects decline the message.
std::uint32_t __fastcall handle_rich_edit_container_message(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
