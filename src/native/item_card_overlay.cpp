#include <caocao/native/item_card_overlay.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr char kItemResource[] = {'I', 'T', 'E', 'M', '.', 'E', '5', '\0'};
constexpr char kTitle[] = {
    '\xD5', '\xBD', '\xC0', '\xFB', '\xC6', '\xB7', '\0'};

constexpr std::uint32_t kTextureContainer4aeb50 = 0x004AEB50U;
constexpr std::uint32_t kImageContainer4ae4c8 = 0x004AE4C8U;
constexpr std::uint32_t kCardTileOffset = 0x00018DC0U;
constexpr std::uint32_t kIconOffset = 0x00006900U;
constexpr std::uint32_t kItemRecordBase = 0x004A1140U;
constexpr std::uint32_t kPauseBackdropContainer4aab68 = 0x004AAB68U;
constexpr std::uint32_t kPauseLabelText48e0f4 = 0x0048E0F4U;

std::uint32_t as_u32(std::int32_t value) noexcept {
  return std::bit_cast<std::uint32_t>(value);
}

std::int32_t as_i32(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t wrapping_add(std::int32_t value, std::uint32_t amount) noexcept {
  return as_i32(as_u32(value) + amount);
}

std::int32_t wrapping_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return as_i32(as_u32(left) - as_u32(right));
}

std::int32_t wrapped_midpoint(
    std::int32_t high, std::int32_t low) noexcept {
  return wrapping_subtract(high, low) / 2;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + offset) = value;
}

std::uint32_t __fastcall default_record_state_is_zero(
    const void* object, void*) noexcept {
  return byte_is_zero_43ff54(object);
}

std::uint8_t __fastcall default_record_compact_value(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint16_t __fastcall default_record_palette_word(
    const void* record, void*) noexcept {
  return record_word_3d06(static_cast<const std::uint8_t*>(record));
}

void __cdecl default_copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  copy_bytes_47fcfd(source, destination, bytes);
}

void __cdecl default_grayscale_bitmap(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height) noexcept {
  grayscale_palette_bitmap_43087a(pixels, width, height);
}

void* __fastcall default_construct_resource(void* object, void*) noexcept {
  return clear_first_u32_and_return_4032b0(object);
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* object, void*) noexcept {
  return destroy_action_record_4032d0(object);
}

void __fastcall default_refresh_map(void* object, void*) noexcept {
  refresh_map_region_453b13(object, nullptr);
}

void __cdecl default_offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t flag) noexcept {
  render_offset_text_41ecf8(
      left, top, right, bottom, width, offset, surface_mode, text, flag);
}

void __cdecl default_draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  draw_splash_text_41e9b4(
      rectangle, half_width, height, text, center, top_left, length);
}

void __fastcall default_set_deadline(
    void* object, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_403340(object, nullptr, amount);
}

void* __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_extent_pointer_47fa40(object, offset, first, count)));
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

void __fastcall default_set_text_state(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_shadow(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(cursor), value);
}

void __fastcall default_set_text_color(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_tail(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    void* cursor, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(cursor), x, y);
}

std::uintptr_t __fastcall default_pointer_self(
    const void* object, void*) noexcept {
  return pointer_self_45f710(object);
}

std::uint32_t __fastcall default_mode(const void* object, void*) noexcept {
  return field_u32_455d83(object);
}

std::uint32_t __fastcall default_width(const void* object, void*) noexcept {
  return field_u32_455e44(object);
}

std::uint32_t __fastcall default_height(const void* object, void*) noexcept {
  return field_u32_455e6b(object);
}

ItemCardOverlayDependencies overlay_dependencies = {
    &default_construct_resource,
    &default_destroy_resource,
    &default_refresh_map,
    &retain_render_frame_41e5db,
    &default_offset_text,
    &configure_selected_secondary_surface_47d239,
    &default_draw_text,
    &release_render_frame_41e5f6,
    &default_set_deadline,
    &wait_for_timing_42c4e0,
    &default_lookup_container,
    &draw_surface_bitmap_47e09b,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_clipped_line_47d4be,
    &default_open_resource,
    &default_decode_resource,
    &close_owned_handle_4192c5,
    &draw_map_offset_bitmap_451913,
    &default_set_text_state,
    &default_set_text_shadow,
    &default_set_text_color,
    &default_set_text_tail,
    &default_move_text,
    &default_pointer_self,
    &draw_formatted_text_40faa0,
    &run_cursor_hold_iterations_42c646,
    &draw_dialog_bitmap,
    &draw_dialog_record_surface,
    &default_record_state_is_zero,
    &default_record_compact_value,
    &default_record_palette_word,
    &unsigned_saturating_subtract_47fa9e,
    &default_copy_bytes,
    &default_grayscale_bitmap,
};

