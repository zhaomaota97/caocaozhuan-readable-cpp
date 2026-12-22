#pragma once

#include <cstdint>

namespace caocao::native {

using WindowTeardownChildEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using WindowTeardownUnlinkEntry = std::uint32_t (__stdcall*)(void*, std::uint32_t) noexcept;
using WindowTeardownShowEntry = std::int32_t (__stdcall*)(void*, std::int32_t) noexcept;
using WindowTeardownSetParentEntry = void* (__stdcall*)(void*, void*) noexcept;
using WindowTeardownGlobalEntry = void* (__stdcall*)() noexcept;
using WindowTeardownChainEntry = void (__fastcall*)(void*, void*) noexcept;

struct WindowTeardownDependencies {
  WindowTeardownChildEntry destroy_child;
  WindowTeardownUnlinkEntry unlink_tracker;
  WindowTeardownShowEntry show_window;
  WindowTeardownSetParentEntry set_parent;
  WindowTeardownGlobalEntry window_detach_window_pair_slot_1;
  WindowTeardownGlobalEntry window_detach_window_pair_slot_2;
  WindowTeardownGlobalEntry main_window;
  WindowTeardownGlobalEntry tracker_map;
  WindowTeardownChainEntry teardown_chain;
};

WindowTeardownDependencies& window_teardown_dependencies() noexcept;
void reset_window_teardown_dependencies() noexcept;

// Native function 0x0046D207. Release the tracked handle at receiver +4 from
// the fixed tracker map, then clear that receiver field.
void __fastcall release_tracked_handle(void* receiver) noexcept;

// Native function 0x0046E9DB. Destroy the receiver child at +0x0C, then run
// the tracked-handle release path.
void __fastcall destroy_window_chain(void* receiver) noexcept;

// Native function 0x00470036. Hide and reparent the two fixed windows to the
// main game window in native order, then destroy the receiver window chain.
void __fastcall detach_window_pair(void* receiver) noexcept;

}  // namespace caocao::native
