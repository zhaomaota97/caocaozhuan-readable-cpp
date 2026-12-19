#include <caocao/native/bitmap_surface.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

namespace caocao::native {
namespace {

constexpr char kDisplayDevice[] = "DISPLAY";
constexpr std::size_t kBitmapInfoOffset = 0;
constexpr std::size_t kBitsOffset = 4;
constexpr std::size_t kScratchBitsOffset = 8;
constexpr std::size_t kBitmapHandleOffset = 0x10;

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

void* __stdcall default_create_dib_bitmap(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage) noexcept {
  return ::CreateDIBitmap(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFOHEADER*>(bitmap_info_header), init,
      bits, static_cast<const BITMAPINFO*>(bitmap_info), usage);
}

void* __cdecl default_create_display_dc() noexcept {
  return ::CreateDCA(kDisplayDevice, nullptr, nullptr, nullptr);
}

std::int32_t __stdcall default_delete_display_dc(void* dc) noexcept {
  return ::DeleteDC(static_cast<HDC>(dc));
}

std::int32_t __stdcall default_get_device_caps(
    void* dc, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(dc), index);
}

void* __stdcall default_create_bitmap(
    std::int32_t width, std::int32_t height, std::uint32_t planes,
    std::uint32_t bits_per_pixel, const void* bits) noexcept {
  return ::CreateBitmap(width, height, planes, bits_per_pixel, bits);
}

void* __cdecl default_rebuild_surface_409b6d(void* surface) noexcept {
  return rebuild_surface_bitmap_409b6d(surface);
}

void* __cdecl default_initialize_surface_409b08(
    void* surface, void* device_context) noexcept {
  return initialize_surface_bitmap_409b08(surface, device_context);
}

void* __cdecl default_prepare_surface_bits_40a4a2(
    void* surface, std::uint32_t selector) noexcept {
  return prepare_surface_bits_40a4a2(surface, selector);
}

void __cdecl default_release_surface_scratch_40a4f0(
    void* surface) noexcept {
  release_surface_scratch_40a4f0(surface);
}

void* __cdecl default_materialize_surface_bits_40a363(
    void* surface) noexcept {
  return materialize_surface_bits_40a363(surface);
}

void* __cdecl default_refresh_surface_bitmap_40a51c(
    void* surface) noexcept {
  return refresh_surface_bitmap_40a51c(surface);
}

std::int32_t __cdecl default_initialize_surface_mask_40a58a(
    void* surface, std::uint32_t mask_value) noexcept {
  return initialize_surface_mask_40a58a(surface, mask_value);
}

void* __stdcall default_create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  return ::ImageList_Create(width, height, flags, initial, grow);
}

std::int32_t __stdcall default_add_image_list(
    void* list, void* bitmap, void* mask) noexcept {
  return ::ImageList_Add(static_cast<HIMAGELIST>(list),
      static_cast<HBITMAP>(bitmap), static_cast<HBITMAP>(mask));
}

void __cdecl default_read_palette_rgb_47e9f1(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept {
  read_palette_rgb_47e9f1(first, count, output);
}

std::int32_t __stdcall default_draw_image_list(
    void* list, std::int32_t index, void* device_context, std::int32_t x,
    std::int32_t y, std::uint32_t flags) noexcept {
  return get_image_list_draw_entry()(list, index, device_context, x, y, flags);
}

std::int32_t __stdcall default_draw_image_list_ex(
    void* list, std::int32_t index, void* device_context, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t background_color, std::uint32_t foreground_color,
    std::uint32_t flags) noexcept {
  return ::ImageList_DrawEx(static_cast<HIMAGELIST>(list), index,
      static_cast<HDC>(device_context), x, y, width, height,
      static_cast<COLORREF>(background_color),
      static_cast<COLORREF>(foreground_color), flags);
}

std::int32_t __stdcall default_destroy_image_list(void* list) noexcept {
  return get_image_list_destroy_entry()(list);
}

void* __stdcall default_find_resource(
    void* module, const char* name, const char* type) noexcept {
  return ::FindResourceA(static_cast<HMODULE>(module), name, type);
}

void* __stdcall default_load_resource(
    void* module, void* resource_info) noexcept {
  return ::LoadResource(
      static_cast<HMODULE>(module), static_cast<HRSRC>(resource_info));
}

void* __stdcall default_lock_resource(void* resource_data) noexcept {
  return ::LockResource(static_cast<HGLOBAL>(resource_data));
}

void* __stdcall default_create_halftone_palette(
    void* device_context) noexcept {
  return ::CreateHalftonePalette(static_cast<HDC>(device_context));
}

void* __stdcall default_create_palette(const void* palette) noexcept {
  return ::CreatePalette(static_cast<const LOGPALETTE*>(palette));
}

void* __stdcall default_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  return ::SelectPalette(static_cast<HDC>(device_context),
      static_cast<HPALETTE>(palette), background);
}

std::uint32_t __stdcall default_realize_palette(
    void* device_context) noexcept {
  return ::RealizePalette(static_cast<HDC>(device_context));
}

std::int32_t __stdcall default_set_stretch_blt_mode(
    void* device_context, std::int32_t mode) noexcept {
  return ::SetStretchBltMode(static_cast<HDC>(device_context), mode);
}

std::int32_t __stdcall default_stretch_dib_bits(
    void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, std::int32_t source_x,
    std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, const void* bits, const void* bitmap_info,
    std::uint32_t usage, std::uint32_t raster_operation) noexcept {
  return ::StretchDIBits(static_cast<HDC>(device_context), destination_x,
      destination_y, destination_width, destination_height, source_x,
      source_y, source_width, source_height, bits,
      static_cast<const BITMAPINFO*>(bitmap_info), usage, raster_operation);
}