ItemCardOffsetBitmapDependencies offset_dependencies = {
    &default_mode,
    &default_width,
    &default_height,
    &calculate_selected_surface_clip_47d281,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_bitmap_47e09b,
};

void draw_card(
    ItemCardOverlayDependencies& hooks, void* resource,
    std::int32_t half_width, std::int32_t x, std::int32_t y,
    std::uint8_t slot) noexcept {
  hooks.set_deadline_403340(timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();

  for (std::uint32_t index = 0U; index < 5U; ++index) {
    const auto* const tile = static_cast<const std::uint8_t*>(
        hooks.lookup_container_47fa40(
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(kTextureContainer4aeb50)),
            nullptr, kCardTileOffset, 0U, 4U));
    hooks.draw_bitmap_47e09b(
        static_cast<std::int32_t>(x + static_cast<std::int32_t>(index * 0x30U)),
        y, 0x30U, 0x30, tile);
  }

  for (std::uint32_t index = 0U; index < 3U; ++index) {
    hooks.configure_primary_surface_47d1f1(
        4U, 0x83U + index * 2U, 0U);
    hooks.draw_line_47d4be(
        static_cast<std::int32_t>(x + static_cast<std::int32_t>(index)),
        static_cast<std::int32_t>(
            y + 0x30 + static_cast<std::int32_t>(index)),
        half_width + 0x78,
        static_cast<std::int32_t>(
            y + 0x30 + static_cast<std::int32_t>(index)), 0xFFFFU);
    hooks.draw_line_47d4be(
        half_width + 0x78 + static_cast<std::int32_t>(index), y + static_cast<std::int32_t>(index),
        half_width + 0x78 + static_cast<std::int32_t>(index), y + 0x32,
        0xFFFFU);
  }

  hooks.configure_primary_surface_47d1f1(4U, 0x80U, 0U);
  hooks.draw_line_47d4be(x, y - 1, half_width + 0x78, y - 1, 0xFFFFU);
  hooks.draw_line_47d4be(
      half_width - 0x79, y - 1, half_width - 0x79, y + 0x30, 0xFFFFU);

  (void)hooks.open_resource_41fb35(resource, nullptr, kItemResource);
  auto* const icon = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kImageContainer4ae4c8)),
      nullptr, kIconOffset, 0U, 4U);
  (void)hooks.decode_resource_41fc89(
      resource, nullptr, static_cast<std::int32_t>(slot), icon);
  (void)hooks.close_resource_4192c5(
      static_cast<std::uint32_t*>(resource));

  auto* const icon_for_draw = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kImageContainer4ae4c8)),
      nullptr, kIconOffset, 0U, 4U);
  hooks.draw_offset_bitmap_451913(
      half_width - 0x68, y + 8, 0x20U, 0x20,
      static_cast<const std::uint8_t*>(icon_for_draw), 4U);

  auto* const text_cursor = static_cast<void*>(&fixed_text_layout_cursor_492f38());
  hooks.set_text_state_40ed36(text_cursor, nullptr, 4U);
  hooks.set_text_shadow_40ed0a(text_cursor, nullptr, 0U);
  hooks.set_text_color_40ec84(text_cursor, nullptr, 0xACU);
  hooks.set_text_tail_40ecbc(text_cursor, nullptr, 0U);
  hooks.move_text_40ebd7(
      text_cursor, nullptr,
      static_cast<std::uint32_t>(x / 8 + 10), static_cast<std::uint32_t>(y + 0x10));

  const auto record_address = static_cast<std::uintptr_t>(
      kItemRecordBase + static_cast<std::uint32_t>(slot) * 0x19U);
  const auto* const record = reinterpret_cast<const std::uint8_t*>(
      hooks.pointer_self_45f710(
          reinterpret_cast<const void*>(record_address), nullptr));
  hooks.draw_formatted_text_40faa0(
      text_cursor, record);

  hooks.release_frame_41e5f6();
}

}  // namespace

