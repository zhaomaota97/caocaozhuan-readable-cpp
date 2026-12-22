#pragma once

#include <cstdint>

namespace caocao::native {

using DrawState4ArgEntry = std::uint32_t(__cdecl*)(
    std::uint32_t device_context, std::uint32_t window,
    std::uint32_t mode, std::uint32_t pointer_argument) noexcept;
using DrawState5ArgEntry = std::uint32_t(__cdecl*)(
    std::uint32_t device_context, std::uint32_t window,
    std::uint32_t mode, std::uint32_t first_pointer,
    std::uint32_t second_pointer) noexcept;
using DrawStateTripletEntry = std::uint32_t(__fastcall*)(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using DrawStateCleanupEntry = std::uint32_t(__fastcall*)(
    void* receiver, void*) noexcept;

struct DrawStateWrapperDependencies {
  DrawState4ArgEntry draw_draw_state_wrapper_dependencies_slot_1;
  DrawState4ArgEntry draw_draw_state_wrapper_dependencies_slot_2;
  DrawState5ArgEntry draw_draw_state_wrapper_dependencies_slot_3;
  DrawStateTripletEntry insert;
  DrawStateCleanupEntry cleanup;
};

DrawStateWrapperDependencies& draw_state_wrapper_dependencies() noexcept;
void reset_draw_state_wrapper_dependencies() noexcept;

// Native function 0x0040E310. Forward two stack arguments to 0x0047128B
// followed by mode one and a null pointer, preserving the callee result.
std::uint32_t __fastcall draw_state_run_slot_1(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040E340. Forward two stack arguments to 0x0047158B
// followed by mode one and a null pointer, preserving the callee result.
std::uint32_t __fastcall draw_state_default_draw_state(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040E370. Forward two stack arguments to 0x00471981
// followed by mode one and two null pointers, preserving the callee result.
std::uint32_t __fastcall draw_state_run_slot_2(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040D910. Split the packed argument into three low bytes
// and forward them to 0x0040D79C with the original thiscall receiver.
std::uint32_t __fastcall insert_triplet(
    void* receiver, void* unused_edx, std::uint32_t packed) noexcept;

// Native function 0x0040E460. Forward receiver + 0x0C to 0x0046E377 and
// preserve the callee result.
std::uint32_t __fastcall cleanup_subobject(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
