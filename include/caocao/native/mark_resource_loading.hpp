#pragma once

#include <cstdint>

namespace caocao::native {

using MarkResourceInitializeEntry = void* (__fastcall*)(
    std::uint32_t* record, void* unused_edx) noexcept;
using MarkResourceOpenEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* record, void* unused_edx, const char* path,
    std::uint16_t mode) noexcept;
using MarkResourceProbeEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx) noexcept;
using MarkResourceReadEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* record, void* unused_edx, std::uint32_t offset,
    void* output, std::uint32_t byte_count) noexcept;
using MarkResourceCloseEntry =
    std::uint32_t (__fastcall*)(std::uint32_t* record) noexcept;

struct MarkResourceLoadDependencies {
  MarkResourceInitializeEntry initialize_handle;
  MarkResourceOpenEntry open_file;
  MarkResourceProbeEntry probe_container;
  MarkResourceReadEntry read_at;
  MarkResourceCloseEntry close_handle;
  void* container;
  const char* resource_name;
};

MarkResourceLoadDependencies& mark_resource_load_dependencies() noexcept;
void reset_mark_resource_load_dependencies() noexcept;

// Open MARK.E5 for reading, resolve the fixed marker container, and request
// its 0x1C7E0-byte payload at offset zero. Opening, reading, and closing are
// unconditional: every helper result is preserved only as native EAX, while
// cleanup still performs the direct close, file-record close, and runtime
// record close in that order. The final EAX is the last close result.
std::uint32_t __cdecl load_mark_resource() noexcept;

}  // namespace caocao::native