ItemCardOverlayDependencies& item_card_overlay_dependencies() noexcept {
  return overlay_dependencies;
}

void reset_item_card_overlay_dependencies() noexcept {
  overlay_dependencies = {
      &default_construct_resource,
      &default_destroy_resource,
      &default_refresh_map,
      &retain_render_frame_41e5db,
      &default_offset_text,
      &configure_selected_secondary_surface_47d239,
      &default_draw_text,
      &release_render_frame_41e5f6,
      &default_set_deadline,
      &wait_for_timing_42c4e0,
      &default_lookup_container,
      &draw_surface_bitmap_47e09b,
      &configure_selected_primary_surface_47d1f1,
      &draw_surface_clipped_line_47d4be,
      &default_open_resource,
      &default_decode_resource,
      &close_owned_handle_4192c5,
      &draw_map_offset_bitmap_451913,
      &default_set_text_state,
      &default_set_text_shadow,
      &default_set_text_color,
      &default_set_text_tail,
      &default_move_text,
      &default_pointer_self,
      &draw_formatted_text_40faa0,
      &run_cursor_hold_iterations_42c646,
      &draw_dialog_bitmap,
      &draw_dialog_record_surface,
      &default_record_state_is_zero,
      &default_record_compact_value,
      &default_record_palette_word,
      &unsigned_saturating_subtract_47fa9e,
      &default_copy_bytes,
      &default_grayscale_bitmap,
  };
}

ItemCardOffsetBitmapDependencies&
item_card_offset_bitmap_dependencies() noexcept {
  return offset_dependencies;
}

void reset_item_card_offset_bitmap_dependencies() noexcept {
  offset_dependencies = {
      &default_mode,
      &default_width,
      &default_height,
      &calculate_selected_surface_clip_47d281,
      &configure_selected_primary_surface_47d1f1,
      &draw_surface_bitmap_47e09b,
  };
}

void __cdecl draw_map_offset_bitmap_451913(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  auto& hooks = offset_dependencies;
  auto* const camera = window_layout_object_4b4250();
  const auto inset = hooks.mode_455d83(camera, nullptr) == 0U
      ? 0x28 : 0x38;
  hooks.set_clip_47d281(
      0, static_cast<std::int32_t>(inset),
      as_i32(hooks.width_455e44(camera, nullptr)),
      wrapping_add(
          static_cast<std::int32_t>(inset),
          hooks.height_455e6b(camera, nullptr)));
  hooks.configure_surface_47d1f1(surface_state, 0U, 0U);
  hooks.draw_bitmap_47e09b(x, y, width, height, bitmap);
  hooks.configure_surface_47d1f1(0U, 0U, 0U);
}

