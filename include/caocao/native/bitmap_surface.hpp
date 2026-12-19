#pragma once

#include <cstdint>

namespace caocao::native {

using BitmapSurfaceDeleteObjectEntry = std::int32_t (__stdcall*)(void* object) noexcept;
using BitmapSurfaceCreateDibEntry = void* (__stdcall*)(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage) noexcept;
using BitmapSurfaceCreateDisplayDcEntry = void* (__cdecl*)() noexcept;
using BitmapSurfaceDeleteDisplayDcEntry = std::int32_t (__stdcall*)(
    void* device_context) noexcept;
using BitmapSurfaceDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using BitmapSurfaceCreateBitmapEntry = void* (__stdcall*)(
    std::int32_t width, std::int32_t height, std::uint32_t planes,
    std::uint32_t bits_per_pixel, const void* bits) noexcept;
using BitmapSurfaceRebuildEntry = void* (__cdecl*)(void* surface) noexcept;
using BitmapSurfaceInitializeEntry = void* (__cdecl*)(
    void* surface, void* device_context) noexcept;
using BitmapSurfaceMethodEntry = void (__cdecl*)(void* surface) noexcept;
using BitmapSurfaceBitsEntry = void* (__cdecl*)(
    void* surface, std::uint32_t selector) noexcept;
using BitmapSurfaceU32MethodEntry = std::uint32_t (__cdecl*)(
    const void* surface) noexcept;
using BitmapSurfaceSwapU32Entry = std::uint32_t (__cdecl*)(
    std::uint32_t value) noexcept;
using BitmapSurfaceAllocateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t size) noexcept;
using BitmapSurfaceFreeEntry = void (__cdecl*)(std::uint32_t block) noexcept;
using BitmapSurfaceAllocationErrorEntry = void (__cdecl*)(
    const char* message) noexcept;
using BitmapSurfaceMaskEntry = std::int32_t (__cdecl*)(
    void* surface, std::uint32_t flag) noexcept;
using BitmapSurfaceImageListCreateEntry = void* (__stdcall*)(std::int32_t width,
    std::int32_t height, std::uint32_t flags, std::int32_t initial,
    std::int32_t grow) noexcept;
using BitmapSurfaceImageListAddEntry = std::int32_t (__stdcall*)(void* list,
    void* bitmap, void* mask) noexcept;
using BitmapSurfaceImageListDrawEntry = std::int32_t (__stdcall*)(void* list,
    std::int32_t index, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t flags) noexcept;
using BitmapSurfaceImageListDrawExEntry = std::int32_t (__stdcall*)(void* list,
    std::int32_t index, void* device_context, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t background_color,
    std::uint32_t foreground_color, std::uint32_t flags) noexcept;
using BitmapSurfaceImageListDestroyEntry = std::int32_t (__stdcall*)(
    void* list) noexcept;
using BitmapSurfaceFindResourceEntry = void* (__stdcall*)(
    void* module, const char* name, const char* type) noexcept;
using BitmapSurfaceLoadResourceEntry = void* (__stdcall*)(
    void* module, void* resource_info) noexcept;
using BitmapSurfaceLockResourceEntry = void* (__stdcall*)(
    void* resource_data) noexcept;
using BitmapSurfaceCreateHalftonePaletteEntry = void* (__stdcall*)(
    void* device_context) noexcept;
using BitmapSurfaceCreatePaletteEntry = void* (__stdcall*)(
    const void* palette) noexcept;
using BitmapSurfaceSelectPaletteEntry = void* (__stdcall*)(
    void* device_context, void* palette, std::int32_t background) noexcept;
using BitmapSurfaceRealizePaletteEntry = std::uint32_t (__stdcall*)(
    void* device_context) noexcept;
using BitmapSurfaceSetStretchBltModeEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t mode) noexcept;
using BitmapSurfaceStretchDibBitsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, std::int32_t source_x,
    std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, const void* bits, const void* bitmap_info,
    std::uint32_t usage, std::uint32_t raster_operation) noexcept;
