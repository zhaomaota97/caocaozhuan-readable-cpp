#include <caocao/native/action_range_propagation.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_cost.hpp>
#include <caocao/native/action_neighbor_relation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdio>
#include <cstdint>
#include <string>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uint32_t kOccupantTableOffset = 0x0C80U;
constexpr std::uint32_t kRangeBufferOffset = 0x12C0U;
constexpr std::uint32_t kRangeOriginMarkerOffset = 0x1900U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kPrimaryActionList = 0x004AC7ACU;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint8_t* map_storage(std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kMapContainer), offset, 0U, 4U)));
}

std::uint8_t* __cdecl default_range_buffer() noexcept {
  return map_storage(kRangeBufferOffset);
}

std::uint8_t* __cdecl default_range_origin_marker() noexcept {
  return map_storage(kRangeOriginMarkerOffset);
}

std::uint8_t* __cdecl default_occupant_buffer() noexcept {
  return map_storage(kOccupantTableOffset);
}

std::uint8_t default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

bool __cdecl default_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

std::uint32_t __cdecl default_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes(left, right);
}

void __cdecl default_fill(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_byte(output, count, value);
}

void* __cdecl default_unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + index * kUnitRecordStride));
}

void* __cdecl default_action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + index * kActionRecordStride));
}

void* __cdecl default_action_state(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kActionStateBase + index * kActionStateStride));
}

