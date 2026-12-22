#include <caocao/native/dialog_surface_blits.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_frame_render.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, offset, first_index, count));
}

void __cdecl default_copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  copy_bytes(source, destination, bytes);
}

constexpr DialogSurfaceBlitDependencies kDefaultDependencies = {
    &configure_selected_primary_surface,
    &default_lookup_container,
    &draw_surface_bitmap,
    &default_copy_bytes,
};

std::int32_t __fastcall default_record_width(
    const void* record, void* unused_edx) noexcept {
  return dialog_record_width(record, unused_edx);
}

void __cdecl default_cached_image(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept {
  draw_cached_startup_image(x, y, index);
}

constexpr DialogRecordSurfaceDependencies kDefaultRecordDependencies = {
    &configure_selected_primary_surface,
    &retain_render_frame,
    &default_record_width,
    &default_cached_image,
    &default_lookup_container,
    &capture_surface_bitmap,
    &grayscale_palette_bitmap,
    &draw_surface_bitmap,
    &release_render_frame,
};

DialogSurfaceBlitDependencies dependencies = kDefaultDependencies;
DialogRecordSurfaceDependencies record_surface_dependencies =
    kDefaultRecordDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + offset) = value;
}

const std::uint8_t* lookup_resource(
    DialogSurfaceBlitDependencies& hooks,
    std::uint32_t offset) noexcept {
  return reinterpret_cast<const std::uint8_t*>(hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

}  // namespace

DialogSurfaceBlitDependencies&
dialog_surface_blit_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_surface_blit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

DialogRecordSurfaceDependencies&
dialog_record_surface_dependencies() noexcept {
  return record_surface_dependencies;
}

void reset_dialog_record_surface_dependencies() noexcept {
  record_surface_dependencies = kDefaultRecordDependencies;
}

void __fastcall draw_dialog_record_surface(
    void* receiver, void* unused_edx, std::uint32_t record_side,
    std::uint32_t shade_recursively) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_record_surface_dependencies();
  auto* const record = static_cast<std::uint8_t*>(receiver) +
      (record_side != 0U ? 0x30U : 4U);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
  hooks.retain_frame();

  const auto width = hooks.record_width(
      *reinterpret_cast<const void* const*>(record), nullptr);
  hooks.draw_cached_record_image(
      static_cast<std::int32_t>(load_u32(record, 0x10U)),
      static_cast<std::int32_t>(load_u32(record, 0x14U)),
      static_cast<std::uint32_t>(width));

  if (shade_recursively != 0U) {
    const auto lookup = [&](std::uint32_t offset) {
      return reinterpret_cast<std::uint8_t*>(hooks.lookup_container_render_map_region(
          reinterpret_cast<void*>(kImageContainer), nullptr,
          offset, 0U, 4U));
    };
    auto* const captured = lookup(0x14000U);
    hooks.capture_bitmap(
        static_cast<std::int32_t>(load_u32(record, 0x10U)),
        static_cast<std::int32_t>(load_u32(record, 0x14U)),
        0x40U, 0x50, captured);
    hooks.apply_grayscale(lookup(0x14000U), 0x40, 0x50);
    hooks.draw_bitmap_draw_map_viewport_border(
        static_cast<std::int32_t>(load_u32(record, 0x10U)),
        static_cast<std::int32_t>(load_u32(record, 0x14U)),
        0x40U, 0x50, lookup(0x14000U));
  }

  hooks.release_frame();
}

void __fastcall draw_dialog_bitmap(
    void* receiver, void* unused_edx, const void* bitmap,
    std::uint32_t include_backdrop) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_surface_blit_dependencies();
  hooks.configure_surface_render_title_list_row(4U, 0x12U, 0U);

  if (include_backdrop != 0U) {
    hooks.draw_bitmap_draw_map_viewport_border(
        static_cast<std::int32_t>(load_u32(receiver, 0x78U)),
        static_cast<std::int32_t>(load_u32(receiver, 0x80U) - 0x10U),
        0x270U, 0x80, lookup_resource(hooks, 0x24000U));
  }

  if (bitmap == nullptr ||
      static_cast<const std::uint8_t*>(bitmap)[0x0CU] == 0xFFU) {
    return;
  }

  const auto extent = load_u32(bitmap, 0x24U);
  const auto inset = extent == 0x60U ? 0U : 0x10U;
  const auto x = load_u32(bitmap, 0x20U) - inset;
  const auto y = load_u32(receiver, 0x80U) - inset;
  const auto resource = static_cast<const std::uint8_t*>(bitmap)[0x0CU] == 1U
      ? 0x1C000U
      : 0x20000U;
  hooks.draw_bitmap_draw_map_viewport_border(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), extent,
      static_cast<std::int32_t>(extent), lookup_resource(hooks, resource));
}

void __fastcall blit_clamped_dialog_bitmap(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap_header) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_surface_blit_dependencies();

  auto destination_x = static_cast<std::uint32_t>(x);
  const auto minimum_x = load_u32(receiver, 0x78U);
  if (destination_x < minimum_x) destination_x = minimum_x;

  const auto maximum_x = load_u32(receiver, 0x7CU);
  if (static_cast<std::uint32_t>(destination_x + width) >= maximum_x) {
    destination_x = maximum_x - width - 1U;
  }

  auto* const mutable_header = static_cast<std::uint8_t*>(bitmap_header);
  store_u32(mutable_header, 0x24U, width);
  const auto resource = mutable_header[0x0CU] == 1U ? 0x1C000U : 0x20000U;
  hooks.copy_bytes(
      pixels, const_cast<std::uint8_t*>(lookup_resource(hooks, resource)),
      0x4000U);
  hooks.configure_surface_render_title_list_row(4U, 0x12U, 0U);
  hooks.draw_bitmap_draw_map_viewport_border(
      static_cast<std::int32_t>(destination_x), y, width, height, pixels);
}

}  // namespace caocao::native
