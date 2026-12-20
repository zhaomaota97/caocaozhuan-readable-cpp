#pragma once

#include <cstdint>

namespace caocao::native {

using WindowCallProcEntry = std::intptr_t (__stdcall*)(
    void* previous_procedure, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept;
using WindowPaintChildEntry = void (__cdecl*)(
    void* device_context, void* window, const void* rectangle,
    std::uint32_t flags, const void* extra) noexcept;
using WindowShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using WindowSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using WindowVirtualDispatchEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct WindowChildHandlerDependencies {
  WindowCallProcEntry call_window_proc;
  WindowPaintChildEntry paint_child;
  WindowShowEntry show_window;
  WindowSetParentEntry set_parent;
  WindowVirtualDispatchEntry dispatch_virtual;
};

WindowChildHandlerDependencies&
window_child_handler_dependencies() noexcept;
void reset_window_child_handler_dependencies() noexcept;

// Native function 0x004629DF. Forward through the previous window procedure
// stored at +0x04 and the attached window stored at +0x08.
std::intptr_t __fastcall forward_child_window_message_4629df(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

// Native function 0x00462A0C. Paint the attached window at +0x08 through the
// native five-argument child painter with null rectangles and flag one.
void __fastcall paint_attached_child_window_462a0c(
    void* object, void*, void* device_context) noexcept;

// Native function 0x00462AF9. Hide the child at +0x0C, clear its parent and
// then clear the stored child handle.
void __fastcall detach_child_window_462af9(void* object, void*) noexcept;

// Native function 0x00462F3D. Detach on message two, then dispatch the message
// through virtual slot +0x04 and return that slot's value.
std::uint32_t __fastcall handle_child_window_message_462f3d(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

}  // namespace caocao::native
