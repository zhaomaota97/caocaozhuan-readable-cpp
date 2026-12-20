#pragma once

#include <cstdint>

namespace caocao::native {

struct WindowMessageDispatchObject {
  const void* vtable;
};

// Native function 0x00470686. Route a window message through the receiver's
// native vtable: handle 0x214 exclusively, handle mouse/command notifications
// through their dedicated callbacks and then the base callback, and send every
// other message directly to the base callback.
void __fastcall dispatch_window_message_470686(
    WindowMessageDispatchObject* object, void* unused_edx,
    std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

}  // namespace caocao::native
