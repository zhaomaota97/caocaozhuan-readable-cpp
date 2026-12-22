#pragma once

#include <cstdint>

namespace caocao::native {

struct NativeMessage32 {
  std::uint32_t window;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t time;
  std::int32_t point_x;
  std::int32_t point_y;
};

using MessagePumpSetTimerEntry = std::uintptr_t(__stdcall*)(
    std::uint32_t window, std::uintptr_t identifier,
    std::uint32_t milliseconds, void* procedure) noexcept;
using MessagePumpSetCursorEntry = std::uintptr_t(__stdcall*)(
    std::uintptr_t cursor) noexcept;
using MessagePumpGetMessageEntry = std::int32_t(__stdcall*)(
    NativeMessage32* message, std::uint32_t window, std::uint32_t first,
    std::uint32_t last) noexcept;
using MessagePumpKillTimerEntry = std::int32_t(__stdcall*)(
    std::uint32_t window, std::uintptr_t identifier) noexcept;
using MessagePumpTranslateEntry = std::int32_t(__stdcall*)(
    const NativeMessage32* message) noexcept;
using MessagePumpDispatchEntry = std::intptr_t(__stdcall*)(
    const NativeMessage32* message) noexcept;
using MessagePumpCursorValueEntry = std::uint32_t(__cdecl*)(
    std::uint32_t address) noexcept;

struct ListControlMessagePumpDependencies {
  MessagePumpSetTimerEntry set_timer;
  MessagePumpSetCursorEntry set_cursor;
  MessagePumpGetMessageEntry get_message;
  MessagePumpKillTimerEntry kill_timer;
  MessagePumpTranslateEntry translate;
  MessagePumpDispatchEntry dispatch;
  MessagePumpCursorValueEntry cursor_value;
};

ListControlMessagePumpDependencies&
list_control_message_pump_dependencies() noexcept;
void reset_list_control_message_pump_dependencies() noexcept;

// Native function 0x0046D4D7. Run the list-control child message pump,
// maintaining the native drag/session cursor state and the exact 300 ms timer,
// message classification, cursor selection, translation and teardown order.
// The native epilogue leaves the final KillTimer result in EAX.
std::uint32_t __fastcall pump_list_control_messages_46d4d7(
    void* object) noexcept;

}  // namespace caocao::native
