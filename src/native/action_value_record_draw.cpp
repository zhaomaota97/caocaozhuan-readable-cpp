#include <caocao/native/action_value_record_draw.hpp>

#include <caocao/native/action_gauge_render.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_region_configure.hpp>
#include <caocao/native/map_selection_clamp.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>

#include <bit>
#include <cstddef>
#include <cstdarg>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kBitmapContainer = 0x004AEB50U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kTextState = 0x00492F38U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kClassTextTable = 0x0048BEA8U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

const std::uint8_t* text_format(std::uintptr_t address) noexcept {
  return reinterpret_cast<const std::uint8_t*>(address);
}

constexpr std::uintptr_t kNameFormat = 0x0048E274U;
constexpr std::uintptr_t kActionFormat = 0x0048E278U;
constexpr std::uintptr_t kClassFormat = 0x0048E280U;
constexpr std::uintptr_t kFirstClearFormat = 0x0048E284U;
constexpr std::uintptr_t kFirstValueFormat = 0x0048E288U;
constexpr std::uintptr_t kSecondClearFormat = 0x0048E28CU;
constexpr std::uintptr_t kSecondValueFormat = 0x0048E290U;
constexpr std::uintptr_t kFirstExtraClearFormat = 0x0048E294U;
constexpr std::uintptr_t kFirstExtraValueFormat = 0x0048E298U;
constexpr std::uintptr_t kSecondExtraClearFormat = 0x0048E29CU;
constexpr std::uintptr_t kSecondExtraValueFormat = 0x0048E2A0U;

std::uint32_t __fastcall default_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

std::uintptr_t __fastcall default_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_default_coordinates(record);
}

