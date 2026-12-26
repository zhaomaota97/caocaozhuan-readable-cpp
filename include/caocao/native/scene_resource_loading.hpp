#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

// The native loader constructs a 0x104-byte stack resource record. The LZSS
// window occupies bytes +0x04 through +0x103, so truncating this record to
// 0x100 bytes overwrites four bytes of the caller frame.
using SceneResourceRecord = std::array<std::uint8_t, 0x104>;
static_assert(sizeof(SceneResourceRecord) == 0x104U);

using SceneResourceDestroySceneEntry =
    void(__fastcall*)(void* scene, void* unused_edx) noexcept;
using SceneResourceInitializeRecordEntry =
    void*(__fastcall*)(SceneResourceRecord* resource,
                       void* unused_edx) noexcept;
using SceneResourceOpenEntry = std::uint32_t(__fastcall*)(
    SceneResourceRecord* resource, void* unused_edx,
    const char* path) noexcept;
using SceneResourceDecodeEntry = std::uint32_t(__fastcall*)(
    SceneResourceRecord* resource, void* unused_edx, std::uint32_t index,
    std::uint32_t output) noexcept;
using SceneResourceCloseEntry = std::uint32_t(__fastcall*)(
    SceneResourceRecord* resource, void* unused_edx) noexcept;
using SceneResourceInitializeLayoutEntry = std::uint32_t(__fastcall*)(
    void* scene, void* unused_edx, const void* output) noexcept;
using SceneResourceDestroyRecordEntry = void(__fastcall*)(
    SceneResourceRecord* resource, void* unused_edx) noexcept;

struct SceneResourceLoadDependencies {
  SceneResourceDestroySceneEntry destroy_scene;
  SceneResourceInitializeRecordEntry initialize_record;
  SceneResourceOpenEntry open_resource;
  SceneResourceDecodeEntry decode_resource;
  SceneResourceCloseEntry close_resource;
  SceneResourceInitializeLayoutEntry initialize_layout;
  SceneResourceDestroyRecordEntry destroy_record;
};

// Destroy existing scene members, preserve the
// supplied output/limit fields, decode the selected resource into the output,
// update the native allocation counters with 32-bit wrapping semantics and
// always destroy the temporary resource record on both success and failure.
std::uint32_t load_scene_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit,
    const SceneResourceLoadDependencies& dependencies) noexcept;

}  // namespace caocao::native
