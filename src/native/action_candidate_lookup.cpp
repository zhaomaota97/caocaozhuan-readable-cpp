#include <caocao/native/action_candidate_lookup.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassTableBase = 0x004AE4E0U;
constexpr std::uint32_t kClassRowStride = 0x3CU;

std::uint8_t* __fastcall default_initialize_scratch(
    std::uint8_t* coordinate, void*) noexcept {
  return coordinate;
}

std::uint8_t* __fastcall default_initialize_output(
    std::uint8_t* coordinate, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return set_configuration_pair(coordinate, first, second);
}

std::uint8_t* __fastcall default_copy_coordinate(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint8_t __fastcall default_indexed_class_byte(
    const void* class_row, void*, std::uint32_t index) noexcept {
  return indexed_byte_default_indexed_class_byte(class_row, index);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

constexpr CandidateLookupDependencies kDefaultDependencies = {
    &default_initialize_output,
    &default_initialize_scratch,
    &action_neighbor_coordinates,
    &default_copy_coordinate,
    &action_occupant_at_tile,
    &action_code_at_tile,
    &default_indexed_class_byte,
    &default_map_width,
    &default_map_height,
};

CandidateLookupDependencies dependencies = kDefaultDependencies;

void copy_coordinate(std::uint8_t* destination,
                     const std::uint8_t* source) noexcept {
  dependencies.copy_coordinate(destination, nullptr, source);
}

bool has_defined_class_byte(const std::uint8_t* coordinate,
                            std::uint32_t action_class) noexcept {
  if (dependencies.tile_occupant(coordinate) != 0xFFU) return false;
  const auto action = dependencies.tile_action_code(coordinate);
  const auto* const class_row = reinterpret_cast<const void*>(
      kClassTableBase + (action_class & 0xFFU) * kClassRowStride);
  return dependencies.indexed_class_byte(class_row, nullptr, action) != 0xFFU;
}

}  // namespace

CandidateLookupDependencies& candidate_lookup_dependencies() noexcept {
  return dependencies;
}

void reset_candidate_lookup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t* __cdecl nearest_action_candidate(
    std::uint16_t* output, std::uint32_t target,
    std::uint32_t action_class) noexcept {
  auto& hooks = candidate_lookup_dependencies();
  auto* const output_bytes = reinterpret_cast<std::uint8_t*>(output);
  hooks.initialize_output(output_bytes, nullptr, 0xFFU, 0xFFU);

  std::uint8_t current[2] = {
      static_cast<std::uint8_t>(target),
      static_cast<std::uint8_t>(target >> 8),
  };
  std::uint8_t scratch[2] = {};
  hooks.initialize_scratch(scratch, nullptr);

  for (std::uint8_t outer = 0; outer < 4U; ++outer) {
    if (current[0] == 0xFFU) {
      copy_coordinate(current,
                      hooks.neighbor_coordinates(current, outer));
      continue;
    }

    if (has_defined_class_byte(current, action_class)) {
      copy_coordinate(output_bytes, current);
      break;
    }

    for (std::uint8_t inner = 0; inner < 4U; ++inner) {
      copy_coordinate(scratch,
                      hooks.neighbor_coordinates(current, inner));
      if (scratch[0] == 0xFFU) continue;
      if (has_defined_class_byte(scratch, action_class)) {
        copy_coordinate(output_bytes, scratch);
        break;
      }
    }
    if (output_bytes[0] != 0xFFU) break;
    copy_coordinate(current,
                    hooks.neighbor_coordinates(current, outer));
  }

  if (output_bytes[0] == 0xFFU) {
    std::uint32_t best_distance = 0xFFFFU;
    const auto width = hooks.map_width();
    const auto height = hooks.map_height();
    for (std::uint8_t y = 0; y < height; ++y) {
      for (std::uint8_t x = 0; x < width; ++x) {
        const std::uint8_t coordinate[2] = {x, y};
        if (!has_defined_class_byte(coordinate, action_class)) continue;
        const auto target_x = static_cast<std::uint8_t>(target);
        const auto target_y = static_cast<std::uint8_t>(target >> 8);
        const auto distance = static_cast<std::uint32_t>(
            (target_x >= x ? target_x - x : x - target_x) +
            (target_y >= y ? target_y - y : y - target_y));
        if (distance < best_distance) {
          best_distance = distance;
          output_bytes[0] = x;
          output_bytes[1] = y;
        }
      }
    }
  }

  return output;
}

}  // namespace caocao::native
