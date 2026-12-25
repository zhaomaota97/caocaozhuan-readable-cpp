#include <caocao/native/action_panel_update_sequence.hpp>

#include <caocao/native/action_panel_main_render.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_outline.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kItemRecords = 0x004AF4C0U;
constexpr std::uintptr_t kIncrementRecord = 0x004B3D08U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kItemStride = 0x46U;

void __fastcall configure_action_panel_map(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(map, nullptr, x, y);
}

void __fastcall update_action_panel_cursor(
    void* map, void*, const std::uint8_t* coordinate) noexcept {
  resolve_map_cursor(map, nullptr, coordinate);
}

std::uint32_t __fastcall default_mask(
    const void* receiver, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(receiver, mask);
}

void __fastcall default_reset(void* receiver, void*) noexcept {
  reset_forwarded_object(receiver, nullptr);
}

void __fastcall default_store(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_3(object, value);
}

std::uint8_t __fastcall default_variant(
    const std::uint32_t* action_record, void*) noexcept {
  return action_record_variant(action_record, nullptr);
}

void __fastcall display_action_panel_outline(
    void* map, void*, std::uint16_t coordinate, std::uint8_t value,
    std::uint32_t selection) noexcept {
  set_map_outline(
      static_cast<MapOutlineState*>(map), nullptr, coordinate, value,
      selection);
}

void __fastcall default_refresh_state(void* map, void*) noexcept {
  refresh_map_state(map, nullptr);
}

void __fastcall align_action_panel_map(
    void* map, void*, std::uint32_t unit_index,
    std::uint32_t selection) noexcept {
  align_camera_to_unit(map, nullptr, unit_index, selection);
}

void __fastcall select_action_panel_unit(
    void* map, void*, std::uint8_t unit_index) noexcept {
  mark_unit_outline(
      static_cast<MapOutlineState*>(map), nullptr, unit_index);
}

void __fastcall default_render(
    void* unit_record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  render_action_panel_default_render_slot_1(
      unit_record, nullptr, mode, unit_index, selected_index);
}

void __fastcall default_increment(std::uint8_t* record, void*) noexcept {
  increment_record_byte_05_mod8(record);
}

void __fastcall default_refresh_region(void* map, void*) noexcept {
  refresh_map_region_default_refresh_map(map, nullptr);
}

std::uint32_t __cdecl default_cursor_code() noexcept {
  return cursor_interaction_code();
}

void __cdecl default_delay(std::int32_t iterations) noexcept {
  run_cursor_hold_iterations(iterations);
}

void __fastcall close_action_panel_map(void* map, void*) noexcept {
  prepare_map_origin_motion(map, nullptr);
}

std::uint8_t __fastcall default_item_value(
    const void* item_record, void*) noexcept {
  return static_cast<const std::uint8_t*>(item_record)[0x0CU];
}

std::uint8_t __cdecl default_selected_mode(
    std::uint32_t selected_index) noexcept {
  return range_class_2_or_3(selected_index);
}

constexpr ActionPanelUpdateDependencies kDefaultDependencies = {
    &configure_action_panel_map,
    &update_action_panel_cursor,
    &default_mask,
    &default_reset,
    &default_store,
    &default_variant,
    &display_action_panel_outline,
    &default_refresh_state,
    &align_action_panel_map,
    &select_action_panel_unit,
    &default_render,
    &default_increment,
    &default_refresh_region,
    &default_cursor_code,
    &default_delay,
    &close_action_panel_map,
    &default_item_value,
    &default_selected_mode,
};

ActionPanelUpdateDependencies dependencies = kDefaultDependencies;

std::uint16_t coordinate_word(
    const std::uint8_t* coordinate) noexcept {
  return static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(coordinate[0]) |
      static_cast<std::uint16_t>(
          static_cast<std::uint16_t>(coordinate[1]) << 8U));
}

}  // namespace

ActionPanelUpdateDependencies&
action_panel_update_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_panel_run(
    void* receiver, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  auto& hooks = action_panel_update_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const coordinate = bytes + 6U;
  auto* const map = reinterpret_cast<void*>(kMapReceiver);

  hooks.configure_map(
      map, nullptr, coordinate[0], coordinate[1]);
  hooks.update_cursor_action_panel_update_dependencies(map, nullptr, coordinate);

  if (hooks.mask(receiver, nullptr, 4U) == 0U) {
    hooks.reset_panel(receiver, nullptr);
  }

  for (std::uint32_t iteration = 0; iteration < 2U; ++iteration) {
    if (mode == 0U) {
      if (iteration > 0U) {
        hooks.store_update_action_panel(map, nullptr, 1U);
        const auto first = hooks.variant(
            static_cast<const std::uint32_t*>(receiver), nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.variant(
              static_cast<const std::uint32_t*>(receiver), nullptr);
          hooks.display_action(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      }
    } else if (mode == 1U) {
      if (iteration < 1U) {
        const auto first = hooks.variant(
            static_cast<const std::uint32_t*>(receiver), nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.variant(
              static_cast<const std::uint32_t*>(receiver), nullptr);
          hooks.display_action(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      } else {
        hooks.refresh_state(map, nullptr);
        hooks.align_map(map, nullptr, unit_index, 0U);
        hooks.select_unit_action_panel_update_dependencies(map, nullptr, unit_index);
        auto* const unit_record = reinterpret_cast<void*>(
            kUnitRecords + static_cast<std::uint32_t>(unit_index) *
                               kUnitStride);
        hooks.render_action_panel_update_dependencies(
            unit_record, nullptr, 1U, bytes[4], 0xFFU);
      }
    } else if (mode == 2U) {
      auto* const item_record = reinterpret_cast<const void*>(
          kItemRecords + static_cast<std::uint32_t>(selected_index) *
                             kItemStride);
      if (iteration < 1U) {
        const auto first = hooks.item_value_action_panel_update_dependencies(item_record, nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.item_value_action_panel_update_dependencies(item_record, nullptr);
          hooks.display_action(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      } else {
        hooks.refresh_state(map, nullptr);
        hooks.align_map(map, nullptr, unit_index, 0U);
        hooks.select_unit_action_panel_update_dependencies(map, nullptr, unit_index);
        auto* const unit_record = reinterpret_cast<void*>(
            kUnitRecords + static_cast<std::uint32_t>(unit_index) *
                               kUnitStride);
        hooks.render_action_panel_update_dependencies(
            unit_record, nullptr,
            hooks.selected_mode(selected_index), bytes[4],
            selected_index);
      }
    }

    hooks.increment_action_panel_update_dependencies(
        reinterpret_cast<std::uint8_t*>(kIncrementRecord), nullptr);
    hooks.refresh_region(map, nullptr);
    if (hooks.cursor_code() != 0U) break;
    hooks.delay(4);
  }

  hooks.close_action_panel_update_dependencies(map, nullptr);
  hooks.refresh_state(map, nullptr);
  hooks.store_update_action_panel(map, nullptr, 0U);
  hooks.display_action(
      map, nullptr, coordinate_word(coordinate), 0xFFU, 0U);
  hooks.refresh_region(map, nullptr);
}

}  // namespace caocao::native
