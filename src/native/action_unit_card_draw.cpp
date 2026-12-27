#include <caocao/native/action_unit_card_draw.hpp>

#include <caocao/native/action_gauge_render.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_value_record_draw.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_region_configure.hpp>
#include <caocao/native/map_selection_clamp.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstddef>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <bit>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kBitmapContainer = 0x004AEB50U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kTextState = 0x00492F38U;
constexpr std::uintptr_t kTimerState = 0x004B1B18U;
constexpr std::uintptr_t kClassTextTable = 0x0048BEA8U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kActionStride = 0x48U;
constexpr std::uintptr_t kNameFormat = 0x0048E2A4U;
constexpr std::uintptr_t kActionFormat = 0x0048E2A8U;
constexpr std::uintptr_t kClassFormat = 0x0048E2B0U;

const std::uint8_t* text_format(std::uintptr_t address) noexcept {
  return reinterpret_cast<const std::uint8_t*>(address);
}

std::uint32_t __fastcall default_zero(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return byte_is_zero(record);
}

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

std::uint8_t __fastcall default_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return byte_if_at_most_three(record);
}

std::uint32_t __fastcall default_camera_x(
    const void* camera, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_x_slot_1(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_y_slot_1(camera);
}

std::uint32_t __fastcall default_attack_value(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_movement_value(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_movement_value(record);
}

void __fastcall default_text_state(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_surface_state(
      static_cast<TextLayoutCursor*>(object)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_shadow(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(object), value);
}

void __fastcall default_color(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_surface_color(
      static_cast<TextLayoutCursor*>(object)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_tail(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_surface_tail_color(
      static_cast<TextLayoutCursor*>(object)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_shadow_index(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_text_shadow_index(*static_cast<TextLayoutCursor*>(object), value);
}

void __fastcall default_move(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  (void)unused_edx;
  move_text_to(*static_cast<TextLayoutCursor*>(object), x, y);
}

std::uint8_t* __fastcall default_name(
    const std::uint32_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return copy_selected_record_nondigits(record);
}

std::uint8_t __fastcall default_byte_2c(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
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

void __cdecl default_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  va_end(arguments);
  draw_formatted_text(ignored, format, value);
}

void __fastcall default_deadline(
    void* timer, void* unused_edx, std::uint32_t amount) noexcept {
  (void)unused_edx;
  set_timing_deadline_default_set_deadline(timer, nullptr, amount);
}

void __fastcall default_store(void* map, void* unused_edx,
                              std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_default_store_state(map, value);
}

std::uint32_t __fastcall default_lookup(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer(
      container, offset, first_index, count);
}

void __cdecl default_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

const ActionUnitCardDrawDependencies kDefaults = {
    &default_zero,
    &default_class,
    &default_coordinates,
    &default_state,
    &clamp_map_selection,
    &default_camera_x,
    &default_camera_y,
    &default_attack_value,
    &default_movement_value,
    &default_text_state,
    &default_shadow,
    &default_tail,
    &default_color,
    &default_shadow_index,
    &default_move,
    &default_name,
    &default_byte_2c,
    &default_action_class,
    &default_class_text,
    &default_text,
    &retain_render_frame,
    &release_render_frame,
    &default_deadline,
    &wait_for_timing,
    &configure_map_region,
    &default_store,
    &resolve_map_cursor,
    &prepare_map_origin_motion,
    &refresh_map_state,
    &default_lookup,
    &capture_surface_bitmap,
    &default_bitmap,
    &draw_map_offset_bitmap,
    &render_action_gauge,
    &draw_action_value_record,
};

ActionUnitCardDrawDependencies dependencies = kDefaults;

std::uint32_t* unit_record(std::uint32_t unit_index) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      kUnitRecords + (unit_index & 0xFFU) * kUnitStride);
}

std::uint8_t* action_record(std::uint32_t class_id) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      kActionRecords + class_id * kActionStride);
}

std::uint32_t signed_quarter(std::int32_t value) noexcept {
  return static_cast<std::uint32_t>(value / 4);
}

std::int32_t native_floor_divide_by_eight(std::uint32_t value) noexcept {
  const auto signed_value = std::bit_cast<std::int32_t>(value);
  return (signed_value + ((signed_value >> 31) & 7)) >> 3;
}

std::uint32_t shadow_for_state(std::uint8_t state) noexcept {
  switch (state) {
    case 1U: return 0xADU;
    case 2U:
    case 3U: return 0xACU;
    default: return 0x1FU;
  }
}

}  // namespace

ActionUnitCardDrawDependencies&
action_unit_card_draw_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_card_draw_dependencies() noexcept {
  dependencies = kDefaults;
}

void __cdecl draw_action_unit_card(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept {
  if (attack_delta == 0 && movement_delta == 0 && secondary_delta == 0U &&
      first_extra == 0U && second_extra == 0U) {
    return;
  }

  auto& hooks = action_unit_card_draw_dependencies();
  auto* const unit = unit_record(unit_index);
  const auto blank = hooks.record_byte_5_is_zero(unit, nullptr);
  if (blank != 0U) {
    hooks.draw_special(
        unit_index, static_cast<std::uint8_t>(mode), attack_delta,
        movement_delta, secondary_delta,
        first_extra, second_extra, delayed);
    return;
  }

  auto* const action = action_record(hooks.class_id(unit, nullptr));
  const auto packed = *reinterpret_cast<const std::uint16_t*>(
      hooks.coordinates_render_campaign_transition_second_page(unit, nullptr));
  const auto second_blank =
      hooks.record_byte_5_is_zero(unit, nullptr);
  std::uint16_t clamped = 0U;
  (void)hooks.clamp_coordinates(
      &clamped, packed, 4U,
      static_cast<std::uint8_t>((second_blank != 0U ? 1U : 0U) + 2U),
      static_cast<std::uint8_t>(mode));
  const auto* const cells = reinterpret_cast<const std::uint8_t*>(&clamped);

  auto* const map = reinterpret_cast<void*>(kMapState);
  auto* const text = reinterpret_cast<void*>(kTextState);
  const auto pixel_x =
      hooks.camera_x_action_panel_main_render_dependencies(map, nullptr) +
      static_cast<std::uint32_t>(cells[0]) * 0x30U;
  const auto x = native_floor_divide_by_eight(pixel_x) + 1;
  auto y = static_cast<std::int32_t>(
      hooks.camera_y_action_panel_main_render_dependencies(map, nullptr) +
      static_cast<std::uint32_t>(cells[1]) * 0x30U);

  hooks.retain_frame();
  hooks.configure_map_region(
      map, nullptr, cells[0], cells[1], 4U, 2U);
  hooks.store_map_state(map, nullptr, 1U);
  hooks.resolve_map_cursor(
      map, nullptr, reinterpret_cast<const std::uint8_t*>(&packed));

  const auto shadow_index = shadow_for_state(
      hooks.record_state_action_unit_card_draw_dependencies(unit, nullptr));
  hooks.set_text_state(text, nullptr, 4U);
  hooks.set_shadow_enabled(text, nullptr, 1U);
  hooks.set_tail_color(text, nullptr, 0U);
  hooks.set_color(text, nullptr, 0x12U);
  hooks.set_shadow_index(text, nullptr, shadow_index);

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
      hooks.action_byte_2c(action, nullptr));

  hooks.move_text(
      text, nullptr, static_cast<std::uint32_t>(x + 0x0E),
      static_cast<std::uint32_t>(y));
  const auto class_index = hooks.action_class_action_unit_card_draw_dependencies(unit, nullptr);
  hooks.draw_text_draw_action_value_record(
      text, text_format(kClassFormat),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          hooks.class_text(class_index))));

  const auto icon = [&](std::uint32_t offset, std::int32_t y_offset) {
    const auto bitmap = hooks.lookup_draw_action_value_record(
        reinterpret_cast<void*>(kBitmapContainer), nullptr, offset, 0U, 4U);
    hooks.draw_map_bitmap(
        x * 8 + 8, y + y_offset, 0x18U, 0x18,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)), 4U);
  };
  icon(0x180U, 0x20);
  icon(0x3C0U, 0x38);

  const auto base_bitmap = hooks.lookup_draw_action_value_record(
      reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
  hooks.capture_bitmap(
      x * 8 + 0x28, y + 0x20, 0x98U, 0x30,
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(base_bitmap)));
  hooks.render_gauge(
      0U, x * 8 + 0x28, y + 0x20, action,
      hooks.attack_value(unit, nullptr));
  hooks.render_gauge(
      1U, x * 8 + 0x28, y + 0x38, action,
      hooks.movement_value(unit, nullptr));
  hooks.release_frame();

  if (attack_delta != 0 || movement_delta != 0) {
    const auto attack_quarter = signed_quarter(attack_delta);
    const auto movement_quarter = signed_quarter(movement_delta);
    for (std::int32_t frame = 4; frame >= 0; --frame) {
      hooks.set_deadline(
          reinterpret_cast<void*>(kTimerState), nullptr, 1U);
      hooks.wait_animate_action_unit_frames();
      hooks.retain_frame();
      const auto bitmap = hooks.lookup_draw_action_value_record(
          reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
      hooks.draw_bitmap_draw_map_viewport_border(
          x * 8 + 0x28, y + 0x20, 0x98U, 0x30,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(bitmap)));
      const auto tick = static_cast<std::uint32_t>(frame);
      const auto rendered_attack =
          hooks.attack_value(unit, nullptr) -
          static_cast<std::uint32_t>(attack_delta) +
          attack_quarter * tick;
      hooks.render_gauge(
          0U, x * 8 + 0x28, y + 0x20, action,
          rendered_attack);
      const auto rendered_movement =
          hooks.movement_value(unit, nullptr) -
          static_cast<std::uint32_t>(movement_delta) +
          movement_quarter * tick;
      hooks.render_gauge(
          1U, x * 8 + 0x28, y + 0x38, action,
          rendered_movement);
      if (readable_runtime_trace_enabled()) {
        std::fprintf(
            stderr,
            "action-card-frame unit=%lu mode=%lu frame=%ld attack=%lu "
            "movement=%lu\n",
            static_cast<unsigned long>(unit_index),
            static_cast<unsigned long>(mode),
            static_cast<long>(frame),
            static_cast<unsigned long>(rendered_attack),
            static_cast<unsigned long>(rendered_movement));
        std::fflush(stderr);
      }
      hooks.release_frame();
    }
  }

  hooks.set_shadow_enabled(text, nullptr, 0U);
  hooks.set_deadline(
      reinterpret_cast<void*>(kTimerState), nullptr,
      delayed == 0 ? 4U : 8U);
  hooks.wait_animate_action_unit_frames();
  hooks.prepare_map(map, nullptr);
  hooks.refresh_map_action_unit_card_draw_dependencies(map, nullptr);
}

}  // namespace caocao::native