std::uint8_t __fastcall default_value_action_value_record_draw_slot_1(
    const void* record, void* unused_edx, std::uint32_t index) noexcept {
  (void)unused_edx;
  return record_triple_2e(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_value_action_value_record_draw_slot_2(
    const void* record, void* unused_edx, std::uint32_t index) noexcept {
  (void)unused_edx;
  return record_triple_30(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_byte_2d(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2d(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_byte_2c(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __fastcall default_name(
    const std::uint32_t* selector, void* unused_edx) noexcept {
  (void)unused_edx;
  return copy_selected_record_nondigits(selector);
}

std::uint8_t __fastcall default_action_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return action_record_class(record, nullptr);
}

const void* __cdecl default_class_text(std::uint32_t index) noexcept {
  std::uint32_t pointer = 0U;
  std::memcpy(&pointer,
              reinterpret_cast<const void*>(
                  kClassTextTable + (index & 0xFFU) * 4U),
              sizeof(pointer));
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(pointer));
}

std::uint32_t __fastcall default_camera_x(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_x_slot_1(object);
}

std::uint32_t __fastcall default_camera_y(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_y_slot_1(object);
}

std::uint32_t __fastcall default_attack_value(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(object);
}

std::uint32_t __fastcall default_movement_value(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_movement_value(object);
}

void __fastcall default_set_text_state(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_surface_state(
      static_cast<TextLayoutCursor*>(object)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(object), value);
}

void __fastcall default_set_color(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_surface_color(
      static_cast<TextLayoutCursor*>(object)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_index(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_shadow_index(*static_cast<TextLayoutCursor*>(object), value);
}

void __fastcall default_move_text(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  (void)unused_edx;
  move_text_to(*static_cast<TextLayoutCursor*>(object), x, y);
}

void __cdecl default_draw_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(format);
  if (address == 0x0048E284U || address == 0x0048E28CU ||
      address == 0x0048E294U || address == 0x0048E29CU) {
    draw_formatted_text(ignored, format);
    return;
  }
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  va_end(arguments);
  draw_formatted_text(ignored, format, value);
}

void __fastcall default_deadline(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  (void)unused_edx;
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __fastcall default_store_map(
    void* map, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_default_store_state(map, value);
}

std::uint32_t __fastcall default_lookup(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer(
      object, offset, first_index, count);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_draw_map_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(
      x, y, width, height, bitmap, surface_state);
}

const ActionValueRecordDrawDependencies kDefaultDependencies = {
    &default_class,
    &default_coordinates,
    &clamp_map_selection,
    &default_value_action_value_record_draw_slot_1,
    &default_value_action_value_record_draw_slot_2,
    &default_byte_2d,
    &default_byte_2c,
    &default_name,
    &default_action_class,
    &default_class_text,
    &default_camera_x,
    &default_camera_y,
    &default_attack_value,
    &default_movement_value,
    &default_set_text_state,
    &default_set_shadow_enabled,
    &default_set_color,
    &default_set_shadow_index,
    &default_move_text,
    &default_draw_text,
    &retain_render_frame,
    &release_render_frame,
    &default_deadline,
    &wait_for_timing,
    &configure_map_region,
    &default_store_map,
    &resolve_map_cursor,
    &prepare_map_origin_motion,
    &refresh_map_state,
    &render_action_gauge,
    &default_lookup,
    &capture_surface_bitmap,
    &default_draw_bitmap,
    &default_draw_map_bitmap,
};

ActionValueRecordDrawDependencies dependencies = kDefaultDependencies;

std::uint32_t* unit_record(std::uint32_t unit_index) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      kUnitRecords + (unit_index & 0xFFU) * kUnitRecordStride);
}

std::uint8_t* action_record(std::uint32_t class_id) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      kActionRecords + class_id * kActionRecordStride);
}

std::uint32_t signed_quarter(std::int32_t value) noexcept {
  return static_cast<std::uint32_t>(value / 4);
}

std::int32_t native_floor_divide_by_eight(std::uint32_t value) noexcept {
  const auto signed_value = std::bit_cast<std::int32_t>(value);
  return (signed_value + ((signed_value >> 31) & 7)) >> 3;
}

}  // namespace

ActionValueRecordDrawDependencies&
action_value_record_draw_dependencies() noexcept {
  return dependencies;
}

void reset_action_value_record_draw_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_action_value_record(
    std::uint32_t unit_index, std::uint8_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept {
  auto& hooks = action_value_record_draw_dependencies();
  auto* const unit = unit_record(unit_index);
  auto* const action = action_record(hooks.record_class(
      unit, nullptr));
  const auto packed = *reinterpret_cast<const std::uint16_t*>(
      hooks.coordinates_render_campaign_transition_second_page(unit, nullptr));
  std::uint16_t clamped = 0U;
  (void)hooks.clamp_coordinates(
      &clamped, packed, 4U, 3U, mode);
  const auto* const cells = reinterpret_cast<const std::uint8_t*>(&clamped);

  auto* const map = reinterpret_cast<void*>(kMapState);
  auto* const text = reinterpret_cast<void*>(kTextState);
  const auto camera_x = hooks.camera_x_action_panel_main_render_dependencies(map, nullptr);
  const auto camera_y = hooks.camera_y_action_panel_main_render_dependencies(map, nullptr);
  const auto pixel_x = static_cast<std::int32_t>(
      camera_x + static_cast<std::uint32_t>(cells[0]) * 0x30U);
  const auto pixel_y = static_cast<std::int32_t>(
      camera_y + static_cast<std::uint32_t>(cells[1]) * 0x30U);
  const auto x = native_floor_divide_by_eight(pixel_x) + 1;
  auto y = pixel_y;

  const bool first_present =
      (hooks.value_draw_action_value_record_slot_1(action, nullptr, 0U) & 0xFFU) != 0xFFU;
  const bool second_present =
      (hooks.value_draw_action_value_record_slot_1(action, nullptr, 1U) & 0xFFU) != 0xFFU;
  bool first_clear = false;
  bool second_clear = false;

  const auto record_2d = hooks.record_byte_2d(action, nullptr);
  if (record_2d == 0xFFU) {
    secondary_delta = 0U;
  } else {
    const auto current = hooks.record_byte_2d(action, nullptr);
    if (secondary_delta + current > 100U) {
      const auto limit_value =
          hooks.record_byte_2d(action, nullptr);
      secondary_delta = 100U - limit_value;
    }
  }

  if (!first_present) {
    first_clear = true;
    first_extra = 0U;
  } else {
    const auto probe = hooks.value_draw_action_value_record_slot_2(action, nullptr, 0U) & 0xFFU;
    if (probe == 0xFFU) {
      first_clear = true;
      first_extra = 0U;
    } else {
      const auto value = hooks.value_draw_action_value_record_slot_2(action, nullptr, 0U) & 0xFFU;
      if (first_extra + value > 100U) {
        const auto limit_value =
            hooks.value_draw_action_value_record_slot_2(action, nullptr, 0U) & 0xFFU;
        first_extra = 100U - limit_value;
      }
    }
  }

  if (!second_present) {
    second_clear = true;
    second_extra = 0U;
  } else {
    const auto probe = hooks.value_draw_action_value_record_slot_2(action, nullptr, 1U) & 0xFFU;
    if (probe == 0xFFU) {
      second_clear = true;
      second_extra = 0U;
    } else {
      const auto value = hooks.value_draw_action_value_record_slot_2(action, nullptr, 1U) & 0xFFU;
      if (second_extra + value > 100U) {
        const auto limit_value =
            hooks.value_draw_action_value_record_slot_2(action, nullptr, 1U) & 0xFFU;
        second_extra = 100U - limit_value;
      }
    }
  }

  hooks.retain_frame();
  hooks.configure_map_region(
      map, nullptr, cells[0], cells[1], 4U, 3U);
  hooks.store_map_state(map, nullptr, 1U);
  hooks.resolve_map_cursor(
      map, nullptr, reinterpret_cast<const std::uint8_t*>(&packed));
  hooks.set_text_state(text, nullptr, 4U);
  hooks.set_shadow_enabled(text, nullptr, 1U);
  hooks.set_color(text, nullptr, 0x12U);
  hooks.set_shadow_index(text, nullptr, 0x2AU);
  y += 8;
  hooks.move_text(
      text, nullptr, static_cast<std::uint32_t>(x),
      static_cast<std::uint32_t>(y));
  hooks.draw_text_draw_action_value_record(
      text, text_format(kNameFormat),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          hooks.action_name(unit, nullptr))));

  hooks.set_shadow_enabled(text, nullptr, 0U);
  hooks.set_shadow_index(text, nullptr, 0x1FU);
  hooks.move_text(
      text, nullptr, static_cast<std::uint32_t>(x + 9),
      static_cast<std::uint32_t>(y));
  hooks.draw_text_draw_action_value_record(
      text, text_format(kActionFormat),
      hooks.record_byte_2c(action, nullptr));
  hooks.move_text(
      text, nullptr, static_cast<std::uint32_t>(x + 0x0E),
      static_cast<std::uint32_t>(y));
  const auto class_index = hooks.action_class_action_unit_card_draw_dependencies(unit, nullptr);
  hooks.draw_text_draw_action_value_record(
      text, text_format(kClassFormat),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          hooks.class_text(class_index))));

  const auto icon = [&](std::uint32_t offset, std::int32_t offset_y) {
    const auto bitmap = hooks.lookup_draw_action_value_record(
        reinterpret_cast<void*>(kBitmapContainer), nullptr, offset, 0U, 4U);
    hooks.draw_map_bitmap(
        x * 8 + 8, y + offset_y, 0x18U, 0x18,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)), 4U);
  };
  icon(0x180U, 0x20);
  icon(0x3C0U, 0x38);
  icon(0x600U, 0x50);
  if (first_present) {
    const auto bitmap = hooks.lookup_draw_action_value_record(
        reinterpret_cast<void*>(kBitmapContainer), nullptr, 0x1A9C0U, 0U, 4U);
    hooks.draw_map_bitmap(
        x * 8 + 0x10, y + 0x70, 0x10U, 0x10,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)), 4U);
  }
  if (second_present) {
    const auto bitmap = hooks.lookup_draw_action_value_record(
        reinterpret_cast<void*>(kBitmapContainer), nullptr, 0x1AAC0U, 0U, 4U);
    hooks.draw_map_bitmap(
        x * 8 + 0x68, y + 0x70, 0x10U, 0x10,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)), 4U);
  }

  const auto base_bitmap = hooks.lookup_draw_action_value_record(
      reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
  hooks.capture_bitmap(
      x * 8 + 0x28, y + 0x20, 0x98U, 0x68,
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(base_bitmap)));
  hooks.render_gauge(
      0U, x * 8 + 0x28, y + 0x20, action,
      hooks.attack_value(unit, nullptr));
  hooks.render_gauge(
      1U, x * 8 + 0x28, y + 0x38, action,
      hooks.movement_value(unit, nullptr));
  hooks.render_gauge(
      2U, x * 8 + 0x28, y + 0x50, action,
      hooks.record_byte_2d(action, nullptr));

  hooks.set_shadow_enabled(text, nullptr, 0U);
  hooks.set_shadow_index(text, nullptr, 0x1FU);
  if (first_present) {
    hooks.move_text(
        text, nullptr, static_cast<std::uint32_t>(x + 5),
        static_cast<std::uint32_t>(y + 0x70));
    if (first_clear) {
      hooks.draw_text_draw_action_value_record(text, text_format(kFirstClearFormat));
    } else {
      hooks.draw_text_draw_action_value_record(
          text, text_format(kFirstValueFormat),
          hooks.value_draw_action_value_record_slot_2(action, nullptr, 0U) & 0xFFU);
    }
  }
  if (second_present) {
    hooks.move_text(
        text, nullptr, static_cast<std::uint32_t>(x + 0x10),
        static_cast<std::uint32_t>(y + 0x70));
    if (second_clear) {
      hooks.draw_text_draw_action_value_record(text, text_format(kSecondClearFormat));
    } else {
      hooks.draw_text_draw_action_value_record(
          text, text_format(kSecondValueFormat),
          hooks.value_draw_action_value_record_slot_2(action, nullptr, 1U) & 0xFFU);
    }
  }
  hooks.release_frame();

  const auto attack_quarter = signed_quarter(attack_delta);
  const auto movement_quarter = signed_quarter(movement_delta);
  const auto secondary_quarter = secondary_delta >> 2U;
  if (attack_delta != 0 || movement_delta != 0 || secondary_delta != 0U) {
    for (std::int32_t frame = 4; frame >= 0; --frame) {
      hooks.set_deadline(
          reinterpret_cast<void*>(kTimingState), nullptr, 1U);
      hooks.wait_animate_action_unit_frames();
      hooks.retain_frame();
      const auto bitmap = hooks.lookup_draw_action_value_record(
          reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
      hooks.draw_bitmap_draw_map_viewport_border(
          x * 8 + 0x28, y + 0x20, 0x98U, 0x48,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(bitmap)));
      const auto tick = static_cast<std::uint32_t>(frame);
      const auto attack_base = hooks.attack_value(unit, nullptr);
      hooks.render_gauge(
          0U, x * 8 + 0x28, y + 0x20, action,
          attack_base - static_cast<std::uint32_t>(attack_delta) +
              attack_quarter * tick);
      const auto movement_base = hooks.movement_value(unit, nullptr);
      hooks.render_gauge(
          1U, x * 8 + 0x28, y + 0x38, action,
          movement_base - static_cast<std::uint32_t>(movement_delta) +
              movement_quarter * tick);
      const auto secondary_base =
          hooks.record_byte_2d(action, nullptr);
      hooks.render_gauge(
          2U, x * 8 + 0x28, y + 0x50, action,
          static_cast<std::uint32_t>(secondary_base) + secondary_delta -
              secondary_quarter * tick);
      hooks.release_frame();
    }
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingState), nullptr, 4U);
    hooks.wait_animate_action_unit_frames();
  }

  hooks.set_shadow_enabled(text, nullptr, 0U);
  hooks.set_shadow_index(text, nullptr, 0x1FU);
  const auto first_extra_step = first_extra / 3U;
  const auto second_extra_step = second_extra / 3U;
  if (first_extra != 0U || second_extra != 0U) {
    for (std::int32_t frame = 3; frame >= 0; --frame) {
      hooks.set_deadline(
          reinterpret_cast<void*>(kTimingState), nullptr, 1U);
      hooks.wait_animate_action_unit_frames();
      hooks.retain_frame();
      const auto bitmap = hooks.lookup_draw_action_value_record(
          reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
      hooks.draw_bitmap_draw_map_viewport_border(
          x * 8 + 0x28, y + 0x68, 0x98U, 0x20,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(bitmap) + 0x2AC0U));
      const auto tick = static_cast<std::uint32_t>(frame);
      if (first_present) {
        hooks.move_text(
            text, nullptr, static_cast<std::uint32_t>(x + 5),
            static_cast<std::uint32_t>(y + 0x70));
        if (first_clear) {
          hooks.draw_text_draw_action_value_record(
              text, text_format(kFirstExtraClearFormat));
        } else {
          hooks.draw_text_draw_action_value_record(
              text, text_format(kFirstExtraValueFormat),
              static_cast<std::uint32_t>(
                  hooks.value_draw_action_value_record_slot_2(action, nullptr, 0U) & 0xFFU) +
                  first_extra - first_extra_step * tick);
        }
      }
      if (second_present) {
        hooks.move_text(
            text, nullptr, static_cast<std::uint32_t>(x + 0x10),
            static_cast<std::uint32_t>(y + 0x70));
        if (second_clear) {
          hooks.draw_text_draw_action_value_record(
              text, text_format(kSecondExtraClearFormat));
        } else {
          hooks.draw_text_draw_action_value_record(
              text, text_format(kSecondExtraValueFormat),
              static_cast<std::uint32_t>(
                  hooks.value_draw_action_value_record_slot_2(action, nullptr, 1U) & 0xFFU) +
                  second_extra - second_extra_step * tick);
        }
      }
      hooks.release_frame();
    }
  }

  hooks.set_shadow_enabled(text, nullptr, 0U);
  hooks.set_deadline(
      reinterpret_cast<void*>(kTimingState), nullptr,
      delayed == 0 ? 4U : 8U);
  hooks.wait_animate_action_unit_frames();
  hooks.prepare_map(map, nullptr);
  hooks.refresh_map_action_unit_card_draw_dependencies(map, nullptr);
}

}  // namespace caocao::native
