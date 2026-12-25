#include <caocao/native/startup_frame_render.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDefaultImageCache = 0xFFFFU;
constexpr std::uintptr_t kImageBufferA = 0x004AD0A8U;
constexpr std::uintptr_t kImageBufferB = 0x004AAB98U;
constexpr std::uintptr_t kNativeImageCacheA = 0x0048BAD8U;
constexpr std::uintptr_t kNativeImageCacheB = 0x0048BADCU;
constexpr std::uintptr_t kNativeImageSide = 0x00497A74U;

void __cdecl default_select_surface(std::int32_t index) noexcept {
  select_surface_draw_base(index);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode(mode);
}

void __cdecl default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

void __cdecl default_decode_resource(
    std::uint32_t index, std::uint8_t* destination) noexcept {
  decode_fixed_ui_resource(index, destination);
}

constexpr StartupFrameRenderDependencies kDefaultDependencies = {
    &default_select_surface,
    &default_draw_bitmap,
    &default_set_surface_mode,
    &default_capture_bitmap,
    &default_configure_primary,
    &default_decode_resource,
};

StartupFrameRenderDependencies dependencies = kDefaultDependencies;
std::uint32_t image_cache_a = kDefaultImageCache;
std::uint32_t image_cache_b = kDefaultImageCache;
std::uint32_t image_side = 0;

std::uint8_t* image_buffer(std::uintptr_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(address);
}

}  // namespace

StartupFrameRenderDependencies& startup_frame_render_dependencies() noexcept {
  return dependencies;
}

void reset_startup_frame_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t& startup_image_cache_a() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeImageCacheA);
  }
  return image_cache_a;
}

std::uint32_t& startup_image_cache_b() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeImageCacheB);
  }
  return image_cache_b;
}

std::uint32_t& startup_image_side() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeImageSide);
  }
  return image_side;
}

void __cdecl draw_fixed_startup_image(
    std::int32_t x, std::int32_t y, const std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.select_surface(0);
  access.draw_bitmap_draw_map_viewport_border(x, y, 0x40U, 0x50, bitmap);
}

void __cdecl draw_cached_startup_image(
    std::int32_t x, std::int32_t y, std::uint32_t selector) noexcept {
  auto& access = startup_frame_render_dependencies();
  if (selector > 0xE3U) selector %= 0xE4U;

  const auto buffer_a = image_buffer(kImageBufferA);
  const auto buffer_b = image_buffer(kImageBufferB);
  const std::uint8_t* selected = buffer_a;
  if (selector == startup_image_cache_a()) {
    startup_image_side() = 1U;
  } else if (selector == startup_image_cache_b()) {
    selected = buffer_b;
    startup_image_side() = 0U;
  } else if (startup_image_side() == 0U) {
    access.decode_resource_startup_frame_render_dependencies(selector, buffer_a);
    startup_image_cache_a() = selector;
    startup_image_side() = 1U;
  } else {
    selected = buffer_b;
    access.decode_resource_startup_frame_render_dependencies(selector, buffer_b);
    startup_image_cache_b() = selector;
    startup_image_side() = 0U;
  }

  draw_fixed_startup_image(x, y, selected);
}

void __cdecl capture_mode_seven_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.set_surface_mode(7U);
  access.capture_bitmap(x, y, width, height, bitmap);
}

void __cdecl draw_configured_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint32_t color,
    const std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.select_surface(0);
  access.set_surface_mode(7U);
  access.configure_primary_surface(color, 0U, 0U);
  access.draw_bitmap_draw_map_viewport_border(x, y, width, height, bitmap);
}

}  // namespace caocao::native