void* __stdcall default_create_compatible_dc(void* device_context) noexcept {
  return ::CreateCompatibleDC(static_cast<HDC>(device_context));
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(
      static_cast<HDC>(device_context), static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall default_stretch_blt(
    void* destination_dc, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, void* source_dc,
    std::int32_t source_x, std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, std::uint32_t raster_operation) noexcept {
  return ::StretchBlt(static_cast<HDC>(destination_dc), destination_x,
      destination_y, destination_width, destination_height,
      static_cast<HDC>(source_dc), source_x, source_y, source_width,
      source_height, raster_operation);
}

std::uint32_t __cdecl default_nested_word_is_positive_40a778(
    const void* surface) noexcept {
  return nested_word_is_positive_40a778(surface);
}

std::uint32_t __cdecl default_surface_height_409c11(
    const void* surface) noexcept {
  return nested_signed_absolute_409c11(surface);
}

std::uint32_t __cdecl default_surface_width_409bf2(
    const void* surface) noexcept {
  return nested_word_value_409bf2(surface);
}

std::uint32_t __cdecl default_surface_allocation_size_409c47(
    const void* surface) noexcept {
  return nested_allocation_size_409c47(surface);
}

std::uint32_t __cdecl default_swap_heap_retry_480ff0(
    std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag_480ff0(value);
}

std::uint32_t __cdecl default_allocate_heap_block_480fe0(
    std::uint32_t size) noexcept {
  return allocate_heap_block_480fe0(size);
}

void __cdecl default_free_heap_block_481020(std::uint32_t block) noexcept {
  free_heap_block_481020(block);
}

void __cdecl default_allocation_error_474bd7(const char*) noexcept {
}

BitmapSurfaceDependencies dependencies{
    &default_delete_object,
    &default_create_dib_bitmap,
    &default_create_display_dc,
    &default_delete_display_dc,
    &default_get_device_caps,
    &default_create_bitmap,
    &default_rebuild_surface_409b6d,
    &default_initialize_surface_409b08,
    &default_prepare_surface_bits_40a4a2,
    &default_release_surface_scratch_40a4f0,
    &default_materialize_surface_bits_40a363,
    &default_nested_word_is_positive_40a778,
    &default_surface_height_409c11,
    &default_surface_width_409bf2,
    &default_surface_allocation_size_409c47,
    &default_swap_heap_retry_480ff0,
    &default_allocate_heap_block_480fe0,
    &default_free_heap_block_481020,
    &default_allocation_error_474bd7,
    &default_refresh_surface_bitmap_40a51c,
    &default_initialize_surface_mask_40a58a,
    &default_create_image_list,
    &default_add_image_list,
    &default_draw_image_list,
    &default_draw_image_list_ex,
    &default_destroy_image_list,
    &default_find_resource,
    &default_load_resource,
    &default_lock_resource,
    &default_create_halftone_palette,
    &default_create_palette,
    &default_select_palette,
    &default_realize_palette,
    &default_set_stretch_blt_mode,
    &default_stretch_dib_bits,
    &default_create_compatible_dc,
    &default_select_object,
    &default_stretch_blt,
    &default_read_palette_rgb_47e9f1,
};

void* load_pointer(const void* address) noexcept {
  void* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_pointer(void* address, void* value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint8_t* byte_offset(void* surface, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(surface) + offset;
}

std::uint16_t load_u16(const void* address) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

}  // namespace

BitmapSurfaceDependencies& bitmap_surface_dependencies() noexcept {
  return dependencies;
}

void reset_bitmap_surface_dependencies() noexcept {
  dependencies = {
      &default_delete_object,
      &default_create_dib_bitmap,
      &default_create_display_dc,
      &default_delete_display_dc,
      &default_get_device_caps,
      &default_create_bitmap,
      &default_rebuild_surface_409b6d,
      &default_initialize_surface_409b08,
      &default_prepare_surface_bits_40a4a2,
      &default_release_surface_scratch_40a4f0,
      &default_materialize_surface_bits_40a363,
      &default_nested_word_is_positive_40a778,
      &default_surface_height_409c11,
      &default_surface_width_409bf2,
      &default_surface_allocation_size_409c47,
      &default_swap_heap_retry_480ff0,
      &default_allocate_heap_block_480fe0,
      &default_free_heap_block_481020,
      &default_allocation_error_474bd7,
      &default_refresh_surface_bitmap_40a51c,
      &default_initialize_surface_mask_40a58a,
      &default_create_image_list,
      &default_add_image_list,
      &default_draw_image_list,
      &default_draw_image_list_ex,
      &default_destroy_image_list,
      &default_find_resource,
      &default_load_resource,
      &default_lock_resource,
      &default_create_halftone_palette,
      &default_create_palette,
      &default_select_palette,
      &default_realize_palette,
      &default_set_stretch_blt_mode,
      &default_stretch_dib_bits,
      &default_create_compatible_dc,
      &default_select_object,
      &default_stretch_blt,
      &default_read_palette_rgb_47e9f1,
  };
}

std::int32_t __fastcall surface_resource_triplets_differ_40a79d(
    const void* object) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(object);
  for (std::uint32_t index = 0; index <= 0x47U; ++index) {
    std::uint8_t runtime_triplet[3]{};
    dependencies.read_palette_rgb_47e9f1(
        static_cast<std::int32_t>(index + 0xAEU), 1, runtime_triplet);
    const std::size_t offset = 0x34U + index * 3U;
    if (bytes[offset] != runtime_triplet[0] ||
        bytes[offset + 1U] != runtime_triplet[1] ||
        bytes[offset + 2U] != runtime_triplet[2]) {
      return 1;
    }
  }
  return 0;
}

void shade_palette_bitmap_4306aa(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t blue,
    std::uint8_t green, std::uint8_t red, std::uint8_t transparent,
    std::int32_t mode) noexcept {
  auto& state = palette_blend_state();
  const auto* palette = state.palette_497770.data();
  const std::array<std::uint8_t, 3> target{red, blue, green};
  const std::uint32_t count = static_cast<std::uint32_t>(width) *
                              static_cast<std::uint32_t>(height);
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto pixel = pixels[index];
    if (pixel == 0U) continue;
    if (mode != 0 && pixel == transparent) {
      pixels[index] = 0;
      continue;
    }

    const std::size_t pixel_offset = static_cast<std::size_t>(pixel) * 3U;
    const std::uint32_t source_sum =
        static_cast<std::uint32_t>(palette[pixel_offset]) +
        palette[pixel_offset + 1U] + palette[pixel_offset + 2U];
    std::uint32_t target_sum = 0;
    if (transparent == 0U) {
      target_sum = static_cast<std::uint32_t>(red) + blue + green;
    } else {
      const std::size_t offset = static_cast<std::size_t>(transparent) * 3U;
      target_sum = (static_cast<std::uint32_t>(palette[offset]) +
                    palette[offset + 1U] + palette[offset + 2U]) * 0x10U;
    }
    if (target_sum == 0U) target_sum = 1U;

    std::array<std::uint8_t, 3> channels{};
    for (std::size_t channel = 0; channel < channels.size(); ++channel) {
      const auto value = static_cast<std::uint8_t>(::MulDiv(
          static_cast<std::int32_t>(source_sum),
          static_cast<std::int32_t>(target[channel]),
          static_cast<std::int32_t>(target_sum)));
      channels[channel] = value > 0x0fU ? 0x0fU : value;
    }
    const std::uint32_t lookup_index =
        static_cast<std::uint32_t>(channels[0]) * 0x100U +
        static_cast<std::uint32_t>(channels[1]) * 0x10U + channels[2];
    pixels[index] = state.lookup_4b1b28[lookup_index & 0xfffU];
  }
}

void grayscale_palette_bitmap_43087a(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height) noexcept {
  auto& state = palette_blend_state();
  const auto* palette = state.palette_497770.data();
  const std::uint32_t count = static_cast<std::uint32_t>(width) *
                              static_cast<std::uint32_t>(height);
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto pixel = pixels[index];
    if (pixel == 0U) continue;
    const std::size_t offset = static_cast<std::size_t>(pixel) * 3U;
    const auto sum = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(palette[offset]) + palette[offset + 1U] +
        palette[offset + 2U]);
    const std::uint32_t average = static_cast<std::uint32_t>(sum) / 3U;
    const std::uint32_t lookup_index =
        average + average * 0x10U + average * 0x100U;
    pixels[index] = state.lookup_4b1b28[lookup_index];
  }
}

