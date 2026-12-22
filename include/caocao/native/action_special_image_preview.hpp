#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSpecialIconEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t selector) noexcept;
using ActionSpecialStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionSpecialLookupEntry = std::uint32_t(__fastcall*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using ActionSpecialResourceConstructEntry = void*(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionSpecialResourceOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ActionSpecialResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ActionSpecialResourceResultEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionSpecialReverseEntry = void(__cdecl*)(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept;
using ActionSpecialCopyEntry = void(__cdecl*)(
    void* destination, const void* source, std::uint32_t size) noexcept;

struct ActionSpecialImagePreviewDependencies {
  ActionSpecialIconEntry action_icon_action_attack_image_preview_dependencies;
  ActionSpecialStateEntry state_evaluate_unit_relative_direction;
  ActionSpecialLookupEntry lookup_container_render_map_region;
  ActionSpecialResourceConstructEntry construct_resource;
  ActionSpecialResourceOpenEntry open_resource;
  ActionSpecialResourceDecodeEntry decode_resource_initialize_status_record_slot;
  ActionSpecialResourceResultEntry close_resource;
  ActionSpecialReverseEntry reverse_rows_render_unit_image;
  ActionSpecialCopyEntry copy_preview_action_special_image;
  ActionSpecialResourceResultEntry destroy_resource;
  const char* unit_special_path;
};

ActionSpecialImagePreviewDependencies&
action_special_image_preview_dependencies() noexcept;
void reset_action_special_image_preview_dependencies() noexcept;

// Native function 0x00403D85. Decode the selected UNIT_SPC.E5 icon and choose
// the normal or highlighted 0x900-byte image together with its X/Y offset.
void __fastcall preview_action_special_image(
    void* receiver, void* unused_edx, std::uint32_t selected_index) noexcept;

}  // namespace caocao::native