using BitmapSurfaceCreateCompatibleDcEntry = void* (__stdcall*)(
    void* device_context) noexcept;
using BitmapSurfaceSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using BitmapSurfaceStretchBltEntry = std::int32_t (__stdcall*)(
    void* destination_dc, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, void* source_dc, std::int32_t source_x,
    std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, std::uint32_t raster_operation) noexcept;
using BitmapSurfaceReadPaletteEntry = void (__cdecl*)(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept;

struct BitmapSurfaceDependencies {
  BitmapSurfaceDeleteObjectEntry delete_object;
  BitmapSurfaceCreateDibEntry create_dib_bitmap;
  BitmapSurfaceCreateDisplayDcEntry create_display_dc;
  BitmapSurfaceDeleteDisplayDcEntry delete_display_dc;
  BitmapSurfaceDeviceCapsEntry get_device_caps;
  BitmapSurfaceCreateBitmapEntry create_bitmap;
  BitmapSurfaceRebuildEntry rebuild_surface_409b6d;
  BitmapSurfaceInitializeEntry initialize_surface_409b08;
  BitmapSurfaceBitsEntry prepare_surface_bits_40a4a2;
  BitmapSurfaceMethodEntry release_surface_scratch_40a4f0;
  BitmapSurfaceRebuildEntry materialize_surface_bits_40a363;
  BitmapSurfaceU32MethodEntry nested_word_is_positive_40a778;
  BitmapSurfaceU32MethodEntry surface_height_409c11;
  BitmapSurfaceU32MethodEntry surface_width_409bf2;
  BitmapSurfaceU32MethodEntry surface_allocation_size_409c47;
  BitmapSurfaceSwapU32Entry swap_heap_retry_480ff0;
  BitmapSurfaceAllocateEntry allocate_heap_block_480fe0;
  BitmapSurfaceFreeEntry free_heap_block_481020;
  BitmapSurfaceAllocationErrorEntry allocation_error_474bd7;
  BitmapSurfaceRebuildEntry refresh_surface_bitmap_40a51c_method;
  BitmapSurfaceMaskEntry initialize_surface_mask_40a58a;
  BitmapSurfaceImageListCreateEntry create_image_list;
  BitmapSurfaceImageListAddEntry add_image_list;
  BitmapSurfaceImageListDrawEntry draw_image_list;
  BitmapSurfaceImageListDrawExEntry draw_image_list_ex;
  BitmapSurfaceImageListDestroyEntry destroy_image_list;
  BitmapSurfaceFindResourceEntry find_resource;
  BitmapSurfaceLoadResourceEntry load_resource;
  BitmapSurfaceLockResourceEntry lock_resource;
  BitmapSurfaceCreateHalftonePaletteEntry create_halftone_palette;
  BitmapSurfaceCreatePaletteEntry create_palette;
  BitmapSurfaceSelectPaletteEntry select_palette;
  BitmapSurfaceRealizePaletteEntry realize_palette;
  BitmapSurfaceSetStretchBltModeEntry set_stretch_blt_mode;
  BitmapSurfaceStretchDibBitsEntry stretch_dib_bits;
  BitmapSurfaceCreateCompatibleDcEntry create_compatible_dc;
  BitmapSurfaceSelectObjectEntry select_object;
  BitmapSurfaceStretchBltEntry stretch_blt;
  BitmapSurfaceReadPaletteEntry read_palette_rgb_47e9f1;
};

BitmapSurfaceDependencies& bitmap_surface_dependencies() noexcept;
void reset_bitmap_surface_dependencies() noexcept;

// Native function 0x004096A0. Query the 12th device capability, creating and
// deleting a DISPLAY DC only when the caller supplied no device context.
std::int32_t display_bit_depth_4096a0(void* device_context) noexcept;

// Native function 0x00409EEC. Return the default palette entry count for the
// four native DIB depths or the header's explicit color count, preserving the
// high 16 bits of the native surface pointer when the low word is substituted.
std::uint32_t surface_palette_entry_count_409eec(
    const void* surface) noexcept;

// Native function 0x00409D6E. Create a halftone palette when the surface has
// no explicit palette entries, otherwise allocate a LOGPALETTE descriptor with
// the heap retry flag temporarily cleared, convert the native BGRX entries,
// create the palette, free the descriptor and store the resulting handle.
std::int32_t create_surface_palette_409d6e(
    void* surface, void* device_context) noexcept;

// Native function 0x00409F80. For an eight-bit-or-lower device, create a
// missing surface palette, select it into the DC without forcing background
// realization, and return the native RealizePalette count.
std::uint32_t select_surface_palette_409f80(
    void* surface, void* device_context) noexcept;

// Native function 0x00409FE8. Resolve negative destination dimensions from the
// surface geometry, select its palette, set native mode 3 and stretch the DIB
// from source origin zero with the fixed 0x00CC0020 raster operation.
std::int32_t stretch_surface_dibits_409fe8(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept;

// Native function 0x0040A095. Repair a missing bitmap, resolve negative
// destination dimensions, then stretch the compatible-DC bitmap into the
// destination with mode 3 and the fixed 0x00CC0020 raster operation.
std::int32_t stretch_surface_bitmap_40a095(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept;

// Native function 0x0040A154. Reject a missing surface header, compare the
// full display depth with the header's 16-bit depth, and dispatch to the bitmap
// or DIB stretch path.
std::int32_t render_surface_40a154(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept;

// Native function 0x0040A28B. Create a one-image list at the surface geometry,
// repair a missing bitmap or mask, add both handles, draw item zero with the
// native colors and flags, destroy the list, and return success.
std::int32_t render_surface_image_list_ex_40a28b(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::uint32_t foreground_color,
    std::uint32_t background_color, std::uint32_t draw_flags,
    std::uint8_t mask_flag) noexcept;

// Native function 0x0040971D. Destroy the prior surface, load resource type 2
// from the low 16 bits of the requested identifier, store the locked bytes at
// offsets 0 and 4, then advance the bit pointer by the fixed header and palette
// size selected by the loaded bitmap format.
bool load_bitmap_resource_40971d(
    void* surface, void* module, std::uint32_t resource_id) noexcept;

// Native function 0x00409B08. Delete any old native bitmap, create a DIB from
// the object's bitmap-info-header and bits, store it at offset 0x10 and return
// that handle. Null metadata or bits return null without changing the object.
void* initialize_surface_bitmap_409b08(
    void* surface, void* device_context) noexcept;

// Native functions 0x00409B6D and its 0x0040A4A2/0x0040A4F0 helpers. The
// rebuild deletes the current bitmap, materializes a scratch copy when the
// DIB height is positive, creates a native bitmap with the recovered row order,
// releases the scratch copy and returns the stored handle.
void* rebuild_surface_bitmap_409b6d(void* surface) noexcept;
void* prepare_surface_bits_40a4a2(
    void* surface, std::uint32_t selector) noexcept;
void release_surface_scratch_40a4f0(void* surface) noexcept;

// Native function 0x0040A363. Allocate the recovered DIB scratch size with
// heap retry suspended, restore the previous retry flag and copy source rows in
// reverse order to the native output stride.
void* materialize_surface_bits_40a363(void* surface) noexcept;

// Native function 0x00409CAA. Release both owner fields only when the native
// initialization marker is nonzero, clear every owned field, release scratch,
// then delete the three GDI handles in object order.
void destroy_surface_409caa(void* surface) noexcept;

// Native function 0x0040A79D. Compare the object's 72 cached three-byte
// resource descriptors with entries 0xAE through 0xF5 and stop at the first
// differing descriptor. Return one for a difference and zero when all match.
std::int32_t __fastcall surface_resource_triplets_differ_40a79d(
    const void* object) noexcept;

// Native function 0x004306AA. Recolour an indexed bitmap through the fixed
// palette and 16x16x16 reverse lookup, clamping each blended channel to a
// four-bit value and honouring the transparent palette index and mode.
void shade_palette_bitmap_4306aa(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t blue,
    std::uint8_t green, std::uint8_t red, std::uint8_t transparent,
    std::int32_t mode) noexcept;

// Native function 0x0043087A. Replace each nonzero palette index with the
// reverse-palette entry for its byte-wrapped average RGB component.
void grayscale_palette_bitmap_43087a(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height) noexcept;

// Native function 0x00430948. Fill one parity of a row-major indexed bitmap,
// preserving zero source pixels when requested unless the clear mode is active.
void checkerboard_fill_bitmap_430948(std::uint8_t* pixels,
    std::uint32_t width, std::uint32_t height, std::int32_t clear,
    std::uint8_t fill) noexcept;

// Native function 0x00430A76. Magnify every source palette index into a 2x2
// block, fuse neighbouring edges, then fill the exposed corners of transparent
// source cells from their occupied diagonal neighbours.
void magnify_blend_palette_bitmap_430a76(const std::uint8_t* pixels,
    std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept;

// Native function 0x004303C0. Add a common tint to every RGB palette channel,
// saturating each component at the native four-bit limit.
void add_tint_palette_bitmap_4303c0(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t tint) noexcept;

// Native function 0x0043053E. Apply asymmetric per-channel exposure to each
// nonzero palette index, subtracting below eight and adding from eight upward.
void adjust_palette_bitmap_43053e(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t blue,
    std::uint8_t green, std::uint8_t red) noexcept;

// Native function 0x0040AA39. Normalize the requested colour, then either
// proportionally scale every palette entry of an initialized surface or use the
// low-depth bitmap shader when palette entry 0x12 exceeds 0x0E.
std::int32_t __fastcall shade_surface_palette_40aa39(
    void* surface, std::uint32_t color, std::int32_t mode) noexcept;

// Native function 0x0040A1C2. Create a one-image list at the surface width and
// height, repair a missing bitmap or mask through the native initialization
// methods, then add, draw and destroy the image list without leaking on the
// successful path.
std::int32_t render_surface_image_list_40a1c2(void* surface,
    void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) noexcept;

// Native function 0x0040A58A. Build an eight-bit transparency mask by packing
// source-pixel matches from low to high bits and from the first to the last
// source row, then create and store the one-bit bitmap.
std::int32_t initialize_surface_mask_40a58a(
    void* surface, std::uint32_t mask_value) noexcept;

// Native function 0x0040A51C. Rebuild the native bitmap in a temporary DISPLAY
// DC and choose the creation path from the current color depth, then return the
// handle stored at object offset 0x10.
void* refresh_surface_bitmap_40a51c(void* surface) noexcept;

// Native function 0x004099F5. Release the current surface bits, allocate the
// native bitmap-info allocation size with heap retry suspended, and copy each
// source row using the native signed four-byte row padding rule.
void* populate_surface_bits_4099f5(
    void* surface, const void* source) noexcept;

// Native function 0x0040995F. Update an initialized eight-bit surface's DIB
// width, inverted height and data size, then repopulate it from the source.
// Clear those three geometry fields when the bitmap allocation still fails.
std::int32_t resize_raw_surface_40995f(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept;

// Native function 0x0040979D. Destroy the existing surface, allocate the fixed
// 0x428-byte eight-bit bitmap-info block with retry suspended, initialize its
// header and 256-entry palette, then copy the source rows through 0x004099F5.
std::int32_t initialize_raw_surface_40979d(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept;

}  // namespace caocao::native
