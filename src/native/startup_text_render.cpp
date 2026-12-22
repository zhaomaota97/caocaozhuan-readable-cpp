#include <caocao/native/startup_text_render.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFaceName48b6cc = 0x0048B6CCU;
constexpr std::uintptr_t kAllocationFormat486ef0 = 0x00486EF0U;

std::uint32_t __cdecl default_string_length(const char* text) noexcept {
  return native_strlen(text);
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

void* __stdcall default_create_compatible_dc(void* device_context) noexcept {
  return ::CreateCompatibleDC(static_cast<HDC>(device_context));
}

void* __stdcall default_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return ::CreateFontA(
      height, width, escapement, orientation, weight, italic, underline,
      strike_out, character_set, output_precision, clip_precision, quality,
      pitch_and_family, face_name);
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context),
                        static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall default_get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    StartupTextSize* size) noexcept {
  static_assert(sizeof(SIZE) == sizeof(StartupTextSize));
  return ::GetTextExtentPoint32A(
      static_cast<HDC>(device_context), text, count,
      reinterpret_cast<SIZE*>(size));
}

std::uint32_t __cdecl default_swap_heap_retry(
    std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag(value);
}

void* __cdecl default_allocate(std::uint32_t size) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      allocate_heap_block_default_allocate(size)));
}

void __cdecl default_free(void* block) noexcept {
  free_heap_block_default_free_heap_block(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(block)));
}

void* __stdcall default_create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  return ::CreateDIBSection(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFO*>(bitmap_info), usage,
      bits, section, offset);
}

std::uint32_t __stdcall default_set_bk_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetBkColor(static_cast<HDC>(device_context), color);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

std::int32_t __stdcall default_text_out(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept {
  return ::TextOutA(static_cast<HDC>(device_context), x, y, text, count);
}

void __cdecl default_reverse_rows(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows) noexcept {
  reverse_rows_default_reverse_vertical(bytes, width, rows);
}

void __cdecl default_draw_masked(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_masked_bitmap(x, y, width, height, bitmap);
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall default_delete_dc(void* device_context) noexcept {
  return ::DeleteDC(static_cast<HDC>(device_context));
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window), static_cast<HDC>(device_context));
}

void __cdecl default_allocation_error(const char* format) noexcept {
  show_native_error_message(format);
}

constexpr StartupTextRenderDependencies kDefaultDependencies = {
    &default_string_length,
    &default_get_device_context,
    &default_create_compatible_dc,
    &default_create_font,
    &default_select_object,
    &default_get_text_extent,
    &default_swap_heap_retry,
    &default_allocate,
    &default_free,
    &default_create_dib,
    &default_set_bk_color,
    &default_set_text_color,
    &default_text_out,
    &default_reverse_rows,
    &default_draw_masked,
    &default_delete_object,
    &default_delete_dc,
    &default_release_device_context,
    &default_allocation_error,
};

StartupTextRenderDependencies dependencies = kDefaultDependencies;

std::int32_t wrap_add(std::int32_t value, std::int32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) +
      std::bit_cast<std::uint32_t>(amount));
}

std::int32_t wrap_sub(std::int32_t value, std::int32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) -
      std::bit_cast<std::uint32_t>(amount));
}

void write_u16(std::uint8_t* output, std::uint32_t offset,
               std::uint16_t value) noexcept {
  std::memcpy(output + offset, &value, sizeof(value));
}

void write_u32(std::uint8_t* output, std::uint32_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(output + offset, &value, sizeof(value));
}

void cleanup_text_surface(
    StartupTextRenderDependencies& access, void* window, void* screen_dc,
    void* compatible_dc, void* font, void* old_font, void* dib) noexcept {
  access.select_object(compatible_dc, old_font);
  access.delete_object(font);
  access.delete_dc(compatible_dc);
  access.delete_object(dib);
  access.release_device_context(window, screen_dc);
}

}  // namespace

StartupTextRenderDependencies& startup_text_render_dependencies() noexcept {
  return dependencies;
}

