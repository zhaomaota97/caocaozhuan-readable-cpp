#pragma once

#include <cstdint>

namespace caocao::native {

using DrawStateEnableWindowEntry = std::uint32_t(__stdcall*)(
    std::uint32_t window, std::uint32_t enable) noexcept;
using DrawStateDestroyChildEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t flags) noexcept;
using DrawStateLifecycleMethodEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct DrawStateLifecycleDependencies {
  DrawStateEnableWindowEntry enable_window;
  DrawStateDestroyChildEntry destroy_child_draw_state_lifecycle_dependencies;
  DrawStateLifecycleMethodEntry unregister_base;
  DrawStateLifecycleMethodEntry destroy_base_draw_state_lifecycle_dependencies;
};

DrawStateLifecycleDependencies&
draw_state_lifecycle_dependencies() noexcept;
void reset_draw_state_lifecycle_dependencies() noexcept;

// Native function 0x0046E377. Install vtable 0x004865E0, recursively destroy
// the child draw state, then call the native base destructor at 0x0046279F.
std::uint32_t __fastcall cleanup_draw_state(
    void* object, void* unused_edx) noexcept;

// Native function 0x0046E77E. Recursively destroy the object at +0x0C and free
// it with flag one, disable/unregister this object, then clear +0x10.
std::uint32_t __fastcall destroy_child_draw_state(
    void* object, void* unused_edx) noexcept;

// Native function 0x0046E749. Disable the window at +8 when +0x14 is set,
// clear +0x14, then unregister the object through 0x004628BE.
std::uint32_t __fastcall disable_and_unregister(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
