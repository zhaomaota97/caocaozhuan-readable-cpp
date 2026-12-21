#include <caocao/native/action_panel_update_sequence.hpp>

#include <caocao/native/action_panel_main_render.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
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

void __fastcall unavailable_configure(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  (void)map;
  (void)x;
  (void)y;
}

void __fastcall unavailable_cursor(
    void* map, void*, const std::uint8_t* coordinate) noexcept {
  (void)map;
  (void)coordinate;
}

std::uint32_t __fastcall default_mask(
    const void* receiver, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set_425af0(receiver, mask);
}

void __fastcall default_reset(void* receiver, void*) noexcept {
  reset_forwarded_object_44049e(receiver, nullptr);
}

void __fastcall default_store(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_4350f0(object, value);
}

std::uint8_t __fastcall default_variant(
    const std::uint32_t* action_record, void*) noexcept {
  return action_record_variant_43f8be(action_record, nullptr);
}

void __fastcall unavailable_display(
    void* map, void*, std::uint16_t coordinate, std::uint8_t value,
    std::uint32_t selection) noexcept {
  (void)map;
  (void)coordinate;
  (void)value;
  (void)selection;
}

void __fastcall default_refresh_state(void* map, void*) noexcept {
  refresh_map_state_453e32(map, nullptr);
}

void __fastcall unavailable_align(
    void* map, void*, std::uint32_t unit_index,
    std::uint32_t selection) noexcept {
  (void)map;
  (void)unit_index;
  (void)selection;
}

void __fastcall unavailable_select(
    void* map, void*, std::uint8_t unit_index) noexcept {
  (void)map;
  (void)unit_index;
}

void __fastcall default_render(
    void* unit_record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  render_action_panel_4404bd(
      unit_record, nullptr, mode, unit_index, selected_index);
}

void __fastcall default_increment(std::uint8_t* record, void*) noexcept {
  increment_record_byte_05_mod8(record);
}

void __fastcall default_refresh_region(void* map, void*) noexcept {
  refresh_map_region_453b13(map, nullptr);
}

std::uint32_t __cdecl default_cursor_code() noexcept {
  return cursor_interaction_code_42c56b();
}

void __cdecl default_delay(std::int32_t iterations) noexcept {
  run_cursor_hold_iterations_42c646(iterations);
}

void __fastcall unavailable_close(void* map, void*) noexcept { (void)map; }

std::uint8_t __fastcall default_item_value(
    const void* item_record, void*) noexcept {
  return static_cast<const std::uint8_t*>(item_record)[0x0CU];
}

std::uint8_t __cdecl default_selected_mode(
    std::uint32_t selected_index) noexcept {
  return range_class_2_or_3_44171e(selected_index);
}

constexpr ActionPanelUpdateDependencies kDefaultDependencies = {
    &unavailable_configure,
    &unavailable_cursor,
    &default_mask,
    &default_reset,
    &default_store,
    &default_variant,
    &unavailable_display,
    &default_refresh_state,
    &unavailable_align,
    &unavailable_select,
    &default_render,
    &default_increment,
    &default_refresh_region,
    &default_cursor_code,
    &default_delay,
    &unavailable_close,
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

void __fastcall update_action_panel_441488(
    void* receiver, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  auto& hooks = action_panel_update_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const coordinate = bytes + 6U;
  auto* const map = reinterpret_cast<void*>(kMapReceiver);

  hooks.configure_map_45503f(
      map, nullptr, coordinate[0], coordinate[1]);
  hooks.update_cursor_4544d3(map, nullptr, coordinate);

  if (hooks.mask_425af0(receiver, nullptr, 4U) == 0U) {
    hooks.reset_panel_44049e(receiver, nullptr);
  }

  for (std::uint32_t iteration = 0; iteration < 2U; ++iteration) {
    if (mode == 0U) {
      if (iteration > 0U) {
        hooks.store_4350f0(map, nullptr, 1U);
        const auto first = hooks.variant_43f8be(
            static_cast<const std::uint32_t*>(receiver), nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.variant_43f8be(
              static_cast<const std::uint32_t*>(receiver), nullptr);
          hooks.display_action_4539dc(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      }
    } else if (mode == 1U) {
      if (iteration < 1U) {
        const auto first = hooks.variant_43f8be(
            static_cast<const std::uint32_t*>(receiver), nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.variant_43f8be(
              static_cast<const std::uint32_t*>(receiver), nullptr);
          hooks.display_action_4539dc(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      } else {
        hooks.refresh_state_453e32(map, nullptr);
        hooks.align_map_454f10(map, nullptr, unit_index, 0U);
        hooks.select_unit_453a40(map, nullptr, unit_index);
        auto* const unit_record = reinterpret_cast<void*>(
            kUnitRecords + static_cast<std::uint32_t>(unit_index) *
                               kUnitStride);
        hooks.render_4404bd(
            unit_record, nullptr, 1U, bytes[4], 0xFFU);
      }
    } else if (mode == 2U) {
      auto* const item_record = reinterpret_cast<const void*>(
          kItemRecords + static_cast<std::uint32_t>(selected_index) *
                             kItemStride);
      if (iteration < 1U) {
        const auto first = hooks.item_value_418c90(item_record, nullptr);
        if (first != 0xFFU) {
          const auto second = hooks.item_value_418c90(item_record, nullptr);
          hooks.display_action_4539dc(
              map, nullptr, coordinate_word(coordinate), second, 0U);
        }
      } else {
        hooks.refresh_state_453e32(map, nullptr);
        hooks.align_map_454f10(map, nullptr, unit_index, 0U);
        hooks.select_unit_453a40(map, nullptr, unit_index);
        auto* const unit_record = reinterpret_cast<void*>(
            kUnitRecords + static_cast<std::uint32_t>(unit_index) *
                               kUnitStride);
        hooks.render_4404bd(
            unit_record, nullptr,
            hooks.selected_mode_44171e(selected_index), bytes[4],
            selected_index);
      }
    }

    hooks.increment_406730(
        reinterpret_cast<std::uint8_t*>(kIncrementRecord), nullptr);
    hooks.refresh_region_453b13(map, nullptr);
    if (hooks.cursor_code_42c56b() != 0U) break;
    hooks.delay_42c646(4);
  }

  hooks.close_45461c(map, nullptr);
  hooks.refresh_state_453e32(map, nullptr);
  hooks.store_4350f0(map, nullptr, 0U);
  hooks.display_action_4539dc(
      map, nullptr, coordinate_word(coordinate), 0xFFU, 0U);
  hooks.refresh_region_453b13(map, nullptr);
}

}  // namespace caocao::native