void checkerboard_fill_bitmap_430948(std::uint8_t* pixels,
    std::uint32_t width, std::uint32_t height, std::int32_t clear,
    std::uint8_t fill) noexcept {
  for (std::uint32_t y = 0; y < height; ++y) {
    for (std::uint32_t x = 0; x < width; ++x) {
      if ((x & 1U) != (y & 1U)) continue;
      const std::uint32_t index = y * width + x;
      pixels[index] = clear != 0 ? 0U : (pixels[index] != 0U ? fill : 0U);
    }
  }
}

std::uint8_t average_palette_indexes_430a76(
    std::uint8_t left, std::uint8_t right) noexcept {
  const auto& state = palette_blend_state();
  std::array<std::uint8_t, 3> channels{};
  for (std::size_t channel = 0; channel < channels.size(); ++channel) {
    const auto value =
        (static_cast<std::uint32_t>(
             state.palette_497770[static_cast<std::size_t>(left) * 3U +
                                  channel]) +
         state.palette_497770[static_cast<std::size_t>(right) * 3U +
                             channel]) /
        2U;
    channels[channel] = static_cast<std::uint8_t>(
        value > 0x0fU ? 0x0fU : value);
  }
  const std::uint32_t lookup_index =
      static_cast<std::uint32_t>(channels[0]) * 0x100U +
      static_cast<std::uint32_t>(channels[1]) * 0x10U + channels[2];
  return state.lookup_4b1b28[lookup_index];
}

void magnify_blend_palette_bitmap_430a76(const std::uint8_t* pixels,
    std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept {
  const std::uint32_t output_stride = width * 4U;
  for (std::uint32_t y = 0; y < height; ++y) {
    for (std::uint32_t x = 0; x < width; ++x) {
      const std::uint32_t source_index = y * width + x;
      const std::uint32_t top_left = y * output_stride + x * 2U;
      const std::uint32_t top_right = top_left + 1U;
      const std::uint32_t bottom_left =
          y * output_stride + width * 2U + x * 2U;
      const std::uint32_t bottom_right = bottom_left + 1U;

      output[bottom_right] = pixels[source_index];
      output[bottom_left] = output[bottom_right];
      output[top_right] = output[bottom_left];
      output[top_left] = output[top_right];

      if (x + 1U < width && pixels[source_index] != 0U &&
          pixels[source_index + 1U] != 0U) {
        output[bottom_right] = average_palette_indexes_430a76(
            pixels[source_index], pixels[source_index + 1U]);
        output[top_right] = output[bottom_right];
      }
      if (y + 1U < height && pixels[source_index] != 0U &&
          pixels[source_index + width] != 0U) {
        output[bottom_left] = average_palette_indexes_430a76(
            pixels[source_index], pixels[source_index + width]);
      }
      if (output[top_left] != output[top_right] ||
          output[top_left] != output[bottom_left]) {
        output[bottom_right] = average_palette_indexes_430a76(
            output[top_right], output[bottom_left]);
        if (y + 1U < height && x + 1U < width &&
            pixels[source_index + width + 1U] != 0U) {
          output[bottom_right] = average_palette_indexes_430a76(
              pixels[source_index + width + 1U], output[bottom_right]);
        }
      }
    }
  }

  for (std::uint32_t y = 0; y < height; ++y) {
    for (std::uint32_t x = 0; x < width; ++x) {
      const std::uint32_t source_index = y * width + x;
      if (pixels[source_index] != 0U) continue;
      const std::uint32_t top_left = y * output_stride + x * 2U;
      const std::uint32_t top_right = top_left + 1U;
      const std::uint32_t bottom_left =
          y * output_stride + width * 2U + x * 2U;
      const std::uint32_t bottom_right = bottom_left + 1U;

      if (x != 0U && pixels[source_index - 1U] != 0U) {
        if (y != 0U && pixels[source_index - width] != 0U) {
          output[top_left] = average_palette_indexes_430a76(
              pixels[source_index - width], pixels[source_index - 1U]);
        }
        if (y + 1U < height && pixels[source_index + width] != 0U) {
          output[bottom_left] = average_palette_indexes_430a76(
              pixels[source_index + width], pixels[source_index - 1U]);
        }
      }
      if (x + 1U < width && pixels[source_index + 1U] != 0U) {
        if (y != 0U && pixels[source_index - width] != 0U) {
          output[top_right] = average_palette_indexes_430a76(
              pixels[source_index - width], pixels[source_index + 1U]);
        }
        if (y + 1U < height && pixels[source_index + width] != 0U) {
          output[bottom_right] = average_palette_indexes_430a76(
              pixels[source_index + width], pixels[source_index + 1U]);
        }
      }
    }
  }
}

void add_tint_palette_bitmap_4303c0(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t tint) noexcept {
  auto& state = palette_blend_state();
  const auto* palette = state.palette_497770.data();
  const std::uint32_t count = static_cast<std::uint32_t>(width) *
                              static_cast<std::uint32_t>(height);
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto pixel = pixels[index];
    if (pixel == 0U) continue;
    const std::size_t offset = static_cast<std::size_t>(pixel) * 3U;
    std::array<std::uint8_t, 3> channels{};
    for (std::size_t channel = 0; channel < channels.size(); ++channel) {
      channels[channel] = static_cast<std::uint8_t>(saturating_byte_sum_47fab5(
          palette[offset + channel], tint, 0x0fU));
    }
    const std::uint32_t lookup_index =
        static_cast<std::uint32_t>(channels[0]) * 0x100U +
        static_cast<std::uint32_t>(channels[1]) * 0x10U + channels[2];
    pixels[index] = state.lookup_4b1b28[lookup_index];
  }
}

