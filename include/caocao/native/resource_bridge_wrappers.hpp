#pragma once

#include <cstdint>

namespace caocao::native {

using ResourceBridgeQueryEntry = std::uint32_t(__cdecl*)(
    std::uint32_t identifier) noexcept;
using ResourceBridgeApplyEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t value,
    std::uint32_t mode) noexcept;
using ResourceBridgeConstructorEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
using ResourceBridgeIconConstructorEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const char* first,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
using ResourceBridgePathEntry = char*(__cdecl*)(const char* resource_name);
using ResourceBridgeLoadEntry = std::uint32_t(__stdcall*)(
    const char* path) noexcept;
using ResourceBridgeFreeEntry = std::int32_t(__stdcall*)(
    std::uint32_t module) noexcept;

struct ResourceBridgeDependencies {
  ResourceBridgeQueryEntry query_resource_bridge_dependencies;
  ResourceBridgeApplyEntry apply;
  ResourceBridgeConstructorEntry construct_resource_bridge_dependencies_slot_1;
  ResourceBridgeIconConstructorEntry construct_resource_bridge_dependencies_slot_2;
  ResourceBridgeConstructorEntry construct_resource_bridge_dependencies_slot_3;
  ResourceBridgePathEntry build_library_path;
  ResourceBridgeLoadEntry load_library;
  ResourceBridgeFreeEntry free_library;
};

ResourceBridgeDependencies& resource_bridge_dependencies() noexcept;
void reset_resource_bridge_dependencies() noexcept;

// Native function 0x0040B088. Read the signed dword at the receiver, query
// resource 0x6B and apply its low byte when that dword is below five.
std::uint32_t __fastcall initialize_resource_state(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0040B127. Forward the receiver and five stack arguments to
// 0x0040B19E, then return the original receiver.
std::uint32_t __fastcall construct_resource_bridge(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;

// Native function 0x0040B153. Forward the receiver and five stack arguments to
// 0x0040B338, then return the original receiver.
std::uint32_t __fastcall construct_icon_bridge(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;

// Native function 0x0040B338. Build the current-directory path from the
// resource-name argument, load that library, construct the icon list through
// 0x0040B19E with the fixed tail argument 100, write the returned list into the
// receiver, free the library and return the stored list. The fifth stack
// argument participates in the native ret 0x14 cleanup but is otherwise unused.
std::uint32_t __fastcall construct_icon_resource(
    void* receiver, void* unused_edx, const char* resource_name,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;

// Native function 0x0040B5D1. Construct the fixed MGC icon resource.
std::uint32_t __cdecl initialize_mgc_icon() noexcept;

// Native function 0x0040B61D. Construct the fixed MGC sub-icon resource.
std::uint32_t __cdecl initialize_mgc_subicon() noexcept;

// Native function 0x0040B669. Construct the fixed item-icon resource.
std::uint32_t __cdecl initialize_item_icon() noexcept;

// Native function 0x0040B6B5. Construct the fixed item sub-icon resource.
std::uint32_t __cdecl initialize_item_subicon() noexcept;

// Native function 0x0040B701. Construct the fixed command-icon resource.
std::uint32_t __cdecl initialize_command_icon() noexcept;

}  // namespace caocao::native
