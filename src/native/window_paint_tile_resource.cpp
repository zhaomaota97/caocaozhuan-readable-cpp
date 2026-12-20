#include <caocao/native/window_paint_tile_resource.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_paint_tiled.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kBitmap = 0x20U;
constexpr std::size_t kStoredColor = 0x1cU;
constexpr std::size_t kWidth = 0x24U;
constexpr std::size_t kHeight = 0x28U;
constexpr std::size_t kStoredMode = 0x2cU;
constexpr std::size_t kStoredSelector = 0x30U;
constexpr std::size_t kDescriptors = 0x34U;
constexpr std::size_t kDescriptorBytes = 0x48U * 3U;
constexpr std::int32_t kTileSize = 0x30;

struct alignas(4) ResourceLookupStorage {
  std::array<std::uint8_t, 0x14> bytes{};
};

ResourceLookupStorage resource_lookup_storage{};

template <typename Value>
Value load_field(const void* object, std::size_t offset) noexcept {
  Value result{};
  std::memcpy(&result, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(result));
  return result;
}

template <typename Value>
void store_field(void* object, std::size_t offset, Value value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t __cdecl default_triplets_differ(void* object) noexcept {
  return surface_resource_triplets_differ_40a79d(object);
}

std::uint32_t __cdecl default_lookup_resource(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

std::int32_t __cdecl default_initialize_surface(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept {
  return initialize_raw_surface_40979d(surface, source, width, height);
}

std::int32_t __cdecl default_shade_palette(
    void* surface, std::uint32_t color, std::int32_t mode) noexcept {
  return shade_surface_palette_40aa39(surface, color, mode);
}

void __cdecl default_destroy_surface(void* surface) noexcept {
  destroy_surface_409caa(surface);
}

void __cdecl default_read_palette(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept {
  read_palette_rgb_47e9f1(first, count, output);
}

void* __stdcall default_create_compatible_bitmap(
    void* device_context, std::int32_t width,
    std::int32_t height) noexcept {
  return static_cast<void*>(::CreateCompatibleBitmap(
      static_cast<HDC>(device_context), width, height));
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return static_cast<void*>(::SelectObject(
      static_cast<HDC>(device_context), static_cast<HGDIOBJ>(object)));
}

void* __stdcall default_create_solid_brush(std::uint32_t color) noexcept {
  return static_cast<void*>(::CreateSolidBrush(static_cast<COLORREF>(color)));
}

std::int32_t __stdcall default_fill_rect(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    reinterpret_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __cdecl default_render_image_list(
    void* surface, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) noexcept {
  return render_surface_image_list_40a1c2(
      surface, device_context, x, y, mask_flag, draw_flags);
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

constexpr WindowPaintTileResourceDependencies kDefaultDependencies{
    &default_triplets_differ,
    &default_lookup_resource,
    &default_initialize_surface,
    &default_shade_palette,
    &default_destroy_surface,
    &default_read_palette,
    &default_create_compatible_bitmap,
    &default_select_object,
    &default_create_solid_brush,
    &default_fill_rect,
    &default_render_image_list,
    &default_delete_object,
};

WindowPaintTileResourceDependencies dependencies = kDefaultDependencies;

std::int32_t wrapped_add(std::int32_t value,
                         std::int32_t increment) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) +
      std::bit_cast<std::uint32_t>(increment));
}

}  // namespace

WindowPaintTileResourceDependencies&
window_paint_tile_resource_dependencies() noexcept {
  return dependencies;
}

void reset_window_paint_tile_resource_state() noexcept {
  dependencies = kDefaultDependencies;
  resource_lookup_storage.bytes.fill(0);
}

std::int32_t __cdecl prepare_tile_resource_40a83b(
    void* resource, void* device_context, std::uint32_t color,
    std::int32_t mode) noexcept {
  const auto bitmap = load_field<std::uint32_t>(resource, kBitmap);
  const auto stored_color =
      load_field<std::uint32_t>(resource, kStoredColor);
  const auto stored_mode =
      load_field<std::uint32_t>(resource, kStoredMode);
  const auto stored_selector =
      load_field<std::uint32_t>(resource, kStoredSelector);
  const bool rebuild =
      bitmap == 0U || stored_color != color ||
      (stored_mode != 0U && mode == 0) ||
      (stored_mode == 0U && mode != 0) ||
      dependencies.triplets_differ(resource) != 0 ||
      stored_selector != (window_paint_selector_state() & 0xffU);
  if (!rebuild) return 1;

  store_field(resource, kStoredSelector,
              window_paint_selector_state() & 0xffU);
  auto selector_value = window_paint_selector_state();
  const auto resource_offset = selector_value_40b0e8(&selector_value);
  const auto source = dependencies.lookup_resource(
      resource_lookup_storage.bytes.data(), resource_offset, 0, 4);
  if (dependencies.initialize_surface(
          resource,
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(source)),
          kTileSize, kTileSize) == 0) {
    return 0;
  }

  if (dependencies.shade_palette(resource, color, mode) == 0) {
    dependencies.destroy_surface(resource);
    return 0;
  }

  store_field(resource, kStoredColor, color);
  store_field(resource, kStoredMode, mode);
  dependencies.read_palette(
      0xae, 0x48,
      static_cast<std::uint8_t*>(resource) + kDescriptors);

  if (load_field<std::uint32_t>(resource, kBitmap) == 0U) {
    const auto created = dependencies.create_compatible_bitmap(
        device_context, load_field<std::int32_t>(resource, kWidth),
        load_field<std::int32_t>(resource, kHeight));
    store_field(resource, kBitmap,
                reinterpret_cast<std::uintptr_t>(created));
    if (created == nullptr) {
      dependencies.destroy_surface(resource);
      return 0;
    }
  }

  auto* const compatible_dc = window_paint_compatible_dc();
  (void)dependencies.select_object(
      compatible_dc,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_field<std::uint32_t>(resource, kBitmap))));

  const auto brush = dependencies.create_solid_brush(color);
  const std::array<std::int32_t, 4> rectangle{
      0, 0, load_field<std::int32_t>(resource, kWidth),
      load_field<std::int32_t>(resource, kHeight)};
  (void)dependencies.fill_rect(
      compatible_dc, rectangle.data(), brush);

  const auto width = load_field<std::int32_t>(resource, kWidth);
  const auto height = load_field<std::int32_t>(resource, kHeight);
  for (std::int32_t y = 0; y < height; y = wrapped_add(y, kTileSize)) {
    for (std::int32_t x = 0; x < width;
         x = wrapped_add(x, kTileSize)) {
      (void)dependencies.render_image_list(
          resource, compatible_dc, x, y, 0, 1);
    }
  }

  (void)dependencies.delete_object(brush);
  dependencies.destroy_surface(resource);
  return 1;
}

}  // namespace caocao::native
