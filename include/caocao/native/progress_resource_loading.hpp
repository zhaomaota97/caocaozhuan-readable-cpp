#pragma once

#include <cstdint>

namespace caocao::native {

using ProgressResourceInitEntry = void* (__fastcall*)(void* handle) noexcept;
using ProgressResourceOpenEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ProgressResourceDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index, void* output) noexcept;
using ProgressResourceCloseEntry = std::uint32_t (__fastcall*)(
    void* handle, void* unused_edx) noexcept;

struct ProgressResourceLoadingDependencies {
  ProgressResourceInitEntry init_handle;
  ProgressResourceOpenEntry open_resource;
  ProgressResourceDecodeEntry decode_resource;
  ProgressResourceCloseEntry close_handle;
  ProgressResourceCloseEntry destroy_handle;
};

ProgressResourceLoadingDependencies&
progress_resource_loading_dependencies() noexcept;
void reset_progress_resource_loading_dependencies() noexcept;

// Native function 0x0041B51E. Open the supplied LZSS resource, decode one
// indexed entry into the optional output buffer, close the resource handle and
// destroy its holder. A failed open destroys the holder without closing it; a
// successful open always closes before destruction and reports whether the
// decoded size was nonzero.
std::uint32_t __cdecl load_progress_resource_41b51e(
    const char* path, std::int32_t index, void* output) noexcept;

}  // namespace caocao::native