void adjust_palette_bitmap_43053e(std::uint8_t* pixels,
    std::int32_t width, std::int32_t height, std::uint8_t blue,
    std::uint8_t green, std::uint8_t red) noexcept {
  auto& state = palette_blend_state();
  const auto* palette = state.palette_497770.data();
  const std::array<std::uint8_t, 3> setting{red, blue, green};
  const std::uint32_t count = static_cast<std::uint32_t>(width) *
                              static_cast<std::uint32_t>(height);
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto pixel = pixels[index];
    if (pixel == 0U) continue;
    const std::size_t offset = static_cast<std::size_t>(pixel) * 3U;
    std::array<std::uint8_t, 3> channels{};
    for (std::size_t channel = 0; channel < channels.size(); ++channel) {
      const auto value = setting[channel];
      channels[channel] = value < 8U
                              ? byte_saturating_subtract_47fad0(
                                    palette[offset + channel],
                                    value == 0U ? 0x0fU : (7U - value) * 2U)
                              : static_cast<std::uint8_t>(
                                    saturating_byte_sum_47fab5(
                                        palette[offset + channel],
                                        static_cast<std::uint8_t>(
                                            value * 2U - 0x0eU),
                                        0x0fU));
    }
    const std::uint32_t lookup_index =
        static_cast<std::uint32_t>(channels[0]) * 0x100U +
        static_cast<std::uint32_t>(channels[1]) * 0x10U + channels[2];
    pixels[index] = state.lookup_4b1b28[lookup_index];
  }
}

std::int32_t __fastcall shade_surface_palette_40aa39(
    void* surface, std::uint32_t color, std::int32_t mode) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(surface);
  std::uint8_t highlight[3]{};
  dependencies.read_palette_rgb_47e9f1(0x12, 1, highlight);

  auto blue = static_cast<std::uint8_t>(color);
  auto green = static_cast<std::uint8_t>(color >> 8U);
  auto red = static_cast<std::uint8_t>(color >> 16U);
  if ((color & 0x01000000U) == 0x01000000U) {
    auto& palette = palette_blend_state().palette_497770;
    const std::size_t offset = static_cast<std::size_t>(color & 0xffU) * 3U;
    red = static_cast<std::uint8_t>(palette[offset] << 4U);
    green = static_cast<std::uint8_t>(palette[offset + 1U] << 4U);
    blue = static_cast<std::uint8_t>(palette[offset + 2U] << 4U);
  }

  const auto depth = display_bit_depth_4096a0(nullptr);
  const bool initialized = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(load_pointer(bytes + 0x18U))) != 0U;
  if (depth >= 9 && initialized) {
    const auto bitmap_info = static_cast<std::uint8_t*>(
        load_pointer(bytes + kBitmapInfoOffset));
    const auto* bits = static_cast<std::uint8_t*>(
        load_pointer(bytes + kBitsOffset));
    if (bitmap_info == nullptr || bits == nullptr) return 0;
    auto* palette = bitmap_info + 0x28U;
    const std::uint32_t base = static_cast<std::uint32_t>(palette[0x80U]) +
                               palette[0x81U] + palette[0x82U];
    if (base != 0U) {
      const auto count = surface_palette_entry_count_409eec(surface) & 0xffffU;
      for (std::uint32_t index = 0; index < count; ++index) {
        auto* entry = palette + static_cast<std::size_t>(index) * 4U;
        const std::uint32_t entry_sum = static_cast<std::uint32_t>(entry[0]) +
                                        entry[1] + entry[2];
        const auto scale = [base, entry_sum](std::uint8_t channel) {
          const auto value = static_cast<std::uint32_t>(channel) * entry_sum /
                             base;
          return static_cast<std::uint8_t>(
              value < 0x100U ? value : 0xffU);
        };
        entry[2] = scale(blue);
        entry[1] = scale(green);
        entry[0] = scale(red);
      }
      return 1;
    }
  }

  if (highlight[0] > 0x0eU) {
    shade_palette_bitmap_4306aa(
        static_cast<std::uint8_t*>(load_pointer(bytes + kBitsOffset)), 0x30,
        0x30, blue, green, red, 0x16, mode);
    return 1;
  }
  return 0;
}

std::int32_t display_bit_depth_4096a0(void* device_context) noexcept {
  const bool created = device_context == nullptr;
  if (created) device_context = dependencies.create_display_dc();
  const auto depth = dependencies.get_device_caps(device_context, 12);
  if (created) (void)dependencies.delete_display_dc(device_context);
  return depth;
}

