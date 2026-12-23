#pragma once

#include <cstdint>

namespace caocao::native {

using HexMapResourceConstructEntry = void*(__fastcall*)(void*, void*) noexcept;
using HexMapResourceOpenEntry = bool(__fastcall*)(
    void*, void*, const char*) noexcept;
using HexMapResourceImageEntry = std::uint32_t(__fastcall*)(
    void*, void*) noexcept;
using HexMapResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::int32_t, void*) noexcept;
using HexMapResourceCloseEntry = std::uint32_t(__fastcall*)(void*) noexcept;
using HexMapResourceContainerEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using HexMapResourceCopyEntry = void(__cdecl*)(
    const void* source, void* destination,
    std::uint32_t size) noexcept;
using HexMapResourceDestroyEntry = void(__fastcall*)(void*) noexcept;

struct HexMapResourceDependencies {
  HexMapResourceConstructEntry construct;
  HexMapResourceOpenEntry open;
  HexMapResourceImageEntry get_image;
  HexMapResourceDecodeEntry decode;
  HexMapResourceCloseEntry close;
  HexMapResourceContainerEntry container;
  HexMapResourceCopyEntry copy;
  HexMapResourceDestroyEntry destroy;
};

HexMapResourceDependencies& hex_map_resource_dependencies() noexcept;
void reset_hex_map_resource_dependencies() noexcept;

// Load the receiver-selected HEXZMAP.E5 entry, derive the map dimensions by
// dividing both header bytes by three, and copy width*height bytes into the
// fixed tile container at offset 0x640. The resource holder is destroyed on
// every completed path after the copy in the original call order.
void __fastcall initialize_hex_map_resource(
    std::uint8_t* state) noexcept;

}  // namespace caocao::native
