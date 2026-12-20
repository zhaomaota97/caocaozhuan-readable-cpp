#pragma once

#include <cstdint>

namespace caocao::native {

using ActionWindowLifecycleNoArgEntry = void (__cdecl*)() noexcept;
using ActionWindowLifecycleDestroyEntry =
    void (__fastcall*)(void* object) noexcept;

struct ActionWindowLifecycleDependencies {
  ActionWindowLifecycleNoArgEntry initialize_4785e5;
  ActionWindowLifecycleNoArgEntry register_exit_4785f4;
  ActionWindowLifecycleDestroyEntry destroy_windows_475790;
};

ActionWindowLifecycleDependencies&
action_window_lifecycle_dependencies() noexcept;
void reset_action_window_lifecycle_dependencies() noexcept;

// Native function 0x004785D6. Initialize the fixed 0x004B6C78 action-window
// object, then register the native exit callback in that exact order.
void __cdecl initialize_action_window_4785d6() noexcept;

// Native function 0x00478606. Destroy the fixed 0x004B6C78 action-window
// object through the restored windows-object destructor chain.
void __cdecl destroy_action_window_478606() noexcept;

}  // namespace caocao::native