std::uint32_t surface_palette_entry_count_409eec(
    const void* surface) noexcept {
  const auto surface_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(surface));
  const auto high_word = surface_value & 0xffff0000U;
  const void* const bitmap_info =
      load_pointer(static_cast<const std::uint8_t*>(surface) +
                   kBitmapInfoOffset);
  const void* const bits =
      load_pointer(static_cast<const std::uint8_t*>(surface) + kBitsOffset);
  if (bitmap_info == nullptr || bits == nullptr) return high_word;

  const auto* const header =
      static_cast<const std::uint8_t*>(bitmap_info);
  const auto header_word = load_u32(header + 0x20U);
  const auto format = load_u16(header + 0x0eU);
  if (header_word == 0U) {
    if (format == 1U || format == 2U || format == 4U || format == 8U) {
      return 1U << static_cast<unsigned>(format & 0x1fU);
    }
  }
  return high_word | static_cast<std::uint16_t>(header_word);
}

std::int32_t create_surface_palette_409d6e(
    void* surface, void* device_context) noexcept {
  const auto entry_count = static_cast<std::uint16_t>(
      surface_palette_entry_count_409eec(surface));
  if (entry_count != 0U) {
    const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
    const auto allocation_size =
        static_cast<std::uint32_t>(entry_count) * 4U + 4U;
    const auto allocation =
        dependencies.allocate_heap_block_480fe0(allocation_size);
    (void)dependencies.swap_heap_retry_480ff0(previous_retry);
    if (allocation == 0U) return 0;

    auto* const palette = reinterpret_cast<LOGPALETTE*>(
        static_cast<std::uintptr_t>(allocation));
    palette->palVersion = 0x0300U;
    palette->palNumEntries = entry_count;
    const auto* const source = static_cast<const std::uint8_t*>(
        load_pointer(static_cast<const std::uint8_t*>(surface) +
                     kBitmapInfoOffset));
    for (std::uint16_t index = 0; index < entry_count; ++index) {
      const auto* const color = source + 0x28U +
                                static_cast<std::uint32_t>(index) * 4U;
      auto& entry = palette->palPalEntry[index];
      entry.peRed = color[2];
      entry.peGreen = color[1];
      entry.peBlue = color[0];
      entry.peFlags = 0;
    }

    void* const handle = dependencies.create_palette(palette);
    store_pointer(byte_offset(surface, 0x0cU), handle);
    dependencies.free_heap_block_481020(allocation);
    return handle != nullptr ? 1 : 0;
  }

  if (device_context != nullptr) {
    void* const handle = dependencies.create_halftone_palette(device_context);
    store_pointer(byte_offset(surface, 0x0cU), handle);
    return handle != nullptr ? 1 : 0;
  }
  return 0;
}

std::uint32_t select_surface_palette_409f80(
    void* surface, void* device_context) noexcept {
  std::uint32_t realized = 0;
  const auto depth = display_bit_depth_4096a0(device_context);
  if (depth > 8) return realized;

  if (load_pointer(static_cast<const std::uint8_t*>(surface) + 0x0cU) ==
      nullptr) {
    (void)create_surface_palette_409d6e(surface, device_context);
  }
  const auto palette = load_pointer(
      static_cast<const std::uint8_t*>(surface) + 0x0cU);
  if (palette != nullptr) {
    (void)dependencies.select_palette(device_context, palette, 0);
    realized = dependencies.realize_palette(device_context);
  }
  return realized;
}

std::int32_t stretch_surface_dibits_409fe8(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept {
  const auto* const surface_bytes =
      static_cast<const std::uint8_t*>(surface);
  if (load_pointer(surface_bytes + kBitmapInfoOffset) == nullptr ||
      load_pointer(surface_bytes + kBitsOffset) == nullptr) {
    return 0;
  }
  if (destination_width < 0) {
    destination_width = static_cast<std::int32_t>(
        dependencies.surface_width_409bf2(surface));
  }
  if (destination_height < 0) {
    destination_height = static_cast<std::int32_t>(
        dependencies.surface_height_409c11(surface));
  }

  (void)select_surface_palette_409f80(surface, device_context);
  (void)dependencies.set_stretch_blt_mode(device_context, 3);
  const auto source_height = static_cast<std::int32_t>(
      dependencies.surface_height_409c11(surface));
  const auto source_width = static_cast<std::int32_t>(
      dependencies.surface_width_409bf2(surface));
  (void)dependencies.stretch_dib_bits(device_context, destination_x,
      destination_y, destination_width, destination_height, 0, 0,
      source_width, source_height, load_pointer(surface_bytes + kBitsOffset),
      load_pointer(surface_bytes + kBitmapInfoOffset), 0U, 0x00cc0020U);
  return 1;
}

std::int32_t stretch_surface_bitmap_40a095(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept {
  if (load_pointer(static_cast<const std::uint8_t*>(surface) + 0x10U) ==
      nullptr) {
    if (dependencies.rebuild_surface_409b6d(surface) == nullptr) return 0;
  }
  if (destination_width < 0) {
    destination_width = static_cast<std::int32_t>(
        dependencies.surface_width_409bf2(surface));
  }
  if (destination_height < 0) {
    destination_height = static_cast<std::int32_t>(
        dependencies.surface_height_409c11(surface));
  }

  void* const compatible_dc = dependencies.create_compatible_dc(device_context);
  (void)dependencies.select_object(compatible_dc,
      load_pointer(static_cast<const std::uint8_t*>(surface) + 0x10U));
  (void)dependencies.set_stretch_blt_mode(device_context, 3);
  const auto source_height = static_cast<std::int32_t>(
      dependencies.surface_height_409c11(surface));
  const auto source_width = static_cast<std::int32_t>(
      dependencies.surface_width_409bf2(surface));
  (void)dependencies.stretch_blt(device_context, destination_x, destination_y,
      destination_width, destination_height, compatible_dc, 0, 0, source_width,
      source_height, 0x00cc0020U);
  (void)dependencies.delete_display_dc(compatible_dc);
  return 1;
}

std::int32_t render_surface_40a154(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height) noexcept {
  const auto* const header = static_cast<const std::uint8_t*>(
      load_pointer(static_cast<const std::uint8_t*>(surface) + 0U));
  if (header == nullptr) return 0;
  const auto display_depth =
      static_cast<std::uint32_t>(display_bit_depth_4096a0(device_context));
  const auto header_depth = static_cast<std::uint32_t>(load_u16(header + 0x0eU));
  if (display_depth == header_depth) {
    return stretch_surface_bitmap_40a095(surface, device_context,
        destination_x, destination_y, destination_width, destination_height);
  }
  return stretch_surface_dibits_409fe8(surface, device_context, destination_x,
      destination_y, destination_width, destination_height);
}

bool load_bitmap_resource_40971d(
    void* surface, void* module, std::uint32_t resource_id) noexcept {
  destroy_surface_409caa(surface);
  const auto* const name = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(resource_id & 0xffffU));
  const auto* const type = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(2U));
  void* const resource_info = dependencies.find_resource(module, name, type);
  void* const resource_data =
      dependencies.load_resource(module, resource_info);
  if (resource_data == nullptr) return false;

  void* const locked = dependencies.lock_resource(resource_data);
  store_pointer(byte_offset(surface, kBitmapInfoOffset), locked);
  store_pointer(byte_offset(surface, kBitsOffset), locked);
  const auto palette_entries =
      surface_palette_entry_count_409eec(surface) & 0xffffU;
  const auto bits_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(locked));
  store_pointer(byte_offset(surface, kBitsOffset),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          bits_value + 0x28U + palette_entries * 4U)));
  return true;
}

