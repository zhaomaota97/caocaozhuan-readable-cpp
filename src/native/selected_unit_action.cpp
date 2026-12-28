#include <caocao/native/selected_unit_action.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_option_dialogs.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_target_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/field_action_dispatch.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/settings_window_position.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/special_action_selection.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_range_check.hpp>

#include <windows.h>

#include <array>
#include <cstdint>
#include <iostream>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kMainWindowSlot = 0x004B7508U;
constexpr std::uintptr_t kSelectedIdentity = 0x004B5DF0U;
constexpr std::uintptr_t kActionUi = 0x004B5E98U;
constexpr std::uintptr_t kLoyaltyState = 0x004B0770U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kMarkerRecordBase = 0x004AF4C0U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kMarkerRecordStride = 0x46U;
constexpr std::uint32_t kMarkerCount = 0x44U;
constexpr std::uint8_t kNoSelection = 0xFFU;
constexpr std::uint8_t kNoAction = 0xFFU;
constexpr std::uint32_t kCompletionMask = 2U;
constexpr std::uint32_t kActionCompletionBits = 6U;

std::uint32_t read_u32(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::uint8_t read_u8(const void* object, std::uint32_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(object) + offset);
}

void write_u8(void* object, std::uint32_t offset, std::uint8_t value) noexcept {
  *(static_cast<std::uint8_t*>(object) + offset) = value;
}

void* address_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

void trace_selected_action(
    const char* phase, std::uint32_t value = 0U) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  if (phase[0] == 'i') {
    std::cerr << "selected-unit-action input=" << value << std::endl;
  } else if (phase[0] == 't') {
    std::cerr << "selected-unit-action target-select result=" << value
              << std::endl;
  } else {
    std::cerr << "selected-unit-action " << phase << '=' << value << std::endl;
  }
}

void __fastcall default_refresh_map_state(void* map, void*) noexcept {
  refresh_map_state(map, nullptr);
}

std::int32_t __stdcall default_is_window_visible(void* window_slot) noexcept {
  auto* const window = *static_cast<void**>(window_slot);
  return ::IsWindowVisible(static_cast<HWND>(window));
}

std::uint32_t __fastcall default_read_unit_action_index(
    const void* unit_record, void*) noexcept {
  return field_u32_add_available_actions(unit_record);
}

void __cdecl default_select_action_identity(std::uint32_t identity) noexcept {
  select_action_identity(identity);
}

std::uint32_t __fastcall default_select_action_target(
    void* unit_record, void*) noexcept {
  return select_action_target_and_apply_movement(unit_record, nullptr);
}

void __fastcall default_store_selected_identity(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_constrain_window_layout_slot_1(object, value);
}

void __fastcall default_initialize_map_render(void* map, void*) noexcept {
  initialize_map_render(map, nullptr);
}

void __fastcall default_initialize_action_ui(
    void* object, void*, std::uint8_t x, std::uint8_t y) noexcept {
  reset_settings_mode_controls(object, nullptr, x, y);
}

std::uint8_t __fastcall default_read_action_class(
    const void* unit_record, void*) noexcept {
  return action_record_class(unit_record, nullptr);
}

std::uint8_t __fastcall default_read_action_variant(
    const void* unit_record, void*) noexcept {
  return action_record_variant(
      static_cast<const std::uint32_t*>(unit_record), nullptr);
}

std::uint8_t __cdecl default_validate_range(
    std::uint32_t unit_index, std::uint8_t mode,
    std::uint8_t flags) noexcept {
  return validate_unit_range_destination(unit_index, mode, flags);
}

void __fastcall default_set_range_available(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_invoke_slot_3(object, value);
}

const void* unit_action_record(const void* unit_record) noexcept {
  const auto action_index = read_u32(unit_record, 0U);
  return reinterpret_cast<const void*>(
      kActionRecordBase + static_cast<std::uintptr_t>(action_index) *
                              kActionRecordStride);
}

std::uint32_t __fastcall default_has_action_marker(
    const void* unit_record, void*, std::int32_t marker) noexcept {
  auto* const action_record =
      const_cast<void*>(unit_action_record(unit_record));
  return record_has_marker(action_record, nullptr, marker);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile(coordinates);
}

std::uint8_t __cdecl default_marker_value(
    std::uint32_t marker_index, std::uint8_t class_index) noexcept {
  const auto* const marker_record = reinterpret_cast<const std::uint8_t*>(
      kMarkerRecordBase + static_cast<std::uintptr_t>(marker_index) *
                              kMarkerRecordStride);
  return record_indexed_byte_11(
      marker_record, static_cast<std::int32_t>(class_index));
}