std::uint8_t __fastcall default_record_byte_2b(
    const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_state_indexed_byte(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_indexed_byte_11(
      static_cast<const std::uint8_t*>(record),
      static_cast<std::int32_t>(index));
}

std::uint8_t __fastcall default_record_byte_2c(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_initial_status(
    const void* record, void*) noexcept {
  return field_u8_default_unit_status(record);
}

std::uint32_t __fastcall default_movement_limit(
    const void* object, void*) noexcept {
  return field_u32_default_movement_value(object);
}

std::uint8_t* __cdecl default_primary_actions() noexcept {
  return reinterpret_cast<std::uint8_t*>(kPrimaryActionList);
}

std::uint8_t __fastcall default_movement_cost(
    const void* object, void*, std::uint32_t action) noexcept {
  return action_movement_cost(object, nullptr, action);
}

const std::uint8_t* __cdecl default_neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

std::uint8_t __fastcall default_configuration_class(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_adjacent_opponent(
    const void* object, void*, const std::uint8_t* coordinates) noexcept {
  return action_has_adjacent_opponent(object, nullptr, coordinates);
}

const ActionRangePropagationDependencies kDefaultDependencies = {
    &default_range_buffer,
    &default_range_origin_marker,
    &default_occupant_buffer,
    &default_map_width,
    &default_map_height,
    &default_group,
    &default_mask,
    &default_equal,
    &default_fill,
    &default_unit_record,
    &default_action_record,
    &default_action_state,
    &default_record_byte_2b,
    &default_state_indexed_byte,
    &default_record_byte_2c,
    &default_initial_status,
    &default_movement_limit,
    &default_primary_actions,
    &action_code_at_tile,
    &default_movement_cost,
    &default_neighbor,
    &default_configuration_class,
    &default_adjacent_opponent,
    &apply_action_range_tile_bonus,
    &action_range_selection_state(),
};

ActionRangePropagationDependencies dependencies = kDefaultDependencies;

void prepare_candidate_actions(
    ActionRangePropagationDependencies& hooks, const void* object) noexcept {
  auto* cursor = hooks.primary_actions();
  for (std::uint8_t action = 0U; action < 0x44U; ++action) {
    auto* const record = hooks.action_record(action);
    auto* const state = hooks.action_state(action);
    const auto action_class = hooks.record_byte_2b(record, nullptr);
    if (hooks.state_indexed_byte(state, nullptr, action_class) == 0U) {
      continue;
    }
    if (hooks.state_indexed_byte(state, nullptr, action_class) >
        hooks.record_byte_2c(record, nullptr)) {
      continue;
    }
    if (hooks.initial_status(state, nullptr) >
        hooks.movement_limit(object, nullptr)) {
      continue;
    }
    *cursor++ = action;
  }
  *cursor = kEmpty;
}

}  // namespace

ActionRangePropagationDependencies&
action_range_propagation_dependencies() noexcept {
  return dependencies;
}

void reset_action_range_propagation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall propagate_action_range(
    void* object, void*, const std::uint8_t* start,
    std::uint32_t budget, std::uint32_t flags,
    std::uint8_t reference_x, std::uint8_t reference_y,
    std::int32_t adjacency_mode) noexcept {
  const std::uint8_t reference[2] = {reference_x, reference_y};
  auto& hooks = action_range_propagation_dependencies();
  const auto self_group = hooks.group(object);
  const auto can_leave_zone = hooks.mask(object, nullptr, 0x80U) != 0U;

  if (hooks.equal(start, reference) != 0U) return kEmpty;

  const auto width = hooks.map_width();
  const auto height = hooks.map_height();
  auto* const range = hooks.range_buffer();
  hooks.fill(range, static_cast<std::uint32_t>(width) * height, kEmpty);
  *hooks.range_origin_marker() = kEmpty;
  const auto start_index =
      static_cast<std::uint32_t>(start[0]) +
      static_cast<std::uint32_t>(start[1]) * width;
  range[start_index] = 0U;

  if ((flags & 4U) != 0U) {
    hooks.state->max_score = 0U;
    hooks.state->matched_candidate = kEmpty;
    hooks.state->selected_coordinate[0] = kEmpty;
    hooks.state->chosen_action = kEmpty;
    prepare_candidate_actions(hooks, object);
    if (!can_leave_zone) {
      hooks.tile_bonus(object, nullptr, start);
    }
  }

  const auto initial_action = hooks.tile_code(start);
  const auto initial_cost =
      hooks.movement_cost(object, nullptr, initial_action);
  if (readable_runtime_trace_enabled()) {
    const auto unit_index = *static_cast<const std::uint32_t*>(object);
    const auto* const action_record =
        static_cast<const std::uint8_t*>(hooks.action_record(unit_index));
    std::fprintf(stderr,
                 "range-start unit=%lu xy=%u,%u map=%u,%u action=%u cost=%u class=%u state2b=%u budget=%u flags=%u\n",
                 static_cast<unsigned long>(unit_index), start[0], start[1],
                 width, height, initial_action, initial_cost,
                 class_from_state(action_record),
                 action_record[0x2B], static_cast<std::uint8_t>(budget), flags);
  }
  if (initial_cost == kEmpty) {
    return kEmpty;
  }

  const auto budget_byte = static_cast<std::uint8_t>(budget);
  std::uint8_t layer = 0U;
  bool progressed = true;
  auto* const occupant_buffer = hooks.occupant_buffer();

  while (progressed && layer < budget_byte) {
    progressed = false;
    auto next_layer = kEmpty;
    auto next_distance = kEmpty;

    for (std::uint32_t y = 0U; y < height; ++y) {
      for (std::uint32_t x = 0U; x < width; ++x) {
        const auto index = x + y * width;
        const auto distance = range[index];
        if (distance != kEmpty && layer < distance &&
            distance < next_distance) {
          next_distance = distance;
        }
        if (distance != layer) continue;

        const std::uint8_t coordinates[2] = {
            static_cast<std::uint8_t>(x),
            static_cast<std::uint8_t>(y)};
        const bool reaches_start =
            start[0] == coordinates[0] && start[1] == coordinates[1];
        if (!reaches_start && adjacency_mode != 0 &&
            hooks.adjacent_opponent(
                object, nullptr, coordinates) != 0U) {
          continue;
        }

        for (std::uint32_t direction = 0U; direction < 4U; ++direction) {
          const auto* const adjacent =
              hooks.neighbor(coordinates, direction);
          const std::uint8_t neighbor[2] = {adjacent[0], adjacent[1]};
          if (neighbor[0] == kEmpty) continue;

          const auto neighbor_index =
              static_cast<std::uint32_t>(neighbor[0]) +
              static_cast<std::uint32_t>(neighbor[1]) * width;
          auto& neighbor_distance = range[neighbor_index];
          if (neighbor_distance != kEmpty) continue;

          const auto tile_code = hooks.tile_code(neighbor);
          const auto cost = hooks.movement_cost(
              object, nullptr, tile_code);
          if (cost == kEmpty) continue;
          const auto total = static_cast<std::uint32_t>(distance) + cost;
          if (total > budget_byte) continue;

          const auto occupant = occupant_buffer[neighbor_index];
          if (occupant != kEmpty &&
              hooks.group(hooks.unit_record(occupant)) != self_group &&
              !(adjacency_mode == 0 && can_leave_zone)) {
            continue;
          }

          const auto new_distance = static_cast<std::uint8_t>(total);
          neighbor_distance = new_distance;
          progressed = true;
          if (new_distance < next_layer) {
            if (adjacency_mode == 0 || can_leave_zone) {
              next_layer = new_distance;
            } else if (hooks.adjacent_opponent(
                           object, nullptr, neighbor) == 0U) {
              next_layer = new_distance;
              if (next_distance < new_distance) {
                next_layer = next_distance;
              }
            }
          }

          if ((flags & 8U) != 0U && occupant != kEmpty &&
              hooks.configuration_class(
                  hooks.unit_record(occupant), nullptr) == 2U) {
            return occupant;
          }
          if ((flags & 2U) != 0U &&
              hooks.equal(neighbor, reference) != 0U) {
            return 1U;
          }
          if ((flags & 4U) != 0U) {
            hooks.tile_bonus(object, nullptr, neighbor);
          }
        }
      }
    }

    if (!progressed) {
      if (next_distance != kEmpty) {
        next_layer = next_distance;
        progressed = true;
      }
    } else if (next_distance < next_layer) {
      next_layer = next_distance;
    }
    layer = next_layer;
  }

  if (readable_runtime_trace_enabled()) {
    const auto unit_index = *static_cast<const std::uint32_t*>(object);
    const unsigned char range_map_label[] = {
        114, 97, 110, 103, 101, 45, 109, 97, 112, 32, 117, 110, 105, 116, 61};
    const unsigned char start_label[] = {32, 115, 116, 97, 114, 116, 61};
    const unsigned char budget_label[] = {
        32, 98, 117, 100, 103, 101, 116, 61};
    const unsigned char cells_label[] = {32, 99, 101, 108, 108, 115, 61};
    const auto prefix = std::string(
        reinterpret_cast<const char*>(range_map_label),
        sizeof(range_map_label)) +
        std::to_string(unit_index) + std::string(
            reinterpret_cast<const char*>(start_label),
            sizeof(start_label)) + std::to_string(start[0]) +
        std::string(1, static_cast<char>(44)) + std::to_string(start[1]) +
        std::string(reinterpret_cast<const char*>(budget_label),
                    sizeof(budget_label)) +
        std::to_string(static_cast<unsigned>(budget_byte)) + std::string(
            reinterpret_cast<const char*>(cells_label),
            sizeof(cells_label));
    std::fputs(prefix.c_str(), stderr);
    bool first = true;
    for (std::uint32_t y = 0U; y < height; ++y) {
      for (std::uint32_t x = 0U; x < width; ++x) {
        const auto cost = range[x + y * width];
        if (cost == kEmpty) continue;
        if (!first) std::fputc(static_cast<char>(59), stderr);
        std::fputs(std::to_string(x).c_str(), stderr);
        std::fputc(static_cast<char>(44), stderr);
        std::fputs(std::to_string(y).c_str(), stderr);
        std::fputc(static_cast<char>(44), stderr);
        std::fputs(std::to_string(static_cast<unsigned>(cost)).c_str(), stderr);
        first = false;
      }
    }
    std::fputc(static_cast<char>(10), stderr);
    std::fflush(stderr);
  }
  return kEmpty;
}

}  // namespace caocao::native