void* initialize_surface_bitmap_409b08(
    void* surface, void* device_context) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  void* const bits = load_pointer(byte_offset(surface, kBitsOffset));
  if (bitmap_info == nullptr || bits == nullptr) return nullptr;

  void* const old_bitmap = load_pointer(
      byte_offset(surface, kBitmapHandleOffset));
  if (old_bitmap != nullptr) {
    (void)dependencies.delete_object(old_bitmap);
  }
  void* const bitmap = dependencies.create_dib_bitmap(
      device_context, bitmap_info, 4U, bits, bitmap_info, 0U);
  store_pointer(byte_offset(surface, kBitmapHandleOffset), bitmap);
  return bitmap;
}

void release_surface_scratch_40a4f0(void* surface) noexcept {
  const auto scratch = load_u32(byte_offset(surface, kScratchBitsOffset));
  dependencies.free_heap_block_481020(scratch);
  store_u32(byte_offset(surface, kScratchBitsOffset), 0U);
}

void* materialize_surface_bits_40a363(void* surface) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  void* const source = load_pointer(byte_offset(surface, kBitsOffset));
  if (bitmap_info == nullptr || source == nullptr) return nullptr;

  const auto height = dependencies.surface_height_409c11(surface);
  if (height == 0U) return nullptr;

  dependencies.release_surface_scratch_40a4f0(surface);
  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
  const auto allocation_size =
      dependencies.surface_allocation_size_409c47(surface);
  const auto allocation =
      dependencies.allocate_heap_block_480fe0(allocation_size);
  store_u32(byte_offset(surface, kScratchBitsOffset), allocation);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);

  if (allocation == 0U) {
    dependencies.allocation_error_474bd7(nullptr);
    return nullptr;
  }

  const auto copy_size =
      dependencies.surface_allocation_size_409c47(surface);
  const auto copy_height = dependencies.surface_height_409c11(surface);
  const auto source_stride = copy_size / copy_height;
  const auto source_stride_signed = std::bit_cast<std::int32_t>(source_stride);
  const auto width = dependencies.surface_width_409bf2(surface);
  const auto bits_per_pixel = static_cast<std::uint32_t>(
      load_u16(static_cast<const std::uint8_t*>(bitmap_info) + 0x0eU));
  const auto row_bits = std::bit_cast<std::int32_t>(
      width * bits_per_pixel + 0x0fU);
  const auto output_stride = (row_bits / 16) * 2;
  auto* const destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(allocation));
  const auto* const source_bytes = static_cast<const std::uint8_t*>(source);
  for (std::int32_t y = 0;; ++y) {
    const auto loop_height = dependencies.surface_height_409c11(surface);
    if (y >= std::bit_cast<std::int32_t>(loop_height)) break;
    for (std::int32_t x = 0; x < source_stride_signed; ++x) {
      const auto element_height =
          dependencies.surface_height_409c11(surface);
      const auto source_row = element_height -
                              static_cast<std::uint32_t>(y) - 1U;
      const auto source_index = static_cast<std::uint32_t>(x) +
                                source_row * source_stride;
      const auto destination_index = static_cast<std::uint32_t>(y) *
                                         static_cast<std::uint32_t>(output_stride) +
                                     static_cast<std::uint32_t>(x);
      destination[destination_index] = source_bytes[source_index];
    }
  }
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(allocation));
}

void destroy_surface_409caa(void* surface) noexcept {
  if (load_u32(byte_offset(surface, 0x18U)) != 0U) {
    dependencies.free_heap_block_481020(
        load_u32(byte_offset(surface, 0x04U)));
    dependencies.free_heap_block_481020(
        load_u32(byte_offset(surface, 0x00U)));
  }
  store_u32(byte_offset(surface, 0x18U), 0U);
  store_u32(byte_offset(surface, 0x04U), 0U);
  dependencies.release_surface_scratch_40a4f0(surface);
  store_u32(byte_offset(surface, 0x00U), 0U);

  for (const std::size_t offset : {0x0cU, 0x10U, 0x14U}) {
    const auto handle = load_u32(byte_offset(surface, offset));
    if (handle != 0U) {
      (void)dependencies.delete_object(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(handle)));
      store_u32(byte_offset(surface, offset), 0U);
    }
  }
}

