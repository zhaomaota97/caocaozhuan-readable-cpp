#pragma once

#include <cstdint>

namespace caocao::native {

using ActionImageStateEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionImageContainerEntry = std::uint32_t (__fastcall*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using ActionImageProbeEntry = std::uint32_t (__fastcall*)(
    void* object) noexcept;
using ActionImageReverseEntry = void (__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept;
using ActionImageCopyEntry = void (__cdecl*)(
    void* destination, const void* source, std::uint32_t size) noexcept;
using ActionImageBitEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;
using ActionImageIconEntry = std::uint8_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t unit_class) noexcept;
using ActionImageResourceEntry = void (__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionImageResourceOpenEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ActionImageResourceDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ActionImageResourceResultEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx) noexcept;

struct ActionImageRefreshDependencies {
  ActionImageStateEntry state;
  ActionImageContainerEntry container_at;
  ActionImageProbeEntry probe;
  ActionImageReverseEntry reverse_rows;
  ActionImageCopyEntry copy;
  ActionImageBitEntry clear_bits;
  ActionImageBitEntry set_bits;
  ActionImageIconEntry record_icon;
  ActionImageResourceEntry reset_resource;
  ActionImageResourceOpenEntry open_resource;
  ActionImageResourceDecodeEntry decode_resource;
  ActionImageResourceResultEntry close_resource;
  ActionImageResourceResultEntry destroy_resource;
  const char* movement_resource;
};

ActionImageRefreshDependencies& action_image_refresh_dependencies() noexcept;
void reset_action_image_refresh_dependencies() noexcept;

// Native function 0x0043FD34. If requested state differs from unit flag bit
// eight, reverse the 48x96 and 48x48 atlas regions into the fixed scratch
// surface, copy their 0x1200/0x900 byte images, then set or clear the flag.
void __fastcall refresh_action_image_43fd34(
    void* object, void* unused_edx, std::uint32_t requested_state) noexcept;

// Native function 0x0043FE2C. Resolve the selected UNIT_MOV.E5 icon, decode it
// into the fixed movement container, copy the unit-class image, preserve and
// clear flag bit eight, delegate to the image refresh, then destroy the resource.
void __fastcall prepare_action_movement_image_43fe2c(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
