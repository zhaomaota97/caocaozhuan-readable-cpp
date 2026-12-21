#include <caocao/native/action_panel_main_render.hpp>

#include <caocao/native/action_display_delta.hpp>
#include <caocao/native/action_gauge_render.hpp>
#include <caocao/native/action_panel_text_render.hpp>
#include <caocao/native/action_priority.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_chance.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_status_render.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/combat_score.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_region_configure.hpp>
#include <caocao/native/map_selection_clamp.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kClassTextTable = 0x0048BEA8U;
constexpr std::uint32_t kTerrainTextTable = 0x0048BDB0U;
constexpr std::uint32_t kTextureContainer = 0x004AEB50U;
constexpr std::uint32_t kFirstIconOffset = 0x180U;
constexpr std::uint32_t kSecondIconOffset = 0x3C0U;

constexpr std::uint32_t kClassFormat = 0x0048E054U;
constexpr std::uint32_t kRecordByteFormat = 0x0048E058U;
constexpr std::uint32_t kStatusOwnedFormat = 0x0048E060U;
constexpr std::uint32_t kStatusValidFormat = 0x0048E064U;
constexpr std::uint32_t kStatusValueFormat = 0x0048E068U;
constexpr std::uint32_t kStatusShortFormat = 0x0048E06CU;
constexpr std::uint32_t kStatusLongFormat = 0x0048E074U;
constexpr std::uint32_t kTerrainNameFormat = 0x0048E07CU;
constexpr std::uint32_t kChanceFormat = 0x0048E080U;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t wrapping_add(std::uint32_t left,
                           std::uint32_t right) noexcept {
  return left + right;
}

std::int32_t native_divide_by_eight(std::uint32_t value) noexcept {
  const auto signed_value = std::bit_cast<std::int32_t>(value);
  return (signed_value + ((signed_value >> 31) & 7)) >> 3;
}

const void* native_text(std::uint32_t address) noexcept {
  std::uint32_t pointer = 0U;
  std::memcpy(&pointer,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(address)),
              sizeof(pointer));
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(pointer));
}

const std::uint8_t* native_format(std::uint32_t address) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

void __fastcall default_move_text(void* surface, void*, std::uint32_t x,
                                  std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(surface), x, y);
}

void __fastcall default_set_surface_state(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(surface), value);
}

void __fastcall default_set_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_tail_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

std::uint32_t __fastcall default_camera_x(const void* camera,
                                          void*) noexcept {
  return field_u32_451a4f(camera);
}

std::uint32_t __fastcall default_camera_y(const void* camera,
                                          void*) noexcept {
  return field_u32_451a60(camera);
}