void reset_startup_text_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_splash_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  auto& access = startup_text_render_dependencies();
  if (static_cast<std::int32_t>(length) <= 0) {
    length = access.string_length(text);
  }

  auto* const window = reinterpret_cast<void*>(game_window_handle());
  void* const screen_dc = access.get_device_context(window);
  void* const compatible_dc = access.create_compatible_dc(screen_dc);
  const auto font_height = std::bit_cast<std::int32_t>(
      std::uint32_t{0} - std::bit_cast<std::uint32_t>(height));
  void* const font = access.create_font(
      font_height, half_width, 0, 0, 700, 0, 0, 0, 0x86, 4, 0, 0, 0,
      reinterpret_cast<const char*>(kFaceName48b6cc));
  void* const old_font = access.select_object(compatible_dc, font);

  StartupTextSize size{};
  (void)access.get_text_extent(
      compatible_dc, text, static_cast<std::int32_t>(length), &size);

  const std::int32_t bitmap_width = (wrap_add(size.width, 0x1F) / 32) * 32;
  const std::int32_t size_image =
      (bitmap_width / 8) * size.height;

  const auto previous_retry = access.swap_heap_retry(0U);
  auto* const bitmap_info = static_cast<std::uint8_t*>(access.allocate(0x30U));
  (void)access.swap_heap_retry(previous_retry);
  if (bitmap_info == nullptr) {
    access.select_object(compatible_dc, old_font);
    access.delete_object(font);
    access.delete_dc(compatible_dc);
    access.release_device_context(window, screen_dc);
    access.allocation_error(
        reinterpret_cast<const char*>(kAllocationFormat486ef0));
    return;
  }

  write_u32(bitmap_info, 0x00U, 0x28U);
  write_u32(bitmap_info, 0x04U, std::bit_cast<std::uint32_t>(bitmap_width));
  write_u32(bitmap_info, 0x08U, std::bit_cast<std::uint32_t>(size.height));
  write_u16(bitmap_info, 0x0CU, 1U);
  write_u16(bitmap_info, 0x0EU, 1U);
  write_u32(bitmap_info, 0x10U, 0U);
  write_u32(bitmap_info, 0x14U, std::bit_cast<std::uint32_t>(size_image));
  write_u32(bitmap_info, 0x18U, 0U);
  write_u32(bitmap_info, 0x1CU, 0U);
  write_u32(bitmap_info, 0x20U, 0U);
  write_u32(bitmap_info, 0x24U, 0U);
  bitmap_info[0x28] = 0xFFU;
  bitmap_info[0x2A] = 0xFFU;
  bitmap_info[0x29] = 0xFFU;
  bitmap_info[0x2C] = 0U;
  bitmap_info[0x2E] = 0U;
  bitmap_info[0x2D] = 0U;

  void* bits = nullptr;
  void* const dib = access.create_dib(
      screen_dc, bitmap_info, 0U, &bits, nullptr, 0U);
  if (dib != nullptr) {
    (void)access.select_object(compatible_dc, dib);
    std::memset(bits, 0, static_cast<std::uint32_t>(size_image));
    (void)access.set_bk_color(compatible_dc, 0x00FFFFFFU);
    (void)access.set_text_color(compatible_dc, 0U);
    (void)access.text_out(
        compatible_dc, 0, 0, text, static_cast<std::int32_t>(length));
    access.reverse_rows(
        static_cast<std::uint8_t*>(bits),
        static_cast<std::uint32_t>(size_image) /
            std::bit_cast<std::uint32_t>(size.height),
        static_cast<std::uint32_t>(size.height));

    const std::int32_t centered_y = wrap_sub(
        wrap_add(rectangle[1], rectangle[3]), size.height) / 2;
    if (top_left != 0U) {
      access.draw_masked(
          rectangle[0], rectangle[1],
          static_cast<std::uint32_t>(bitmap_width), size.height,
          static_cast<const std::uint8_t*>(bits));
    } else if (center_horizontal != 0U) {
      const std::int32_t centered_x = wrap_sub(
          wrap_add(rectangle[0], rectangle[2]), size.width) / 2;
      access.draw_masked(
          centered_x, centered_y,
          static_cast<std::uint32_t>(bitmap_width), size.height,
          static_cast<const std::uint8_t*>(bits));
    } else {
      access.draw_masked(
          rectangle[0], centered_y,
          static_cast<std::uint32_t>(bitmap_width), size.height,
          static_cast<const std::uint8_t*>(bits));
    }
  }

  access.free(bitmap_info);
  cleanup_text_surface(
      access, window, screen_dc, compatible_dc, font, old_font, dib);
}

}  // namespace caocao::native