void __fastcall render_item_card_overlay_44b046(
    void*, void*, ItemCardRectangle* rectangle,
    std::int32_t width, const std::uint8_t* slot_ids) noexcept {
  auto& hooks = overlay_dependencies;
  alignas(4) std::array<std::uint8_t, 0x104> resource{};
  (void)hooks.construct_resource_4032b0(resource.data(), nullptr);

  std::uint8_t valid_slots = 0U;
  for (std::uint32_t index = 0U; index < 3U; ++index) {
    if (slot_ids[index] != 0xFFU) ++valid_slots;
  }

  if (valid_slots != 0U) {
    hooks.refresh_map_453b13(window_layout_object_4b4250(), nullptr);

    const auto width_times_four = as_u32(width) * 4U;
    rectangle->top = as_i32(as_u32(rectangle->top) - width_times_four);
    rectangle->bottom = as_i32(as_u32(rectangle->bottom) - width_times_four);

    hooks.retain_frame_41e5db();
    hooks.offset_text_41ecf8(
        rectangle->left, rectangle->top, rectangle->right,
        rectangle->bottom, width, 2U, 0x3AU, kTitle, 1U);
    hooks.offset_text_41ecf8(
        rectangle->left, rectangle->top, rectangle->right,
        rectangle->bottom, width, 1U, 0x37U, kTitle, 1U);
    hooks.configure_secondary_surface_47d239(4U, 0x12U, 0U);
    hooks.draw_text_41e9b4(
        reinterpret_cast<const std::int32_t*>(rectangle), width / 2,
        width, kTitle, 1U, 0U, 0U);
    hooks.release_frame_41e5f6();

    rectangle->bottom = wrapping_add(rectangle->bottom, as_u32(width) * 2U);
    const auto half_width = wrapped_midpoint(rectangle->right, rectangle->left);
    const auto x = half_width - 0x78;
    auto y = wrapped_midpoint(rectangle->bottom, rectangle->top);
    if (valid_slots < 3U) y = wrapping_add(y, 0x60U);

    for (std::uint32_t index = 0U; index < 3U; ++index) {
      if (slot_ids[index] == 0xFFU) continue;
      draw_card(hooks, resource.data(), half_width, x, y, slot_ids[index]);
      y = wrapping_add(y, 0x60U);
    }

    hooks.set_deadline_403340(
        timing_deadline_object_4b1b18(), nullptr, 0x14U);
    hooks.wait_42c4e0();
    hooks.delay_42c646(0x1EU);
  }

  (void)hooks.destroy_resource_4032d0(
      reinterpret_cast<std::uint32_t*>(resource.data()), nullptr);
}

void __fastcall draw_centered_pause_text(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = overlay_dependencies;
  const auto left_edge = static_cast<std::int32_t>(load_u32(receiver, 0x68U));
  const auto right_edge = static_cast<std::int32_t>(load_u32(receiver, 0x6CU));
  const auto top_edge = static_cast<std::int32_t>(load_u32(receiver, 0x70U));
  const auto bottom_edge = static_cast<std::int32_t>(load_u32(receiver, 0x74U));
  const auto left = wrapping_add(
      wrapping_subtract(left_edge, 0x78U),
      as_i32((as_u32(right_edge) - as_u32(left_edge)) >> 1U));
  const auto right = wrapping_add(left, 0xF0U);
  const auto top = wrapping_add(
      wrapping_subtract(top_edge, 0x30U),
      as_i32((as_u32(bottom_edge) - as_u32(top_edge)) >> 1U));
  const auto bottom = wrapping_add(top, 0x60U);
  const std::array<std::int32_t, 4> rectangle{
      left, top, right, bottom};
  const auto* const text = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(kPauseLabelText48e0f4));

  hooks.retain_frame_41e5db();
  hooks.offset_text_41ecf8(
      left, top, right, bottom, 0x60, 3U, 0x1FU, text, 0U);
  hooks.offset_text_41ecf8(
      left, top, right, bottom, 0x60, 2U, 0x18U, text, 0U);
  hooks.offset_text_41ecf8(
      left, top, right, bottom, 0x60, 1U, 0x15U, text, 0U);
  hooks.configure_secondary_surface_47d239(4U, 0x12U, 0U);
  hooks.draw_text_41e9b4(
      rectangle.data(), 0x30, 0x60, text, 0U, 1U, 0U);
  hooks.release_frame_41e5f6();
}

void __fastcall restore_pause_screen(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = overlay_dependencies;
  auto* const back_record =
      static_cast<std::uint8_t*>(receiver) + 0x30U;
  auto* const front_record = static_cast<std::uint8_t*>(receiver) + 4U;

  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();
  hooks.configure_primary_surface_47d1f1(4U, 0x1FU, 0U);
  auto* const backdrop = static_cast<const std::uint8_t*>(
      hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(kPauseBackdropContainer4aab68)),
          nullptr, 0U, 0U, 4U));
  hooks.draw_bitmap_47e09b(
      static_cast<std::int32_t>(load_u32(receiver, 0x68U)),
      static_cast<std::int32_t>(load_u32(receiver, 0x70U)),
      0x270U, 0x180, backdrop);
  hooks.draw_dialog_bitmap(receiver, nullptr, back_record, 1U);
  hooks.draw_dialog_bitmap(receiver, nullptr, front_record, 0U);
  hooks.release_frame_41e5f6();

  draw_centered_pause_text(receiver, nullptr);

  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();
  hooks.draw_dialog_bitmap(receiver, nullptr, back_record, 1U);
  hooks.draw_dialog_bitmap(receiver, nullptr, front_record, 0U);
  hooks.release_frame_41e5f6();
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x0AU);
  hooks.wait_42c4e0();
}

