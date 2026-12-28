#include <caocao/native/select_and_run_neighbor_action.hpp>

#include <caocao/native/action_panel_run.hpp>
#include <caocao/native/action_panel_update_sequence.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kMapObject = 0x004B4250U;
constexpr std::uint32_t kActionBlockOffset = 0x12C0U;
constexpr std::uint32_t kActionBlockSize = 0x0640U;
constexpr std::uint8_t kEmpty = 0xFFU;
constexpr std::uint8_t kActionBlockedState = 4U;
constexpr std::uint8_t kTargetMarker = 0x2EU;
constexpr std::size_t kActionPanelObjectSize = 0x700U;

alignas(4) std::array<std::uint8_t, kActionPanelObjectSize>
    action_panel_object{};

std::uint8_t* __cdecl default_primary_block() noexcept {
  const auto address = container_extent_pointer(
      reinterpret_cast<void*>(kMapContainer), 0U, 0U, 4U);
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      address + kActionBlockOffset));
}

std::uint8_t* __cdecl default_offset_block() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kMapContainer), kActionBlockOffset, 0U,
          4U)));
}

void __cdecl default_fill(
    std::uint8_t* buffer, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_byte(buffer, count, value);
}

std::uint8_t __fastcall default_record_class(
    const void* unit, void*) noexcept {
  return action_record_class(unit, nullptr);
}

std::uint8_t __fastcall default_record_variant(
    const std::uint32_t* unit, void*) noexcept {
  return action_record_variant(unit, nullptr);
}

std::uint8_t __fastcall default_expand(
    void* unit, void*, const std::uint8_t* coordinate,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      unit, nullptr, coordinate, mode, flags, blocked);
}

std::uint32_t __fastcall default_mask(
    const void* unit, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(unit, mask);
}

std::uint8_t __fastcall default_state(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

std::uint32_t __fastcall default_condition_index(
    const void* action_record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(action_record), index);
}

std::uint32_t __cdecl default_condition_value(
    const void* action_record,
    std::uint8_t condition_index) noexcept {
  return evaluate_action_condition_value(
      action_record, condition_index);
}

std::uint8_t* __cdecl default_action_record(
    std::uint32_t index) noexcept {
  return differential_action_record(index);
}

std::uint8_t* __cdecl default_unit_record(
    std::uint32_t index) noexcept {
  return differential_unit_record(index);
}

const std::uint8_t* __cdecl default_coordinate(
    std::uint8_t unit) noexcept {
  const auto* const bytes = differential_unit_record(unit);
  return bytes != nullptr ? bytes + 6U : nullptr;
}

void __cdecl default_select_image(
    std::uint8_t unit, std::uint8_t mode) noexcept {
  select_unit_action_image(unit, mode);
}

void __fastcall default_update_panel(
    void* unit, void*, std::uint8_t mode,
    std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  update_action_panel_run(
      unit, nullptr, mode, unit_index, selected_index);
}

void __fastcall default_run_panel(
    void* receiver, void*, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept {
  run_action_panel(
      receiver, nullptr, acting_unit, target_unit);
}

std::uint32_t __fastcall default_unit_field_10(
    const void* record, void*) noexcept {
  return field_u32_invoke_slot_5(record);
}

std::uint32_t __fastcall default_marker_present(
    void* action_record, void*, std::int32_t marker) noexcept {
  return record_has_marker(action_record, nullptr, marker);
}

void __fastcall default_set_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  set_byte_bits(unit, mask);
}

void __fastcall default_refresh_map(
    void* map, void*) noexcept {
  refresh_map_region_default_refresh_map(map, nullptr);
}

constexpr SelectAndRunNeighborActionDependencies kDefaultDependencies = {
    &default_primary_block,
    &default_offset_block,
    &default_fill,
    &default_record_class,
    &default_record_variant,
    &default_expand,
    &default_mask,
    &default_state,
    &default_condition_index,
    &default_condition_value,
    &default_action_record,
    &default_unit_record,
    &default_coordinate,
    &default_select_image,
    &default_update_panel,
    &default_run_panel,
    &default_unit_field_10,
    &default_marker_present,
    &default_set_bits,
    &default_refresh_map,
};

SelectAndRunNeighborActionDependencies dependencies =
    kDefaultDependencies;