void* populate_surface_bits_4099f5(
    void* surface, const void* source) noexcept {
  const auto bitmap_info = load_u32(byte_offset(surface, 0x00U));
  const auto width = dependencies.surface_width_409bf2(surface);
  const auto height = dependencies.surface_height_409c11(surface);

  const auto sign_mask = static_cast<std::uint32_t>(
      std::bit_cast<std::int32_t>(width) >> 31);
  const auto absolute_width = (width ^ sign_mask) - sign_mask;
  const auto low_remainder = absolute_width & 3U;
  const auto remainder = (low_remainder ^ sign_mask) - sign_mask;
  const auto padding = remainder == 0U ? 0U : 4U - remainder;

  if (load_u32(byte_offset(surface, 0x04U)) != 0U) {
    dependencies.free_heap_block_481020(
        load_u32(byte_offset(surface, 0x04U)));
  }

  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
  const auto allocation_size = load_u32(
      byte_offset(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                      bitmap_info)), 0x14U));
  const auto allocation = dependencies.allocate_heap_block_480fe0(
      allocation_size);
  store_u32(byte_offset(surface, 0x04U), allocation);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);
  if (allocation == 0U) return nullptr;

  auto* destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(allocation));
  auto* source_bytes = static_cast<const std::uint8_t*>(source);
  const auto height_signed = std::bit_cast<std::int32_t>(height);
  for (std::int32_t row = 0; row < height_signed; ++row) {
    (void)move_bytes_4807f0(destination, source_bytes, width);
    source_bytes += width;
    destination += width + padding;
  }
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(allocation));
}

std::int32_t resize_raw_surface_40995f(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept {
  if (load_u32(byte_offset(surface, 0x18U)) == 0U) return 0;

  const auto bitmap_info = load_u32(byte_offset(surface, 0x00U));
  auto* const header = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(bitmap_info));
  if (load_u16(header + 0x0eU) != 8U) return 0;

  store_u32(header + 0x04U, width);
  store_u32(header + 0x08U, 0U - height);
  const auto adjusted_width = std::bit_cast<std::int32_t>(width + 3U);
  const auto aligned_width = std::bit_cast<std::uint32_t>(
      (adjusted_width / 4) * 4);
  store_u32(header + 0x14U, aligned_width * height);

  if (populate_surface_bits_4099f5(surface, source) != nullptr) return 1;

  store_u32(header + 0x04U, 0U);
  store_u32(header + 0x08U, 0U);
  store_u32(header + 0x14U, 0U);
  return 0;
}

std::int32_t initialize_raw_surface_40979d(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept {
  destroy_surface_409caa(surface);

  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
  const auto header_allocation = dependencies.allocate_heap_block_480fe0(
      0x428U);
  store_u32(byte_offset(surface, 0x00U), header_allocation);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);

  if (header_allocation != 0U) {
    auto* const header = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(header_allocation));
    const auto adjusted_width = std::bit_cast<std::int32_t>(width + 3U);
    const auto aligned_width = std::bit_cast<std::uint32_t>(
        (adjusted_width / 4) * 4);
    store_u32(header + 0x00U, 0x28U);
    store_u32(header + 0x04U, width);
    store_u32(header + 0x08U,
              std::bit_cast<std::uint32_t>(0U - height));
    std::uint16_t planes = 1;
    std::uint16_t bits_per_pixel = 8;
    std::memcpy(header + 0x0cU, &planes, sizeof(planes));
    std::memcpy(header + 0x0eU, &bits_per_pixel, sizeof(bits_per_pixel));
    store_u32(header + 0x10U, 0U);
    store_u32(header + 0x14U, aligned_width * height);
    store_u32(header + 0x18U, 0U);
    store_u32(header + 0x1cU, 0U);
    store_u32(header + 0x20U, 0x100U);
    store_u32(header + 0x24U, 0U);

    auto* palette_destination = header + 0x28U;
    const auto& palette = palette_blend_state().palette_497770;
    for (std::size_t index = 0; index < 0x100U; ++index) {
      const auto* const source_color = palette.data() + index * 3U;
      palette_destination[0] = static_cast<std::uint8_t>(source_color[0] << 4U);
      palette_destination[2] = static_cast<std::uint8_t>(source_color[1] << 4U);
      palette_destination[1] = static_cast<std::uint8_t>(source_color[2] << 4U);
      palette_destination += 4U;
    }

    if (populate_surface_bits_4099f5(surface, source) != nullptr) {
      store_u32(byte_offset(surface, 0x18U), 1U);
      return 1;
    }
  }

  dependencies.allocation_error_474bd7(nullptr);
  dependencies.free_heap_block_481020(load_u32(byte_offset(surface, 0x00U)));
  dependencies.free_heap_block_481020(load_u32(byte_offset(surface, 0x04U)));
  store_u32(byte_offset(surface, 0x00U), 0U);
  store_u32(byte_offset(surface, 0x04U), 0U);
  return 0;
}

std::int32_t render_surface_image_list_40a1c2(
    void* surface, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) noexcept {
  const auto height = dependencies.surface_height_409c11(surface);
  const auto width = dependencies.surface_width_409bf2(surface);
  void* const list = dependencies.create_image_list(
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      0xffU, 1, 1);
  if (list == nullptr) {
    dependencies.allocation_error_474bd7(nullptr);
    return 0;
  }

  if (load_u32(byte_offset(surface, 0x10U)) == 0U) {
    (void)dependencies.refresh_surface_bitmap_40a51c_method(surface);
  }
  if (load_u32(byte_offset(surface, 0x14U)) == 0U) {
    (void)dependencies.initialize_surface_mask_40a58a(
        surface, static_cast<std::uint8_t>(mask_flag));
  }

  const auto bitmap = load_u32(byte_offset(surface, 0x10U));
  const auto mask = load_u32(byte_offset(surface, 0x14U));
  if (bitmap == 0U || mask == 0U) return 0;

  (void)dependencies.add_image_list(list,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(bitmap)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(mask)));
  (void)dependencies.draw_image_list(
      list, 0, device_context, x, y, draw_flags);
  (void)dependencies.destroy_image_list(list);
  return 1;
}

