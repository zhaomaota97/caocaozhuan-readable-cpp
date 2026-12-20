#pragma once

#include <cstdint>

namespace caocao::native {

using DialogOwnerGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using DialogOwnerGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using DialogOwnerLookupEntry = std::uint32_t (__fastcall*)(
    void* map, void* unused_edx, std::int32_t window,
    std::uint32_t* value) noexcept;
using DialogOwnerFindEntry = void* (__cdecl*)(std::int32_t window) noexcept;

struct DialogOwnerChainDependencies {
  DialogOwnerGetWindowLongEntry get_window_long;
  DialogOwnerGetParentEntry get_parent;
  DialogOwnerLookupEntry lookup_tracker;
  DialogOwnerFindEntry find_owner;
};

DialogOwnerChainDependencies& dialog_owner_chain_dependencies() noexcept;
void reset_dialog_owner_chain_dependencies() noexcept;

// Native function 0x00462904. Resolve a window through the global tracker map
// at 0x004B68CC and force a zero result when the key is absent.
std::uint32_t __cdecl resolve_tracked_dialog_462904(
    std::int32_t window) noexcept;

// Native function 0x0046E7E6. Resolve the tracked object and call virtual slot
// three through its first vtable word. Keep the object only when that call
// returns the exact recovered 0x00486A98 owner-class string pointer.
void* __cdecl find_dialog_owner_46e7e6(std::int32_t window) noexcept;

// Native function 0x0047774E. Walk through 0x40000000-tagged parent windows,
// then return one only when 0x0046E7E6 finds no dialog owner for the terminal
// window. A non-null owner produces zero.
std::uint32_t __cdecl is_not_dialog_owner_47774e(void* window) noexcept;

}  // namespace caocao::native
