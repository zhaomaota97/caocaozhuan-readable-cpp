#pragma once

#include <cstdint>

namespace caocao::native {

using WindowTransitionIsWindowEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowTransitionLockEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowTransitionMethodEntry = void (__cdecl*)(void* object) noexcept;

struct WindowTransitionDependencies {
  WindowTransitionIsWindowEntry is_window;
  WindowTransitionLockEntry lock_window_update;
  WindowTransitionMethodEntry release_string_object_462d7c;
  WindowTransitionMethodEntry deactivate_string_object_462dc9;
  WindowTransitionMethodEntry release_secondary_object_46308d;
  WindowTransitionMethodEntry deactivate_secondary_object_463111;
};

WindowTransitionDependencies& window_transition_dependencies() noexcept;
void reset_window_transition_dependencies() noexcept;

// Readable backing storage for the native fixed window object at 0x004B6A98.
void* transition_window_object_4b6a98() noexcept;

// Native function 0x00475EFA. Invoke three 0x00462D7C releases followed by
// two 0x0046308D releases on fixed subobjects of the supplied window object.
void release_transition_object_475efa(void* object) noexcept;

// Native function 0x00475F45. Lock the object window, invoke three 0x00462DC9
// operations, unlock, then invoke two 0x00463111 operations. Each lock is
// guarded by a separate IsWindow call against the same object handle.
void flush_transition_object_475f45(void* object) noexcept;

}  // namespace caocao::native