std::int32_t render_surface_image_list_ex_40a28b(
    void* surface, void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::uint32_t foreground_color,
    std::uint32_t background_color, std::uint32_t draw_flags,
    std::uint8_t mask_flag) noexcept {
  const auto height = dependencies.surface_height_409c11(surface);
  const auto width = dependencies.surface_width_409bf2(surface);
  void* const list = dependencies.create_image_list(
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      0xffU, 1, 1);
  if (list == nullptr) {
    dependencies.allocation_error_474bd7(nullptr);
    return 0;
  }

  if (load_u32(byte_offset(surface, 0x10U)) == 0U) {
    (void)dependencies.refresh_surface_bitmap_40a51c_method(surface);
  }
  if (load_u32(byte_offset(surface, 0x14U)) == 0U) {
    (void)dependencies.initialize_surface_mask_40a58a(surface, mask_flag);
  }

  const auto bitmap = load_u32(byte_offset(surface, 0x10U));
  const auto mask = load_u32(byte_offset(surface, 0x14U));
  if (bitmap == 0U || mask == 0U) return 0;

  (void)dependencies.add_image_list(list,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(bitmap)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(mask)));
  (void)dependencies.draw_image_list_ex(list, 0, device_context,
      destination_x, destination_y, 0, 0, background_color, foreground_color,
      draw_flags);
  (void)dependencies.destroy_image_list(list);
  return 1;
}

std::int32_t initialize_surface_mask_40a58a(
    void* surface, std::uint32_t mask_value) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  const void* const source = load_pointer(byte_offset(surface, kBitsOffset));
  if (bitmap_info == nullptr || source == nullptr) return 0;
  if (load_u16(static_cast<const std::uint8_t*>(bitmap_info) + 0x0eU) != 8U) {
    return 0;
  }

  const auto width = dependencies.surface_width_409bf2(surface);
  const auto height = dependencies.surface_height_409c11(surface);
  if (height == 0U) return 0;

  const auto width_signed = std::bit_cast<std::int32_t>(width);
  const auto adjusted_width = std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(width_signed) + 0x0fU);
  const auto output_stride = std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(adjusted_width / 16) << 1U);
  const auto source_stride = dependencies.surface_allocation_size_409c47(
      surface) / height;

  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
  const auto output_size = std::bit_cast<std::uint32_t>(output_stride) * height;
  const auto allocation = dependencies.allocate_heap_block_480fe0(output_size);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);
  if (allocation == 0U) {
    dependencies.allocation_error_474bd7(nullptr);
    return 0;
  }

  const void* const prepared = dependencies.prepare_surface_bits_40a4a2(
      surface, 1U);
  if (prepared != nullptr) {
    auto* const mask_bits = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(allocation));
    const auto* const source_bytes = static_cast<const std::uint8_t*>(
        prepared);
    std::memset(mask_bits, 0, output_size);

    const auto compare_value = static_cast<std::uint8_t>(mask_value);
    const auto height_signed = std::bit_cast<std::int32_t>(height);
    for (std::int32_t y = 0; y < height_signed; ++y) {
      for (std::int32_t x = 0; x < width_signed; ++x) {
        const auto source_index = static_cast<std::uint32_t>(x) +
            static_cast<std::uint32_t>(y) * source_stride;
        if (source_bytes[source_index] != compare_value) continue;
        const auto output_index = static_cast<std::uint32_t>(y) *
                                      std::bit_cast<std::uint32_t>(output_stride) +
                                  static_cast<std::uint32_t>(x / 8);
        mask_bits[output_index] |=
            static_cast<std::uint8_t>(1U << (7 - (x & 7)));
      }
    }

    void* const bitmap = dependencies.create_bitmap(
        width_signed, height_signed, 1U, 1U, mask_bits);
    store_u32(byte_offset(surface, 0x14U),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bitmap)));
    dependencies.free_heap_block_481020(allocation);
  }

  dependencies.release_surface_scratch_40a4f0(surface);
  return static_cast<std::int32_t>(load_u32(byte_offset(surface, 0x14U)));
}

void* prepare_surface_bits_40a4a2(
    void* surface, std::uint32_t selector) noexcept {
  void* const bits = load_pointer(byte_offset(surface, kBitsOffset));
  if (bits == nullptr) return nullptr;
  const auto positive = dependencies.nested_word_is_positive_40a778(surface);
  if ((selector == 1U && positive != 0U) ||
      (selector == 0U && positive == 0U)) {
    return dependencies.materialize_surface_bits_40a363(surface);
  }
  return bits;
}

void* rebuild_surface_bitmap_409b6d(void* surface) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  if (bitmap_info == nullptr ||
      load_pointer(byte_offset(surface, kBitsOffset)) == nullptr) {
    return nullptr;
  }

  void* const old_bitmap = load_pointer(
      byte_offset(surface, kBitmapHandleOffset));
  if (old_bitmap != nullptr) {
    (void)dependencies.delete_object(old_bitmap);
  }
  const auto* header = static_cast<const std::uint8_t*>(bitmap_info);
  const auto planes = static_cast<std::uint32_t>(load_u16(header + 0x0cU));
  const auto bits_per_pixel = static_cast<std::uint32_t>(
      load_u16(header + 0x0eU));
  void* const bits = dependencies.prepare_surface_bits_40a4a2(surface, 1U);
  const auto height = dependencies.surface_height_409c11(surface);
  const auto width = dependencies.surface_width_409bf2(surface);
  void* const bitmap = dependencies.create_bitmap(
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      planes, bits_per_pixel, bits);
  store_pointer(byte_offset(surface, kBitmapHandleOffset), bitmap);
  dependencies.release_surface_scratch_40a4f0(surface);
  return load_pointer(byte_offset(surface, kBitmapHandleOffset));
}

void* refresh_surface_bitmap_40a51c(void* surface) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  if (bitmap_info == nullptr) return nullptr;

  void* const device_context = dependencies.create_display_dc();
  const auto depth = display_bit_depth_4096a0(device_context);
  std::uint16_t native_bit_count = 0;
  std::memcpy(&native_bit_count,
              static_cast<const std::uint8_t*>(bitmap_info) + 0x0eU,
              sizeof(native_bit_count));
  if (depth == native_bit_count) {
    dependencies.rebuild_surface_409b6d(surface);
  } else {
    (void)dependencies.initialize_surface_409b08(surface, device_context);
  }
  (void)dependencies.delete_display_dc(device_context);
  return load_pointer(byte_offset(surface, kBitmapHandleOffset));
}

}  // namespace caocao::native
