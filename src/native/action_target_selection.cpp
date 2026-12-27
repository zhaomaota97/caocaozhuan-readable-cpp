#include <caocao/native/action_target_selection.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_path_search.hpp>
#include <caocao/native/action_range_propagation.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_target_availability.hpp>
#include <caocao/native/action_unit_tile_advance.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_outline.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_position_marker.hpp>

#include <cstdio>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kGlobalFlags = 0x004B4230U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kOccupancyOffset = 0x12C0U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

constexpr const char* kInvalidSelectionMessage = "0048DFA8";
constexpr const char* kBlockedSelectionMessage = "0048DFC8";
constexpr const char* kRejectedModeZeroMessage = "0048DFD8";
constexpr const char* kRejectedModeOneMessage = "0048DFE8";
constexpr const char* kRejectedModeFiveMessage = "0048DFF8";
constexpr const char* kRejectedModeSixMessage = "0048E00C";

std::uint8_t __fastcall default_action_variant(const void* source, void*) noexcept {
  return action_record_variant(static_cast<const std::uint32_t*>(source), nullptr);
}

std::uint32_t __fastcall default_record_is_low_class(const void* source, void*) noexcept {
  return record_byte_04_is_below_23(static_cast<const std::uint8_t*>(source)) ? 1U : 0U;
}

std::uint8_t __cdecl default_global_flags() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kGlobalFlags);
}

std::uint32_t __fastcall default_flag_mask_is_set(const void* source, void*,
                                                  std::uint32_t mask) noexcept {
  return byte_mask_is_set(source, mask);
}

std::uint8_t __fastcall default_record_status(const void* source, void*) noexcept {
  return static_cast<const std::uint8_t*>(source)[0x0EU];
}

std::uint32_t __fastcall default_record_flag_is_set(const void* source, void*,
                                                    std::uint32_t mask) noexcept {
  return (static_cast<const std::uint8_t*>(source)[0x1EU] &
          static_cast<std::uint8_t>(mask)) != 0U;
}

std::uint8_t __fastcall default_adjusted_score(const void* source) noexcept {
  return action_record_adjusted_score(static_cast<const std::uint32_t*>(source));
}

std::uint8_t __fastcall default_propagate_range(
    void* source, void*, const std::uint8_t* start, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t x, std::uint8_t y,
    std::int32_t adjacency_mode) noexcept {
  return propagate_action_range(source, nullptr, start, budget, flags, x, y,
                                adjacency_mode);
}

std::uint32_t __fastcall default_source_coordinate_is_neutral(const void* source, void*) noexcept {
  return static_cast<const std::uint8_t*>(source)[0x05U] == 0U ? 1U : 0U;
}

void __fastcall default_set_map_mode(void* map, std::uint32_t value) noexcept {
  store_u32_default_set_map_mode(map, value);
}

void __fastcall default_set_map_flag(void* map, std::uint32_t value) noexcept {
  store_u32_default_store_slot_3(map, value);
}

const std::uint8_t* __fastcall default_selected_coordinates(void* map) noexcept {
  return reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(
      forward_run_slot_10(map, nullptr)));
}

std::uint8_t* __fastcall default_copy_coordinates(std::uint8_t* destination, void*,
                                                  const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

std::uintptr_t __fastcall default_map_base(void* container, void*, std::uint32_t offset,
                                           std::uint32_t first_index,
                                           std::uint32_t count) noexcept {
  return container_extent_pointer(container, offset, first_index, count);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

void __fastcall default_play_sound(void* state, void*, std::uint32_t sound,
                                    std::uint32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state),
                   static_cast<std::int32_t>(sound),
                   static_cast<std::int32_t>(restart));
}

std::uint32_t __cdecl default_show_message(std::uint32_t mode, const char* message) noexcept {
  return execute_title_menu_action(
      mode, reinterpret_cast<const std::uint32_t*>(&message));
}

void __fastcall default_set_map_outline(void* map, void*, std::uint32_t coordinates,
                                        std::uint32_t pattern,
                                        std::uint32_t include_center) noexcept {
  set_map_outline(static_cast<MapOutlineState*>(map), nullptr, coordinates, pattern,
                  include_center);
}

void __fastcall default_refresh_map(void* map, void*) noexcept {
  refresh_map_region_default_refresh_map(map, nullptr);
}

std::uint8_t* __fastcall default_search_path(
    const void* source, void*, const std::uint8_t* target,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize_mode) noexcept {
  return action_search_path(source, nullptr, target, start, budget, finalize_mode);
}

