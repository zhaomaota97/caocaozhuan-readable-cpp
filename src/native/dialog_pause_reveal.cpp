#include <caocao/native/dialog_pause_reveal.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_icon_render.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kPauseImageContainer = 0x004AAB80U;
constexpr std::uintptr_t kPauseLowerContainer = 0x004AE4C8U;

std::uint8_t load_byte(const void* object, std::size_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(object) + offset);
}

void store_byte(void* object, std::size_t offset,
                std::uint8_t value) noexcept {
  *(static_cast<std::uint8_t*>(object) + offset) = value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      container, offset, first_index, count));
}

void __cdecl default_magnify_bitmap(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  magnify_blend_palette_bitmap_430a76(pixels, output, width, height);
}

void __fastcall default_blit_bitmap(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap_header) noexcept {
  blit_clamped_dialog_bitmap(
      receiver, unused_edx, x, y, width, height, pixels, bitmap_header);
}

void __fastcall default_dispatch_action(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action) noexcept {
  dispatch_dialog_icon_action(receiver, unused_edx, side, action);
}

void __fastcall default_finish_transition(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t first) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, const std::uint16_t*, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x004431AFU))(
      receiver, unused_edx, side, text, first);
}

constexpr DialogPauseRevealDependencies kDefaultDependencies = {
    &default_lookup_container,
    &default_magnify_bitmap,
    &configure_selected_primary_surface_47d1f1,
    &copy_bytes_47fcfd,
    &add_tint_palette_bitmap_4303c0,
    &default_blit_bitmap,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &default_dispatch_action,
    &default_finish_transition,
};

DialogPauseRevealDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogPauseRevealDependencies&
dialog_pause_reveal_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_pause_reveal_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall reveal_dialog_pause_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept {
  (void)unused_edx;
  if (load_u32(receiver, 0U) == 0U) return;

  auto& hooks = dependencies;
  auto* const receiver_bytes = static_cast<std::uint8_t*>(receiver);
  auto* const record = receiver_bytes +
      (side != 0U ? 0x30U : 4U);
  store_byte(record, 0x0CU, side != 0U ? 1U : 0U);

  const auto icon_offset = static_cast<std::uint32_t>(
      load_byte(record, 0x0DU)) * 0x6300U + 0x4800U;
  auto* const icon = reinterpret_cast<const std::uint8_t*>(
      hooks.lookup_container(
          reinterpret_cast<void*>(kPauseImageContainer), nullptr,
          icon_offset, 0U, 4U));
  auto* const magnified = reinterpret_cast<std::uint8_t*>(
      hooks.lookup_container(
          reinterpret_cast<void*>(kPauseLowerContainer), nullptr,
          0x37800U, 0U, 4U));
  auto* const scratch = reinterpret_cast<std::uint8_t*>(
      hooks.lookup_container(
          reinterpret_cast<void*>(kPauseLowerContainer), nullptr,
          0U, 0U, 4U));

  hooks.magnify_bitmap(icon, magnified, 0x30U, 0x30U);
  hooks.configure_surface(4U, 0x12U, 0U);
  for (std::uint8_t shade = 0x10U; shade != 0U; --shade) {
    hooks.copy_bytes(magnified, scratch, 0x2400U);
    hooks.tint_bitmap(scratch, 0x60, 0x60,
                      static_cast<std::uint8_t>(shade - 1U));
    hooks.blit_bitmap(
        receiver, nullptr,
        static_cast<std::int32_t>(load_u32(record, 0x20U)),
        static_cast<std::int32_t>(load_u32(receiver, 0x80U)),
        0x60U, 0x60, scratch, record);
    hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 1U);
    hooks.wait_for_deadline();
  }
  hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 5U);
  hooks.wait_for_deadline();

  if (action != 0U) {
    hooks.dispatch_action(receiver, nullptr, side, action);
  }
  hooks.finish_transition(receiver, nullptr, side, text, 1U);
}

}  // namespace caocao::native