std::uint8_t discover_neighbor(
    void* unit, SelectAndRunNeighborActionDependencies& hooks) noexcept {
  const auto mode = hooks.action_record_variant(
      static_cast<const std::uint32_t*>(unit), nullptr);
  return hooks.expand_range(
      unit, nullptr, static_cast<const std::uint8_t*>(unit) + 6U,
      mode, 0U, 0U);
}

void* action_record_for(
    void* unit, SelectAndRunNeighborActionDependencies& hooks) noexcept {
  const auto index = *static_cast<const std::uint32_t*>(unit);
  return hooks.action_record(index);
}

}  // namespace

SelectAndRunNeighborActionDependencies&
select_and_run_neighbor_action_dependencies() noexcept {
  return dependencies;
}

void reset_select_and_run_neighbor_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall select_and_run_neighbor_action(
    void* unit, void*) noexcept {
  auto& hooks = dependencies;
  const auto* const bytes = static_cast<const std::uint8_t*>(unit);
  const auto trace = readable_runtime_trace_enabled();
  if (trace) {
    std::fprintf(stderr,
        "neighbor-action begin unit=%u status=%u flags=%u coordinates=%u,%u\n",
        static_cast<unsigned int>(bytes[4]),
        static_cast<unsigned int>(hooks.state(unit, nullptr)),
        static_cast<unsigned int>(bytes[13]),
        static_cast<unsigned int>(bytes[6]), static_cast<unsigned int>(bytes[7]));
  }

  hooks.fill(hooks.primary_block(), kActionBlockSize, kEmpty);
  (void)hooks.action_record_class(unit, nullptr);
  auto candidate = discover_neighbor(unit, hooks);
  if (trace) {
    std::fprintf(stderr,
        "neighbor-action candidate unit=%u target=%u\n",
        static_cast<unsigned int>(bytes[4]),
        static_cast<unsigned int>(candidate));
  }
  if (hooks.mask_is_set(unit, nullptr, 0x80U) != 0U ||
      hooks.state(unit, nullptr) == kActionBlockedState) {
    if (trace) std::fprintf(stderr, "neighbor-action rejected-mask-or-status\n");
    return;
  }

  auto* const action_record = action_record_for(unit, hooks);
  const auto condition_index = static_cast<std::uint8_t>(
      hooks.condition_index(action_record, nullptr, 0U));
  if (hooks.condition_value(action_record, condition_index) == 0U ||
      candidate == kEmpty ||
      hooks.mask_is_set(unit, nullptr, 0x02U) != 0U ||
      hooks.state(unit, nullptr) == kActionBlockedState) {
    if (trace) {
      std::fprintf(stderr,
          "neighbor-action rejected-condition unit=%u index=%u value=%u "
          "candidate=%u flags=%u status=%u\n",
          static_cast<unsigned int>(bytes[4]),
          static_cast<unsigned int>(condition_index),
          static_cast<unsigned int>(hooks.condition_value(
              action_record, condition_index)),
          static_cast<unsigned int>(candidate),
          static_cast<unsigned int>(bytes[13]),
          static_cast<unsigned int>(hooks.state(unit, nullptr)));
    }
    return;
  }

  (void)hooks.coordinate(candidate);
  hooks.select_image(bytes[4], candidate);
  hooks.update_panel(unit, nullptr, 1U, candidate, kEmpty);
  hooks.run_panel(
      action_panel_object.data(), nullptr, bytes[4], candidate);

  auto* const target_record = hooks.unit_record(candidate);
  if (hooks.unit_field_10(target_record, nullptr) == 0U &&
      hooks.marker_present(action_record, nullptr, kTargetMarker) != 0U) {
    hooks.fill(hooks.offset_block(), kActionBlockSize, kEmpty);
    candidate = discover_neighbor(unit, hooks);
    if (candidate != kEmpty) {
      hooks.select_image(bytes[4], candidate);
      hooks.run_panel(
          action_panel_object.data(), nullptr, bytes[4], candidate);
    }
  }

  hooks.set_bits(unit, nullptr, 0x02U);
  hooks.set_bits(unit, nullptr, 0x04U);
  hooks.refresh_map(reinterpret_cast<void*>(kMapObject), nullptr);
  if (trace) std::fprintf(stderr, "neighbor-action selected\n");
}

}  // namespace caocao::native
