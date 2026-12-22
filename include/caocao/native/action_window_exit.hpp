#pragma once

#include <cstdint>

namespace caocao::native {

using ActionWindowLifecycleNoArgEntry = void (__cdecl*)() noexcept;
using ActionWindowLifecycleDestroyEntry =
    void (__fastcall*)(void* object) noexcept;

struct ActionWindowLifecycleDependencies {
  ActionWindowLifecycleNoArgEntry initialize_action_window_lifecycle_dependencies;
  ActionWindowLifecycleNoArgEntry register_exit_action_window_lifecycle_dependencies;
  ActionWindowLifecycleDestroyEntry destroy_windows;
};

ActionWindowLifecycleDependencies&
action_window_lifecycle_dependencies() noexcept;
void reset_action_window_lifecycle_dependencies() noexcept;

// Native function 0x004785D6. Initialize the fixed 0x004B6C78 action-window
// object, then register the native exit callback in that exact order.
void __cdecl initialize_action_window() noexcept;

// Native function 0x00478606. Destroy the fixed 0x004B6C78 action-window
// object through the restored windows-object destructor chain.
void __cdecl destroy_action_window_main() noexcept;

}  // namespace caocao::native