std::uint8_t __cdecl default_action_limit(
    std::uint32_t action_index) noexcept {
  const auto* const action_record = reinterpret_cast<const std::uint8_t*>(
      kActionRecordBase + static_cast<std::uintptr_t>(action_index) *
                              kActionRecordStride);
  return record_byte_2c(action_record);
}

void __fastcall default_set_selected_action_available(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_dialog_38(object, value);
}

std::uint32_t __cdecl default_loyalty_is_active(void* object) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::uint32_t index = 0; index <= 0x10U; ++index) {
    if (bytes[0x26BU + index] != 0U) return 1U;
  }
  return 0U;
}

void __fastcall default_set_action_ready(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_invoke_slot_4(object, value);
}

void __fastcall default_set_action_command_available(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_dialog_40(object, value);
}

std::uint32_t __fastcall default_completion_mask_is_set(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

std::uint8_t __cdecl default_pump_input() noexcept {
  return static_cast<std::uint8_t>(open_fixed_dialog());
}

std::intptr_t __stdcall default_post_left_button(
    void* window_slot, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto* const window = *static_cast<void**>(window_slot);
  return ::SendMessageA(static_cast<HWND>(window), message,
                        static_cast<WPARAM>(wparam),
                        static_cast<LPARAM>(lparam));
}

void __fastcall default_run_special_action(void* unit, void*) noexcept {
  run_special_action_selection(unit, nullptr);
}

void __fastcall default_run_field_action(void* unit, void*) noexcept {
  dispatch_field_actions(
      static_cast<FieldActionDispatchState*>(unit));
}

void __fastcall default_run_text_dialog_action(void* unit, void*) noexcept {
  dispatch_text_dialog_results(unit, nullptr);
}

void __fastcall default_set_action_complete(
    void* unit, void*, std::uint32_t bits) noexcept {
  set_byte_bits(unit, bits);
}

void __fastcall default_clear_completion_bits(
    void* unit, void*, std::uint32_t bits) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(unit), bits);
}

void __fastcall default_dispatch_coordinates(
    void* unit, void*, const std::uint8_t* coordinates,
    std::uint32_t first, std::uint32_t second) noexcept {
  dispatch_byte_pair(unit, nullptr, coordinates, first, second);
}

void __fastcall default_refresh_action_image(
    void* unit, void*, std::uint32_t value) noexcept {
  refresh_action_image(unit, nullptr, value);
}

void __fastcall default_refresh_action_map(void* unit, void*) noexcept {
  refresh_action_map(unit, nullptr);
}

constexpr SelectedActionDependencies kDefaultDependencies = {
    &default_refresh_map_state,
    &default_is_window_visible,
    &default_read_unit_action_index,
    &default_select_action_identity,
    &default_select_action_target,
    &default_store_selected_identity,
    &default_initialize_map_render,
    &default_initialize_action_ui,
    &default_read_action_class,
    &default_read_action_variant,
    &default_validate_range,
    &default_set_range_available,
    &default_has_action_marker,
    &default_copy_coordinates,
    &default_neighbor_coordinates,
    &default_tile_occupant,
    &default_marker_value,
    &default_action_limit,
    &default_set_selected_action_available,
    &default_loyalty_is_active,
    &default_set_action_ready,
    &default_set_action_command_available,
    &default_completion_mask_is_set,
    &default_pump_input,
    &default_post_left_button,
    &default_run_special_action,
    &default_run_field_action,
    &default_run_text_dialog_action,
    &default_set_action_complete,
    &default_clear_completion_bits,
    &default_dispatch_coordinates,
    &default_refresh_action_image,
    &default_refresh_action_map,
};

SelectedActionDependencies dependencies = kDefaultDependencies;

}  // namespace

SelectedActionDependencies& selected_action_dependencies() noexcept {
  return dependencies;
}