std::uint8_t __fastcall default_record_byte_2c(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_record_byte_2d(
    const void* record, void*) noexcept {
  return record_byte_2d(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_item_condition(
    const void* record, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_item_value(
    const void* item_record, void*) noexcept {
  return field_u8_41dd70(item_record);
}

std::uint8_t __fastcall default_receiver_unit(
    const void* receiver, void*) noexcept {
  return field_u8_41c2b0(receiver);
}

std::uint32_t __fastcall default_receiver_state_is_zero(
    const void* receiver, void*) noexcept {
  return byte_is_zero_43ff54(receiver);
}

void __fastcall default_store_camera_state(
    void* camera, void*, std::uint32_t value) noexcept {
  store_u32_453e81(camera, value);
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

const void* __fastcall default_select_action_record(
    const void* receiver, void*) noexcept {
  return differential_action_record_4a1b68(
      read_field<std::uint32_t>(receiver, 0U));
}

const void* __cdecl default_unit_record(std::uint32_t unit_index) noexcept {
  return differential_unit_record_4b2c50(unit_index & 0xffU);
}

void* __cdecl default_camera() noexcept {
  std::size_t byte_count = 0U;
  return differential_global_object_4b4250(byte_count);
}

void __fastcall default_configure_map_region(
    void* camera, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  configure_map_region_453c17(camera, unused_edx, x, y, width, height);
}

const void* __cdecl default_class_text(std::uint32_t index) noexcept {
  return native_text(kClassTextTable + (index & 0xffU) * 4U);
}

const void* __cdecl default_terrain_text(std::uint32_t index) noexcept {
  return native_text(kTerrainTextTable + (index & 0xffU) * 4U);
}

std::uint32_t __cdecl default_predicate_449bac(
    std::uint32_t value) noexcept {
  return third_range_is_enabled_449bac(value);
}

std::uint32_t __cdecl default_predicate_449c55(
    std::uint32_t value) noexcept {
  return byte_in_27_2b_449c55(value);
}

std::uint32_t __cdecl default_predicate_449c7a(
    std::uint32_t value) noexcept {
  return byte_in_2c_2d_449c7a(value);
}

std::uint32_t __fastcall default_combat_score(
    const void* source_record, void*, const void* target_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept {
  return combat_score_43bc4b(source_record, nullptr, target_record,
                             probability_enabled, reduce_score);
}

std::uint32_t __fastcall default_relation_probability(
    const void* acting_record, void*, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept {
  return relation_probability_43b50d(
      acting_record, nullptr, swapped, enemy_record, action);
}

std::uint32_t __fastcall default_priority(
    const void* acting_record, void*, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept {
  return action_priority_43bfaa(
      acting_record, nullptr, target_record, target_action_record, action,
      deterministic);
}

std::uint32_t __fastcall default_action_score(
    const void* acting_record, void*, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept {
  return action_score_43b73f(
      acting_record, nullptr, swapped, enemy_record, action);
}

std::uint32_t __fastcall default_display_delta(
    const void* receiver, void*, std::uint32_t item_index) noexcept {
  return action_display_delta_43c42e(receiver, nullptr, item_index);
}

std::uint32_t __cdecl default_upgrade_availability(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept {
  return upgrade_action_availability_41c4e9(
      item_index, unit_index, suppress_errors);
}

std::uint32_t __fastcall default_receiver_byte_04_below_23(
    const void* receiver, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(receiver))
      ? 1U
      : 0U;
}

std::uint32_t __fastcall default_unit_chance(
    const void* unit_record, void*) noexcept {
  return unit_chance_stat_43f84d(unit_record, nullptr);
}

constexpr ActionPanelMainRenderDependencies kDefaultDependencies = {
    &default_select_action_record,
    &default_unit_record,
    &default_camera,
    &clamp_map_selection_44fc4b,
    &retain_render_frame_41e5db,
    &default_configure_map_region,
    &configure_selected_primary_surface_47d1f1,
    &default_camera_x,
    &default_camera_y,
    &default_move_text,
    &render_action_status_text_4403aa,
    &default_set_surface_state,
    &default_set_shadow_enabled,
    &default_set_color,
    &default_set_tail_color,
    &action_record_class_41df70,
    &default_class_text,
    &draw_formatted_text_40faa0,
    &default_record_byte_2c,
    &render_dual_action_gauge_450ed5,
    &render_action_gauge_45119f,
    &default_lookup_container,
    &draw_map_offset_bitmap_451913,
    &default_combat_score,
    &default_relation_probability,
    &default_predicate_449bac,
    &byte_equals_16_449c36,
    &default_predicate_449c55,
    &default_predicate_449c7a,
    &default_receiver_unit,
    &default_priority,
    &default_action_score,
    &action_value_43c548,
    &default_item_condition,
    &default_display_delta,
    &default_item_value,
    &default_upgrade_availability,
    &action_code_at_tile_435991,
    &default_receiver_state_is_zero,
    &default_record_byte_2d,
    &default_receiver_byte_04_below_23,
    &default_terrain_text,
    &default_unit_chance,
    &render_action_panel_secondary_text_440e89,
    &default_store_camera_state,
    &release_render_frame_41e5f6,
};

ActionPanelMainRenderDependencies dependencies = kDefaultDependencies;

void draw_bitmap_icon(ActionPanelMainRenderDependencies& hooks,
                      std::uint32_t x, std::uint32_t y,
                      std::uint32_t offset) noexcept {
  auto* const container = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(kTextureContainer));
  const auto bitmap = hooks.lookup_container_47fa40(
      container, nullptr, offset, 0U, 4U);
  hooks.draw_bitmap_451913(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
      0x18U, 0x18,
      static_cast<const std::uint8_t*>(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(bitmap))),
      4U);
}

void draw_text(ActionPanelMainRenderDependencies& hooks,
               const std::uint8_t* format) noexcept {
  hooks.draw_formatted_text_40faa0(nullptr, format);
}

void draw_text(ActionPanelMainRenderDependencies& hooks,
               const std::uint8_t* format, const void* value) noexcept {
  hooks.draw_formatted_text_40faa0(nullptr, format, value);
}

void draw_text(ActionPanelMainRenderDependencies& hooks,
               const std::uint8_t* format, std::uint32_t value) noexcept {
  hooks.draw_formatted_text_40faa0(nullptr, format, value);
}

}  // namespace

ActionPanelMainRenderDependencies&
action_panel_main_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_main_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_panel_4404bd(
    void* receiver, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  auto& hooks = action_panel_main_render_dependencies();
  const void* const action_record =
      hooks.select_action_record(receiver, nullptr);
  const void* const selected_unit = hooks.unit_record(unit_index);
  void* const camera = hooks.camera();

  std::uint16_t coordinates[2]{};
  hooks.clamp_selection(
      coordinates, read_field<std::uint16_t>(receiver, 6U), 4U, 2U,
      unit_index);
  const auto x = static_cast<std::uint8_t>(coordinates[0]);
  const auto y = static_cast<std::uint8_t>(coordinates[1]);

  hooks.retain_frame_41e5db();
  hooks.configure_map_region_453c17(camera, nullptr, x, y, 4U, 2U);
  hooks.configure_surface_47d1f1(0U, 0x12U, 0x1fU);

  const auto camera_x = wrapping_add(
      hooks.camera_x_451a4f(camera, nullptr),
      static_cast<std::uint32_t>(x) * 0x30U);
  const auto base_x = static_cast<std::uint32_t>(
      native_divide_by_eight(camera_x) + 1);
  const auto base_y = wrapping_add(
      hooks.camera_y_451a60(camera, nullptr),
      static_cast<std::uint32_t>(y) * 0x30U + 4U);
  const auto gauge_x = wrapping_add(base_x * 8U, 0x28U);
  const auto icon_x = wrapping_add(base_x * 8U, 8U);
  auto text_y = base_y;

  hooks.move_text_40ebd7(
      &fixed_text_layout_cursor_492f38(), nullptr, base_x, text_y);
  hooks.render_status_4403aa(receiver, nullptr, 1U);
  hooks.set_surface_state_40ed36(
      &fixed_text_layout_cursor_492f38(), nullptr, 4U);
  hooks.set_shadow_enabled_40ed0a(
      &fixed_text_layout_cursor_492f38(), nullptr, 0U);
  hooks.set_color_40ec84(
      &fixed_text_layout_cursor_492f38(), nullptr, 0x12U);
  hooks.set_tail_color_40ecbc(
      &fixed_text_layout_cursor_492f38(), nullptr, 0U);

  hooks.move_text_40ebd7(
      &fixed_text_layout_cursor_492f38(), nullptr,
      wrapping_add(base_x, 9U), text_y);
  const auto class_index = hooks.class_code_41df70(receiver, nullptr);
  draw_text(hooks, native_format(kClassFormat),
            hooks.class_text_48bea8(class_index));
  draw_text(hooks, native_format(kRecordByteFormat),
            static_cast<std::uint32_t>(
                hooks.record_byte_2c(action_record, nullptr)));

  std::uint32_t display_value = 0U;
  std::uint32_t result_value = 0U;
  const auto sent_value = read_field<std::uint32_t>(receiver, 0x10U);
  const auto spirit_value = read_field<std::uint32_t>(receiver, 0x14U);

  switch (mode) {
    case 0U:
      text_y = wrapping_add(text_y, 0x14U);
      hooks.render_single_gauge_45119f(
          0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          sent_value);
      break;
    case 1U:
      display_value = hooks.combat_score_43bc4b(
          selected_unit, nullptr, action_record, 0, 0);
      result_value = hooks.relation_probability_43b50d(
          receiver, nullptr, 1, selected_unit, selected_index);
      text_y = wrapping_add(text_y, 0x14U);
      hooks.render_dual_gauge_450ed5(
          0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          sent_value, wrapping_add(sent_value, 0U - display_value), 1U);
      break;
    case 2U: {
      if (hooks.predicate_449bac(selected_index) == 0U) {
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_single_gauge_45119f(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value);
      } else {
        const auto source_index = hooks.receiver_unit_41c2b0(
            receiver, nullptr);
        const void* const source_unit = hooks.unit_record(source_index);
        display_value = hooks.action_priority_43bfaa(
            selected_unit, nullptr, source_unit, action_record,
            selected_index, 1);
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_dual_gauge_450ed5(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value, wrapping_add(sent_value, 0U - display_value), 2U);
      }
      result_value = hooks.action_score_43b73f(
          receiver, nullptr, 1, selected_unit, selected_index);
      break;
    }
    case 3U:
      if (hooks.predicate_449c55(selected_index) == 0U) {
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_single_gauge_45119f(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value);
      } else {
        display_value = hooks.action_value_43c548(
            receiver, nullptr, selected_index, unit_index, 1);
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_dual_gauge_450ed5(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value, wrapping_add(sent_value, display_value), 3U);
      }
      result_value = hooks.action_score_43b73f(
          receiver, nullptr, 1, selected_unit, selected_index);
      break;
    case 4U: {
      const auto item_index = static_cast<std::uint32_t>(selected_index);
      const void* const item_record = reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(0x004A1140U) + item_index * 0x19U);
      const auto condition = hooks.item_condition_409540(
          item_record, nullptr);
      if (condition == 0x3fU) {
        display_value = hooks.display_delta_43c42e(
            receiver, nullptr, item_index);
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_dual_gauge_450ed5(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value, wrapping_add(sent_value, display_value), 4U);
      } else {
        display_value = hooks.item_value_41dd70(
            item_record, nullptr);
        text_y = wrapping_add(text_y, 0x14U);
        hooks.render_single_gauge_45119f(
            0U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
            sent_value);
      }
      const auto available = hooks.upgrade_availability_41c4e9(
          item_index, read_field<std::uint8_t>(receiver, 4U), 1);
      result_value = available != 0U ? 100U : 0U;
      break;
    }
    default:
      break;
  }

  draw_bitmap_icon(hooks, icon_x, text_y, kFirstIconOffset);

  if (mode == 0U || mode == 1U) {
    text_y = wrapping_add(text_y, 0x18U);
    hooks.render_single_gauge_45119f(
        1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
        spirit_value);
  } else if (mode == 2U) {
    if (hooks.predicate_449c36(selected_index) == 0U) {
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_single_gauge_45119f(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value);
    } else {
      const auto source_index = hooks.receiver_unit_41c2b0(
          receiver, nullptr);
      const void* const source_unit = hooks.unit_record(source_index);
      display_value = hooks.action_priority_43bfaa(
          selected_unit, nullptr, source_unit, action_record,
          selected_index, 1);
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_dual_gauge_450ed5(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value, wrapping_add(spirit_value, 0U - display_value), 2U);
    }
  } else if (mode == 3U) {
    if (hooks.predicate_449c7a(selected_index) == 0U) {
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_single_gauge_45119f(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value);
    } else {
      display_value = hooks.action_value_43c548(
          receiver, nullptr, selected_index, unit_index, 1);
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_dual_gauge_450ed5(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value, wrapping_add(spirit_value, display_value), 3U);
    }
  } else if (mode == 4U) {
    const auto item_index = static_cast<std::uint32_t>(selected_index);
    const void* const item_record = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(0x004A1140U) + item_index * 0x19U);
    const auto condition = hooks.item_condition_409540(
        item_record, nullptr);
    if (condition == 0x40U) {
      display_value = hooks.display_delta_43c42e(
          receiver, nullptr, item_index);
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_dual_gauge_450ed5(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value, wrapping_add(spirit_value, display_value), 4U);
    } else {
      text_y = wrapping_add(text_y, 0x18U);
      hooks.render_single_gauge_45119f(
          1U, gauge_x, static_cast<std::int32_t>(text_y), action_record,
          spirit_value);
    }
  }

  draw_bitmap_icon(hooks, icon_x, text_y, kSecondIconOffset);
  hooks.set_shadow_enabled_40ed0a(
      &fixed_text_layout_cursor_492f38(), nullptr, 0U);
  text_y = wrapping_add(text_y, 0x1bU);
  hooks.move_text_40ebd7(
      &fixed_text_layout_cursor_492f38(), nullptr, base_x, text_y);

  if (mode == 0U) {
    const auto action_code = hooks.action_code_435991(
        static_cast<const std::uint8_t*>(receiver) + 6U);
    hooks.move_text_40ebd7(
        &fixed_text_layout_cursor_492f38(), nullptr,
        wrapping_add(base_x, 1U), text_y);
    if (hooks.receiver_state_is_zero_43ff54(receiver, nullptr) != 0U) {
      hooks.set_color_40ec84(
          &fixed_text_layout_cursor_492f38(), nullptr, 0x12U);
      draw_text(hooks, native_format(kStatusOwnedFormat));
      hooks.move_text_40ebd7(
          &fixed_text_layout_cursor_492f38(), nullptr,
          wrapping_add(base_x, 6U), text_y);
      hooks.set_color_40ec84(
          &fixed_text_layout_cursor_492f38(), nullptr, 0x12U);
      if (hooks.record_byte_2d(action_record, nullptr) == 0xffU) {
        draw_text(hooks, native_format(kStatusValidFormat));
      } else {
        draw_text(hooks, native_format(kStatusValueFormat),
                  static_cast<std::uint32_t>(
                      hooks.record_byte_2d(action_record, nullptr)));
      }
      hooks.move_text_40ebd7(
          &fixed_text_layout_cursor_492f38(), nullptr,
          wrapping_add(base_x, 11U), text_y);
    } else if (hooks.receiver_byte_04_below_23_406710(
                   receiver, nullptr) != 0U) {
      hooks.set_color_40ec84(
          &fixed_text_layout_cursor_492f38(), nullptr, 0x24U);
      draw_text(hooks, native_format(kStatusShortFormat));
      hooks.move_text_40ebd7(
          &fixed_text_layout_cursor_492f38(), nullptr,
          wrapping_add(base_x, 11U), text_y);
    } else {
      hooks.set_color_40ec84(
          &fixed_text_layout_cursor_492f38(), nullptr, 0x35U);
      draw_text(hooks, native_format(kStatusLongFormat));
      hooks.move_text_40ebd7(
          &fixed_text_layout_cursor_492f38(), nullptr,
          wrapping_add(base_x, 11U), text_y);
    }

    hooks.set_color_40ec84(
        &fixed_text_layout_cursor_492f38(), nullptr, 0x53U);
    draw_text(hooks, native_format(kTerrainNameFormat),
              hooks.terrain_text_48bdb0(action_code));
    hooks.set_color_40ec84(
        &fixed_text_layout_cursor_492f38(), nullptr, 0x12U);
    const auto chance = hooks.unit_chance_43f84d(receiver, nullptr) * 10U;
    draw_text(hooks, native_format(kChanceFormat), chance);
  } else {
    hooks.secondary_text_440e89(
        static_cast<std::int32_t>(base_x),
        static_cast<std::int32_t>(text_y), display_value, result_value,
        mode, selected_index);
  }

  hooks.set_shadow_enabled_40ed0a(
      &fixed_text_layout_cursor_492f38(), nullptr, 0U);
  hooks.store_camera_state_453e81(camera, nullptr, 1U);
  hooks.release_frame_41e5f6();
}

}  // namespace caocao::native
