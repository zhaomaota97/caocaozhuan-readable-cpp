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
  DrawState4ArgEntry draw_7128b;
  DrawState4ArgEntry draw_7158b;
  DrawState5ArgEntry draw_71981;
  DrawStateTripletEntry insert_40d79c;
  DrawStateCleanupEntry cleanup_46e377;
};

DrawStateWrapperDependencies& draw_state_wrapper_dependencies() noexcept;
void reset_draw_state_wrapper_dependencies() noexcept;

// Native function 0x0040E310. Forward two stack arguments to 0x0047128B
// followed by mode one and a null pointer, preserving the callee result.
std::uint32_t __fastcall draw_state_7128b_40e310(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040E340. Forward two stack arguments to 0x0047158B
// followed by mode one and a null pointer, preserving the callee result.
std::uint32_t __fastcall draw_state_7158b_40e340(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040E370. Forward two stack arguments to 0x00471981
// followed by mode one and two null pointers, preserving the callee result.
std::uint32_t __fastcall draw_state_71981_40e370(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;

// Native function 0x0040D910. Split the packed argument into three low bytes
// and forward them to 0x0040D79C with the original thiscall receiver.
std::uint32_t __fastcall insert_triplet_40d910(
    void* receiver, void* unused_edx, std::uint32_t packed) noexcept;

// Native function 0x0040E460. Forward receiver + 0x0C to 0x0046E377 and
// preserve the callee result.
std::uint32_t __fastcall cleanup_subobject_40e460(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
