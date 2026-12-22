#include <caocao/native/window_palette.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kLogPaletteSize = 0x404U;

std::uint32_t __cdecl default_prepare_palette(void* holder) noexcept;

void __cdecl default_delete_palette(void* holder) noexcept {
  delete_palette_object_default_delete_palette_slot_1(holder);
}

std::uint32_t __cdecl default_swap_heap_retry(
    std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag(value);
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

void __cdecl default_free(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

std::int32_t __cdecl default_display_depth(void* device_context) noexcept {
  return display_bit_depth(device_context);
}

void* __stdcall default_create_palette(const void* log_palette) noexcept {
  return static_cast<void*>(::CreatePalette(
      static_cast<const LOGPALETTE*>(log_palette)));
}

void* __stdcall default_select_palette(
    void* device_context, void* palette,
    std::int32_t foreground) noexcept {
  return static_cast<void*>(::SelectPalette(
      static_cast<HDC>(device_context), static_cast<HPALETTE>(palette),
      foreground));
}

std::uint32_t __stdcall default_realize_palette(
    void* device_context) noexcept {
  return ::RealizePalette(static_cast<HDC>(device_context));
}

constexpr WindowPaletteDependencies kDefaultDependencies{
    &default_prepare_palette,
    &default_delete_palette,
    &default_swap_heap_retry,
    &default_allocate,
    &default_free,
    &default_display_depth,
    &default_create_palette,
    &default_select_palette,
    &default_realize_palette,
};

WindowPaletteDependencies dependencies = kDefaultDependencies;

std::uint32_t __cdecl default_prepare_palette(void* holder) noexcept {
  return prepare_palette(holder);
}

}  // namespace

WindowPaletteDependencies& window_palette_dependencies() noexcept {
  return dependencies;
}

void reset_window_palette_state() noexcept {
  dependencies = kDefaultDependencies;
  reset_palette_blend_state();
}

std::uint32_t __cdecl prepare_palette(void* holder) noexcept {
  auto* const palette_holder = static_cast<std::uint32_t*>(holder);
  if (*palette_holder != 0U) {
    dependencies.delete_palette(holder);
  }

  const auto previous_retry = dependencies.swap_heap_retry(0U);
  const auto allocation = dependencies.allocate(kLogPaletteSize);
  (void)dependencies.swap_heap_retry(previous_retry);

  auto* const log_palette = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(allocation));
  if (log_palette != nullptr) {
    const std::uint16_t version = 0x0300U;
    const std::uint16_t entry_count = 0x0100U;
    std::memcpy(log_palette, &version, sizeof(version));
    std::memcpy(log_palette + 2U, &entry_count, sizeof(entry_count));

    if (dependencies.display_depth(nullptr) == 8) {
      for (std::uint32_t index = 0; index < 0x100U; ++index) {
        auto* const entry = log_palette + 4U + index * 4U;
        entry[0] = static_cast<std::uint8_t>(index);
        entry[1] = 0U;
        entry[2] = 0U;
        entry[3] = 2U;
      }
    } else {
      const auto& source = palette_blend_state().palette_run;
      for (std::uint32_t index = 0; index < 0x100U; ++index) {
        auto* const entry = log_palette + 4U + index * 4U;
        const std::size_t source_offset =
            static_cast<std::size_t>(index) * 3U;
        entry[2] = static_cast<std::uint8_t>(source[source_offset] << 4U);
        entry[0] = static_cast<std::uint8_t>(
            source[source_offset + 1U] << 4U);
        entry[1] = static_cast<std::uint8_t>(
            source[source_offset + 2U] << 4U);
        entry[3] = 0U;
      }
    }

    *palette_holder = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(
            dependencies.create_palette(log_palette)));
    dependencies.free(allocation);
  }
  return *palette_holder;
}

void __cdecl select_holder_palette(
    void* holder, void* device_context,
    std::int32_t foreground) noexcept {
  auto* const palette_holder = static_cast<std::uint32_t*>(holder);
  if (*palette_holder == 0U) {
    (void)dependencies.prepare_palette(holder);
  }
  if (*palette_holder != 0U) {
    (void)dependencies.select_palette(
        device_context,
        reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(*palette_holder)),
        foreground);
    (void)dependencies.realize_palette(device_context);
  }
}

}  // namespace caocao::native
