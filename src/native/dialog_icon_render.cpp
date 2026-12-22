#include <caocao/native/dialog_icon_render.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/runtime_primitives.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kUnitIconContainer = 0x004AAB80U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uint32_t kIconBufferSize = 0x4000U;
constexpr std::uint32_t kSourceIconExtent = 0x30U;
constexpr std::uint32_t kOutputIconExtent = 0x60U;

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      container, offset, first_index, count));
}

void* __cdecl default_clear_buffer(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept {
  return native_memset_480b30(destination, value, bytes);
}

void __cdecl default_magnify_bitmap(
    const std::uint8_t* pixels, std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept {
  magnify_blend_palette_bitmap_430a76(pixels, output, width, height);
}

void __fastcall default_play_sound(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept {
  (void)unused_edx;
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(sound_state), sound, restart);
}

constexpr DialogIconRenderDependencies kDefaultDependencies = {
    &default_lookup_container,
    &default_clear_buffer,
    &default_magnify_bitmap,
    &default_play_sound,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &draw_dialog_bitmap,
    &blit_clamped_dialog_bitmap,
};

DialogIconRenderDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::uint8_t* lookup_image(
    DialogIconRenderDependencies& hooks, std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

void draw_icon_buffer(
    DialogIconRenderDependencies& hooks, void* receiver,
    void* bitmap_header, const void* overlay_bitmap,
    std::uint8_t* icon_buffer) noexcept {
  hooks.retain_frame();
  hooks.draw_bitmap(receiver, nullptr, overlay_bitmap, 1U);
  hooks.blit_bitmap(
      receiver, nullptr,
      static_cast<std::int32_t>(load_u32(bitmap_header, 0x20U)),
      static_cast<std::int32_t>(load_u32(receiver, 0x80U)),
      kOutputIconExtent, static_cast<std::int32_t>(kOutputIconExtent),
      icon_buffer, bitmap_header);
  hooks.release_frame();
}

void draw_unit_icon(
    DialogIconRenderDependencies& hooks, void* receiver,
    void* bitmap_header, const void* overlay_bitmap,
    std::uint32_t source_base) noexcept {
  auto* const icon_buffer = lookup_image(hooks, 0U);
  const auto unit_icon = static_cast<const std::uint8_t*>(bitmap_header)[0x0DU];
  const auto source_offset =
      source_base + static_cast<std::uint32_t>(unit_icon) * 0x6300U;
  const auto* const source = reinterpret_cast<const std::uint8_t*>(
      hooks.lookup_container(reinterpret_cast<void*>(kUnitIconContainer),
                             nullptr, source_offset, 0U, 4U));
  hooks.magnify_bitmap(source, icon_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_icon_buffer(hooks, receiver, bitmap_header, overlay_bitmap, icon_buffer);
}

}  // namespace

DialogIconRenderDependencies& dialog_icon_render_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_icon_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_empty_dialog_icon(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_render_dependencies();
  auto* const icon_buffer = lookup_image(hooks, 0U);
  (void)hooks.clear_buffer(icon_buffer, 0, kIconBufferSize);
  draw_icon_buffer(hooks, receiver, bitmap_header, overlay_bitmap, icon_buffer);
}

void __fastcall draw_dialog_icon_variant_zero(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  draw_unit_icon(dialog_icon_render_dependencies(), receiver, bitmap_header,
                 overlay_bitmap, 0x4800U);
}

void __fastcall draw_dialog_icon_variant_eleven(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  draw_unit_icon(dialog_icon_render_dependencies(), receiver, bitmap_header,
                 overlay_bitmap, 0x5100U);
}

}  // namespace caocao::native