void __fastcall draw_pause_record_transition(
    void* receiver, void* unused_edx,
    std::uint32_t front_record_requested) noexcept {
  (void)unused_edx;
  auto& hooks = overlay_dependencies;
  auto* const front_record = static_cast<std::uint8_t*>(receiver) + 4U;
  auto* const back_record = static_cast<std::uint8_t*>(receiver) + 0x30U;

  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();

  auto* const selected_record =
      front_record_requested != 0U ? front_record : back_record;
  const auto record_extent = load_u32(selected_record, 0x24U);
  const auto inset = record_extent == 0x60U ? 0U : 0x10U;
  const auto x = load_u32(selected_record, 0x20U) - inset;
  const auto y = load_u32(receiver, 0x80U) - inset;

  const auto lookup = [&](std::uint32_t offset) {
    return static_cast<std::uint8_t*>(hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(kImageContainer4ae4c8)),
        nullptr, offset, 0U, 4U));
  };
  auto* const destination = lookup(0x18000U);
  auto* const source = lookup(
      front_record_requested != 0U ? 0x20000U : 0x1C000U);
  hooks.copy_bytes(source, destination, 0x4000U);
  hooks.grayscale_bitmap(
      lookup(0x18000U), static_cast<std::int32_t>(record_extent),
      static_cast<std::int32_t>(record_extent));

  hooks.draw_bitmap_47e09b(
      static_cast<std::int32_t>(load_u32(receiver, 0x68U)),
      static_cast<std::int32_t>(load_u32(receiver, 0x70U)),
      0x270U, 0x180,
      static_cast<const std::uint8_t*>(hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(kPauseBackdropContainer4aab68)),
          nullptr, 0U, 0U, 4U)));

  if (front_record_requested != 0U) {
    hooks.draw_dialog_record_surface(receiver, nullptr, 0U, 1U);
    hooks.draw_dialog_bitmap(receiver, nullptr, back_record, 1U);
    blit_clamped_dialog_bitmap(
        receiver, nullptr, static_cast<std::int32_t>(x),
        static_cast<std::int32_t>(y), record_extent,
        static_cast<std::int32_t>(record_extent), lookup(0x18000U),
        front_record);

    const auto record_state = load_u32(back_record, 4U);
    if (hooks.record_state_is_zero(
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(record_state)), nullptr) != 0U) {
      const auto first = hooks.record_compact_value(
          *reinterpret_cast<const void* const*>(back_record), nullptr);
      const auto second = hooks.record_compact_value(
          *reinterpret_cast<const void* const*>(front_record), nullptr);
      std::uint32_t comparison_width = 0U;
      if (first < second) {
        const auto width = (static_cast<std::uint32_t>(second) - first) * 8U + 0x20U;
        comparison_width = width <= 0xC8U ? width : 0xC8U;
      } else {
        const auto amount =
            (static_cast<std::uint32_t>(first) - second) * 4U;
        comparison_width = hooks.saturating_subtract(0x20U, amount);
        if (comparison_width < 10U) {
          comparison_width = 10U;
        } else {
          comparison_width = hooks.saturating_subtract(0x20U, amount);
        }
      }
      store_u32(receiver, 0x84U, comparison_width);

      if (hooks.record_palette_word(
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(0x00492F90U)), nullptr) ==
          load_u32(front_record, 8U)) {
        store_u32(receiver, 0x84U, comparison_width << 1U);
      }
    }
  } else {
    hooks.draw_dialog_record_surface(receiver, nullptr, 1U, 1U);
    hooks.draw_dialog_bitmap(receiver, nullptr, front_record, 1U);
    blit_clamped_dialog_bitmap(
        receiver, nullptr, static_cast<std::int32_t>(x),
        static_cast<std::int32_t>(y), record_extent,
        static_cast<std::int32_t>(record_extent), lookup(0x18000U),
        back_record);
  }

  hooks.release_frame_41e5f6();
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_42c4e0();
}

}  // namespace caocao::native
