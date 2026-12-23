#pragma once

#include <cstdint>

namespace caocao::native {

using SceneGroupRecordEntry = const std::uint8_t*(__cdecl*)(
    std::uint8_t id) noexcept;
using SceneGroupRecordOffsetEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SceneGroupTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates) noexcept;
using SceneGroupScreenExtentEntry = std::int32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using SceneGroupAddRecordsEntry = std::uint8_t(__fastcall*)(
    void* scene, void* unused_edx, std::uint8_t count,
    const std::int32_t* positions) noexcept;

struct SceneGroupRecordAdditionDependencies {
  SceneGroupRecordEntry record_for_id;
  SceneGroupRecordOffsetEntry record_offset;
  SceneGroupTileOriginEntry tile_origin;
  SceneGroupScreenExtentEntry screen_width;
  SceneGroupScreenExtentEntry screen_height;
  SceneGroupAddRecordsEntry add_records;
};

const SceneGroupRecordAdditionDependencies&
scene_group_record_addition_dependencies() noexcept;

// Convert up to the low-eight-bit requested count
// of scene object IDs into tile-origin screen positions, offset each pair by
// 0x18, retain only positions inside the original signed screen bounds, and
// append them through the verified scene-record routine. A 0xFF ID terminates
// the scan, and reaching exactly 0x74 total records stops it immediately.
std::uint8_t add_scene_group_records(
    void* scene, std::uint32_t requested, const std::uint8_t* ids,
    const SceneGroupRecordAdditionDependencies& dependencies) noexcept;

// Forward one stack byte to add_scene_group_records and return
// the low byte left in EAX by the append operation.
std::uint8_t add_single_scene_group_record(
    void* scene, std::uint32_t id,
    const SceneGroupRecordAdditionDependencies& dependencies) noexcept;

}  // namespace caocao::native
