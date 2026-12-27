#include <caocao/native/special_action_selection.hpp>

#include <caocao/native/action_panel_run.hpp>
#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstdint>
#include <cstring>
#include <iostream>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionTable = 0x004a1b68U;
constexpr std::uintptr_t kUnitTable = 0x004b2c50U;
constexpr std::uintptr_t kSelectionTable = 0x004927f0U;
constexpr std::uintptr_t kSelectionBufferOwner = 0x004aeb38U;
constexpr std::uintptr_t kMap = 0x004b4250U;
constexpr std::uint32_t kActionStride = 0x48U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kSelectionMapOffset = 0x12c0U;
constexpr std::uint32_t kSelectionMapLength = 0x640U;
constexpr std::uint8_t kNoSelection = 0xffU;
constexpr std::uint32_t kFinalMask = 6U;

void __fastcall default_prepare(void* unit, void*) noexcept {
  (void)action_record_special_class_discarded(
      static_cast<const std::uint32_t*>(unit));
}

std::uint8_t __fastcall default_read_mode(void* unit, void*) noexcept {
  return action_record_variant(
      static_cast<const std::uint32_t*>(unit), nullptr);
}

std::uint8_t __fastcall default_select_range(
    void* map, void*, std::uint32_t unit_index, std::uint32_t mode,
    std::uint32_t, std::uint32_t) noexcept {
  return select_unit_action(
      map, nullptr, static_cast<std::uint8_t>(unit_index),
      static_cast<std::uint8_t>(mode), 1U, kNoSelection);
}

void __cdecl default_set_selection(
    std::uint8_t unit_index, std::uint8_t selection) noexcept {
  select_unit_action_image(unit_index, selection);
}

void __fastcall default_apply_selection(
    void* receiver, void*, std::uint8_t unit_index,
    std::uint8_t selection) noexcept {
  run_action_panel(receiver, nullptr, unit_index, selection);
}

std::uint32_t __fastcall default_is_available(
    const void* record, void*) noexcept {
  return field_u32_invoke_slot_5(record);
}

std::uint32_t __fastcall default_has_marker(
    const void* record, void*, char marker) noexcept {
  return record_has_marker(
      const_cast<void*>(record), nullptr,
      static_cast<std::int32_t>(static_cast<std::uint8_t>(marker)));
}

void* __fastcall default_resolve_selection_buffer(
    void* container, void*, std::uint32_t offset, std::uint32_t secondary,
    std::uint32_t alignment) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_extent_pointer(container, offset, secondary, alignment)));
}

void __cdecl default_fill_selection_map(
    void* buffer, std::uint32_t length, std::uint8_t value) noexcept {
  fill_byte(static_cast<std::uint8_t*>(buffer), length, value);
}

std::uint8_t __fastcall default_click(
    void* unit, void*, const std::uint8_t* coordinate, std::uint32_t mode,
    std::uint32_t selection_mode, std::uint32_t flag) noexcept {
  return action_expand_range_shape(
      unit, nullptr, coordinate, mode,
      static_cast<std::uint8_t>(selection_mode),
      static_cast<std::uint8_t>(flag));
}

void __fastcall default_set_mask(
    void* unit, void*, std::uint32_t mask) noexcept {
  set_byte_bits(unit, mask);
}

void __fastcall default_refresh_map(void* map, void*) noexcept {
  refresh_map_region_default_refresh_map(map, nullptr);
}

constexpr SpecialActionSelectionDependencies kDefaultDependencies = {
    &default_prepare, &default_read_mode, &default_select_range,
    &default_set_selection, &default_apply_selection, &default_is_available,
    &default_has_marker, &default_resolve_selection_buffer,
    &default_fill_selection_map, &default_click, &default_set_mask,
    &default_refresh_map,
};

SpecialActionSelectionDependencies dependencies = kDefaultDependencies;

std::uint32_t action_index(const void* unit) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, unit, sizeof(value));
  return value;
}

std::uint8_t byte_at(const void* unit, std::uint32_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(unit) + offset);
}

std::uint8_t* byte_pointer(void* unit, std::uint32_t offset) noexcept {
  return static_cast<std::uint8_t*>(unit) + offset;
}

}  // namespace

SpecialActionSelectionDependencies&
special_action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_special_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall run_special_action_selection(void* unit, void*) noexcept {
  auto& hooks = special_action_selection_dependencies();
  hooks.prepare(unit, nullptr);

  const auto unit_index = byte_at(unit, 4U);
  auto mode = hooks.read_mode(unit, nullptr);
  auto selection = hooks.select_range(
      reinterpret_cast<void*>(kMap), nullptr, unit_index, mode, 1U, 0xffU);
  if (selection == kNoSelection) return;

  hooks.set_selection(unit_index, selection);
  hooks.apply_selection(
      reinterpret_cast<void*>(kSelectionTable), nullptr, unit_index, selection);

  const auto* const selected_record = reinterpret_cast<const void*>(
      kUnitTable + static_cast<std::uintptr_t>(selection) * kUnitStride);
  if (readable_runtime_trace_enabled()) {
    const auto target_flags = static_cast<const std::uint8_t*>(selected_record)[0x1EU];
    std::cerr << "special-action-target acting="
              << static_cast<unsigned int>(unit_index)
              << " target=" << static_cast<unsigned int>(selection)
              << " flags=" << static_cast<unsigned int>(target_flags)
              << std::endl;
  }
  if (hooks.is_available(selected_record, nullptr) != 0U) {
    hooks.set_mask(unit, nullptr, kFinalMask);
    hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
    return;
  }

  const auto index = action_index(unit);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionTable + static_cast<std::uintptr_t>(index) * kActionStride);
  if (hooks.has_marker(action_record, nullptr, '.') == 0U) {
    hooks.set_mask(unit, nullptr, kFinalMask);
    hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
    return;
  }

  auto* const selection_buffer = hooks.resolve_selection_buffer(
      reinterpret_cast<void*>(kSelectionBufferOwner), nullptr,
      kSelectionMapOffset, 0U, 4U);
  hooks.fill_selection_map(
      selection_buffer, kSelectionMapLength, kNoSelection);
  mode = hooks.read_mode(unit, nullptr);
  selection = hooks.click(
      unit, nullptr, byte_pointer(unit, 6U), mode, 0U, 0U);
  if (selection != kNoSelection) {
    hooks.set_selection(unit_index, selection);
    hooks.apply_selection(
        reinterpret_cast<void*>(kSelectionTable), nullptr, unit_index,
        selection);
  }

  hooks.set_mask(unit, nullptr, kFinalMask);
  hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
}

}  // namespace caocao::native