void __fastcall default_clear_marker(void* source, void*) noexcept {
  clear_unit_position_marker(source, nullptr);
}

const std::uint8_t* __cdecl default_neighbor(const std::uint8_t* coordinates,
                                             std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

void __fastcall default_advance_unit(void* source, void*, std::uint8_t direction) noexcept {
  advance_action_unit_tile(source, nullptr, direction);
}

std::uint32_t __cdecl default_coordinates_equal(const std::uint8_t* left,
                                                const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

void __fastcall default_refresh_marker(void* source, void*) noexcept {
  refresh_unit_position_marker(source, nullptr);
}

constexpr ActionTargetSelectionDependencies kDefaultDependencies = {
    &default_action_variant,
    &default_record_is_low_class,
    &default_global_flags,
    &default_flag_mask_is_set,
    &default_record_flag_is_set,
    &default_record_status,
    &default_adjusted_score,
    &default_propagate_range,
    &default_source_coordinate_is_neutral,
    &default_set_map_mode,
    &default_set_map_flag,
    &default_selected_coordinates,
    &default_copy_coordinates,
    &target_action_is_available,
    &default_map_base,
    &default_map_width,
    &action_occupant_at_tile,
    &default_play_sound,
    &default_show_message,
    &dispatch_byte_pair,
    &default_set_map_outline,
    &default_refresh_map,
    &default_search_path,
    &default_clear_marker,
    &default_neighbor,
    &default_advance_unit,
    &default_coordinates_equal,
    &default_refresh_marker,
    &set_byte_bits,
};

ActionTargetSelectionDependencies dependencies = kDefaultDependencies;

std::uint8_t map_cell(ActionTargetSelectionDependencies& hooks,
                      std::uint8_t x, std::uint8_t y) noexcept {
  const auto base = hooks.map_base(
      reinterpret_cast<void*>(kMapContainer), nullptr, 0U, 0U, 4U);
  const auto width = hooks.map_width();
  return *reinterpret_cast<const std::uint8_t*>(
      base + kOccupancyOffset + static_cast<std::uint32_t>(x) +
      static_cast<std::uint32_t>(y) * static_cast<std::uint32_t>(width));
}

}  // namespace

ActionTargetSelectionDependencies&
action_target_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_target_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall select_action_target_and_apply_movement(
    void* source_unit, void*) noexcept {
  auto& hooks = dependencies;
  auto* const source = static_cast<std::uint8_t*>(source_unit);
  std::uint8_t selected[2]{};
  std::uint8_t temporary[2]{};
  std::uint8_t state = 0xFFU;
  const auto variant = hooks.action_variant(source, nullptr);

  if (hooks.record_is_low_class(source, nullptr) == 0U &&
      (hooks.global_flags() & 4U) == 0U) {
    state = 0U;
  } else if ((hooks.flag_mask_is_set(source, nullptr, 0x80U) == 0U &&
              hooks.record_status(source, nullptr) == 7U) ||
             (hooks.global_flags() & 4U) != 0U) {
    if (hooks.record_flag_is_set(source, nullptr, 8U) != 0U) {
      state = 5U;
    } else if (hooks.flag_mask_is_set(source, nullptr, 2U) != 0U) {
      state = 6U;
    }
  } else {
    state = 1U;
  }

  const auto budget = hooks.adjusted_score(source);
  const auto propagated = hooks.propagate_range(
      source, nullptr, source + 6U, budget, 0U, 0xFFU, 0xFFU, 1);
  if (readable_runtime_trace_enabled()) {
    const auto* b = static_cast<const std::uint8_t*>(source);
    const auto source_index =
        (reinterpret_cast<std::uintptr_t>(source) - kUnitRecordBase) /
        kUnitRecordStride;
    std::fprintf(stderr,
                 "action-target-selection record=%lu identity=%lu initial=%u budget=%u propagated=%u\n",
                 static_cast<unsigned long>(source_index),
                 static_cast<unsigned long>(
                     *reinterpret_cast<const std::uint32_t*>(b)),
                 state, budget, propagated);
    std::fprintf(stderr,
                 "action-init bytes=%u,%u,%u,%u,%u,%u,%u,%u variant=%u global=%u direction=%u pseudo_state=%u\n",
                 b[4], b[5], b[6], b[7], b[0x0e], b[0x1d], b[0x1e],
                 b[0x1f], variant,
                 *reinterpret_cast<const std::uint8_t*>(kGlobalFlags),
                 b[0x0d], (b[0x0d] & 2U) != 0U ? 6U : 1U);
  }

  auto* const map = reinterpret_cast<void*>(kMapState);
  if (hooks.source_coordinate_is_neutral(source, nullptr) != 0U ||
      hooks.record_status(source, nullptr) == 7U) {
    hooks.set_map_mode(map, 1U);
  } else {
    hooks.set_map_flag(map, 1U);
  }
  if (variant != 0xFFU) {
    hooks.set_map_outline(
        map, nullptr,
        static_cast<std::uint32_t>(source[6U]) |
            (static_cast<std::uint32_t>(source[7U]) << 8U),
        variant, 0U);
  }
  hooks.refresh_map(map, nullptr);

  while (state == 0xFFU) {
    hooks.copy_coordinates(
        selected, nullptr, hooks.selected_coordinates(map));
    std::fprintf(stderr, "action-target-cursor=%u,%u", selected[0], selected[1]);
    if (selected[0] == 0xFFU) {
      state = 2U;
      break;
    }

    const auto available = hooks.target_available(source, nullptr, selected);
    std::fprintf(stderr, " available=%u", available);
    auto cell = 0xFFU;
    if (available != 0U) {
      cell = map_cell(hooks, selected[0], selected[1]);
      std::fprintf(stderr, " cell=%u", cell);
      if (cell != 0xFFU) {
        state = 4U;
        break;
      }
    }

    const auto first_occupant = hooks.tile_occupant(selected);
    std::fprintf(stderr, " occupant=%u\n", first_occupant);
    if (first_occupant == source[4U]) {
      state = 3U;
      break;
    }

    if ((hooks.global_flags() & 8U) != 0U) {
      if (hooks.tile_occupant(selected) == 0xFFU) {
        hooks.dispatch_byte_pair(source, nullptr, selected, 0U, 0U);
        state = 3U;
        break;
      }
    } else {
      hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 2U, 1U);
      const auto second_occupant = hooks.tile_occupant(selected);
      if (second_occupant == 0xFFU ||
          map_cell(hooks, selected[0], selected[1]) == 0xFFU) {
        (void)hooks.show_message(2U, kBlockedSelectionMessage);
      } else {
        (void)hooks.show_message(2U, kInvalidSelectionMessage);
      }
    }
  }

  if (readable_runtime_trace_enabled()) {
    const auto source_index =
        (reinterpret_cast<std::uintptr_t>(source) - kUnitRecordBase) /
        kUnitRecordStride;
    std::fprintf(stderr,
                 "action-target-selection record=%lu final=%u\n",
                 static_cast<unsigned long>(source_index), state);
  }
  switch (state) {
    case 0U:
    case 1U:
    case 5U:
    case 6U: {
      hooks.copy_coordinates(
          selected, nullptr, hooks.selected_coordinates(map));
      if (selected[0] == 0xFFU) {
        hooks.play_sound(
            reinterpret_cast<void*>(kSoundState), nullptr, 1U, 1U);
      } else {
        hooks.play_sound(
            reinterpret_cast<void*>(kSoundState), nullptr, 2U, 1U);
        const char* message = state == 0U ? kRejectedModeZeroMessage
                            : state == 1U ? kRejectedModeOneMessage
                            : state == 5U ? kRejectedModeFiveMessage
                                          : kRejectedModeSixMessage;
        (void)hooks.show_message(2U, message);
      }
      break;
    }
    case 2U:
      hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 1U, 1U);
      break;
    default:
      break;
  }

  hooks.set_map_mode(map, 0U);
  hooks.set_map_flag(map, 0U);
  hooks.set_map_outline(
      map, nullptr,
      static_cast<std::uint32_t>(source[6U]) |
          (static_cast<std::uint32_t>(source[7U]) << 8U),
      0xFFU, 0U);
  hooks.refresh_map(map, nullptr);

  if (state == 3U) {
    hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 0U, 1U);
    return 1U;
  }
  if (state != 4U) return 0U;

  const auto* const path = hooks.search_path(
      source, nullptr, source + 6U, selected, 0xFFU, 0U);
  std::uint32_t index = 0U;
  hooks.clear_position_marker(source, nullptr);
  while (hooks.coordinates_equal(source + 6U, selected) == 0U) {
    const auto direction = path[index];
    hooks.copy_coordinates(
        temporary, nullptr, hooks.neighbor_coordinates(source + 6U, direction));
    if (temporary[0] != 0xFFU) {
      hooks.advance_unit(source, nullptr, direction);
      hooks.copy_coordinates(source + 6U, nullptr, temporary);
    }
    ++index;
  }
  hooks.refresh_position_marker(source, nullptr);
  hooks.set_byte_bits(source, 4U);
  return 1U;
}

}  // namespace caocao::native