void reset_selected_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall execute_selected_unit_action(
    void* unit_record, void*) noexcept {
  auto& hooks = selected_action_dependencies();
  std::array<std::uint8_t, 2> saved_coordinates{
      read_u8(unit_record, 6U), read_u8(unit_record, 7U)};
  const auto saved_facing = read_u8(unit_record, 0x0FU);
  const auto source_class = hooks.read_action_class(unit_record, nullptr);
  bool action_available = false;

  hooks.refresh_map_state(address_pointer(kMapState), nullptr);
  if (hooks.is_window_visible(address_pointer(kMainWindowSlot)) != 0) {
    hooks.select_action_identity(
        hooks.read_unit_action_index(unit_record, nullptr));
  }

  const auto target_selection =
      hooks.select_action_target(unit_record, nullptr);
  trace_selected_action("target", target_selection);
  if (target_selection == 0U) return 0U;

  hooks.store_selected_identity(
      address_pointer(kSelectedIdentity), nullptr,
      read_u32(unit_record, 0U));
  hooks.initialize_map_render(address_pointer(kMapState), nullptr);
  hooks.initialize_action_ui(
      address_pointer(kActionUi), nullptr, read_u8(unit_record, 6U),
      read_u8(unit_record, 7U));

  const auto action_variant = hooks.read_action_variant(unit_record, nullptr);
  if (hooks.validate_range(read_u8(unit_record, 4U), action_variant, 0U) !=
      0U) {
    hooks.set_range_available(address_pointer(kActionUi), nullptr, 1U);
  }

  if (hooks.has_action_marker(unit_record, nullptr, 0x33) != 0U) {
    std::array<std::uint8_t, 2> candidate{};
    for (std::uint32_t direction = 0U;
         direction < 4U && !action_available; ++direction) {
      const auto* const neighbor = hooks.neighbor_coordinates(
          static_cast<const std::uint8_t*>(unit_record) + 6U, direction);
      hooks.copy_coordinates(candidate.data(), nullptr, neighbor);
      if (candidate[0] == kNoSelection) continue;

      const auto occupant = hooks.tile_occupant(candidate.data());
      if (occupant == kNoSelection) continue;

      auto* const occupant_record = address_pointer(
          kUnitRecordBase + static_cast<std::uintptr_t>(occupant) *
                                kUnitRecordStride);
      for (std::uint32_t marker_index = 0U;
           marker_index < kMarkerCount; ++marker_index) {
        const auto occupant_class =
            hooks.read_action_class(occupant_record, nullptr);
        if (hooks.marker_value(marker_index, occupant_class) == 0U) continue;
        const auto repeated_class =
            hooks.read_action_class(occupant_record, nullptr);
        const auto repeated_marker =
            hooks.marker_value(marker_index, repeated_class);
        const auto occupant_action_index =
            hooks.read_unit_action_index(occupant_record, nullptr);
        if (repeated_marker <= hooks.action_limit(occupant_action_index)) {
          action_available = true;
          break;
        }
      }
    }
  }

  const auto source_action_index = read_u32(unit_record, 0U);
  for (std::uint32_t marker_index = 0U;
       marker_index < kMarkerCount && !action_available; ++marker_index) {
    if (hooks.marker_value(marker_index, source_class) == 0U) continue;
    const auto repeated_marker =
        hooks.marker_value(marker_index, source_class);
    if (repeated_marker <= hooks.action_limit(source_action_index)) {
      action_available = true;
    }
  }

  if (action_available) {
    hooks.set_selected_action_available(
        address_pointer(kActionUi), nullptr, 1U);
  }
  if (hooks.loyalty_is_active(address_pointer(kLoyaltyState)) != 0U) {
    hooks.set_action_ready(address_pointer(kActionUi), nullptr, 1U);
  }
  hooks.set_action_command_available(
      address_pointer(kActionUi), nullptr, 1U);

  std::uint8_t input = 0U;
  while (hooks.completion_mask_is_set(
             unit_record, nullptr, kCompletionMask) == 0U &&
         input != kNoAction) {
    input = hooks.pump_input();
    trace_selected_action("input", input);
    (void)hooks.post_left_button(
        address_pointer(kGameWindowSlot), 0x202U, 0U, 0);

    switch (input) {
      case 1U:
        hooks.run_special_action(unit_record, nullptr);
        break;
      case 2U:
        hooks.run_field_action(unit_record, nullptr);
        break;
      case 3U:
        hooks.run_text_dialog_action(unit_record, nullptr);
        break;
      case 4U:
        hooks.set_action_complete(
            unit_record, nullptr, kActionCompletionBits);
        break;
      default:
        break;
    }
  }

  if (input == kNoAction) {
    hooks.clear_completion_bits(unit_record, nullptr, 4U);
    hooks.dispatch_coordinates(
        unit_record, nullptr, saved_coordinates.data(), 0U, 0U);
    write_u8(unit_record, 0x0FU, saved_facing);
    if (read_u8(unit_record, 0x0FU) == 1U) {
      hooks.refresh_action_image(unit_record, nullptr, 1U);
    } else if (read_u8(unit_record, 0x0FU) == 3U) {
      hooks.refresh_action_image(unit_record, nullptr, 0U);
    }
  }

  hooks.refresh_action_map(unit_record, nullptr);
  hooks.initialize_map_render(address_pointer(kMapState), nullptr);
  return input != kNoAction &&
                 hooks.completion_mask_is_set(
                     unit_record, nullptr, kCompletionMask) != 0U
             ? 1U
             : 0U;
}

}  // namespace caocao::native
