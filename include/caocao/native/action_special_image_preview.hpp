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
  ActionSpecialIconEntry action_icon_43fc48;
  ActionSpecialStateEntry state_43e320;
  ActionSpecialLookupEntry lookup_container_47fa40;
  ActionSpecialResourceConstructEntry construct_resource_4032b0;
  ActionSpecialResourceOpenEntry open_resource_41fb35;
  ActionSpecialResourceDecodeEntry decode_resource_41fc89;
  ActionSpecialResourceResultEntry close_resource_4192c5;
  ActionSpecialReverseEntry reverse_rows_41ee53;
  ActionSpecialCopyEntry copy_47fcfd;
  ActionSpecialResourceResultEntry destroy_resource_4032d0;
  const char* unit_special_path;
};

ActionSpecialImagePreviewDependencies&
action_special_image_preview_dependencies() noexcept;
void reset_action_special_image_preview_dependencies() noexcept;

// Native function 0x00403D85. Decode the selected UNIT_SPC.E5 icon and choose
// the normal or highlighted 0x900-byte image together with its X/Y offset.
void __fastcall preview_action_special_image_403d85(
    void* receiver, void* unused_edx, std::uint32_t selected_index) noexcept;

}  // namespace caocao::native
