#pragma once

#include <cstdint>

namespace caocao::native {

using DialogIconLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogIconClearEntry = void*(__cdecl*)(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept;
using DialogIconMagnifyEntry = void(__cdecl*)(
    const std::uint8_t* pixels, std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept;
using DialogIconSoundEntry = void(__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using DialogIconFrameEntry = void(__cdecl*)() noexcept;
using DialogIconDrawEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, const void* bitmap,
    std::uint32_t include_backdrop) noexcept;
using DialogIconBlitEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height, const std::uint8_t* pixels,
    void* bitmap_header) noexcept;

struct DialogIconRenderDependencies {
  DialogIconLookupEntry lookup_container;
  DialogIconClearEntry clear_buffer;
  DialogIconMagnifyEntry magnify_bitmap;
  DialogIconSoundEntry play_sound;
  DialogIconFrameEntry retain_frame;
  DialogIconFrameEntry release_frame;
  DialogIconDrawEntry draw_bitmap;
  DialogIconBlitEntry blit_bitmap;
};

DialogIconRenderDependencies& dialog_icon_render_dependencies() noexcept;
void reset_dialog_icon_render_dependencies() noexcept;

// Native function 0x00443D8D. Clear the shared 0x4000-byte icon buffer, retain
// a render frame, draw the supplied overlay state, blit the empty 0x60-by-0x60
// icon at the record position, and release the frame.
void __fastcall draw_empty_dialog_icon(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

// Native function 0x00443CE6. Magnify the selected 0x30-by-0x30 unit icon from
// resource slice 0x4800 into the shared 0x4000-byte buffer, play sound 8 with
// restart 1, then draw the 0x60-by-0x60 icon and release the frame.
void __fastcall draw_dialog_icon_variant_zero(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444243. Use the same unit-icon path as variant zero but
// read the source slice at resource offset 0x5100.
void __fastcall draw_dialog_icon_variant_eleven(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

}  // namespace caocao::native
