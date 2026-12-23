#include <caocao/native/action_move_commit.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_panel_update_sequence.hpp>
#include <caocao/native/action_path_search.hpp>
#include <caocao/native/action_unit_tile_advance.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCameraObject = 0x004B4250U;
constexpr std::uintptr_t kMapState = 0x004B3D08U;
constexpr std::uint8_t kNoRoute = 0xFFU;

std::uint8_t __fastcall default_configuration_type(
    const void* unit, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit));
}

std::uint32_t __fastcall default_mask_is_set(
    const void* unit, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(unit, mask);
}

std::uint32_t __cdecl default_coordinates_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes(left, right);
}

const std::uint8_t* __cdecl default_neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

void __fastcall default_update_panel(
    void* unit, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  update_action_panel_run(unit, nullptr, mode, unit_index, selected_index);
}

void __fastcall default_center_camera(
    void* camera, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(camera, nullptr, x, y);
}

void __fastcall default_begin_move(void* unit, void*) noexcept {
  (void)forward_default_refresh_map(unit, nullptr);
}

void __fastcall default_set_bits(void* unit, std::uint32_t bits) noexcept {
  set_byte_bits(unit, bits);
}

std::uint32_t __fastcall default_refresh_record(void* unit, void*) noexcept {
  return refresh_forwarded_record(unit, nullptr);
}

void __fastcall default_refresh_map(void* state, void*) noexcept {
  initialize_map_render(state, nullptr);
}

constexpr ActionMoveCommitDependencies kDefaultDependencies = {
    &default_configuration_type,
    &action_range_selection_state,
    &default_mask_is_set,
    &default_coordinates_equal,
    &action_search_path,
    &default_neighbor,
    &default_update_panel,
    &default_center_camera,
    &default_begin_move,
    &advance_action_unit_tile,
    &default_set_bits,
    &default_refresh_record,
    &default_refresh_map,
};

ActionMoveCommitDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionMoveCommitDependencies& action_move_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_move_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_selected_action_route(void* unit, void*) noexcept {
  auto& hooks = action_move_commit_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  auto* const coordinate = bytes + 6U;
  auto& selection = hooks.selection_state();
  if (hooks.configuration_type(unit, nullptr) != 2U) return;
  if (selection.selected_coordinate[0] == kNoRoute) return;
  if (hooks.coordinates_equal(
          selection.selected_coordinate.data(), coordinate) != 0U) {
    return;
  }

  auto* const route = hooks.search_path(
      unit, nullptr, selection.selected_coordinate.data(), coordinate,
      kNoRoute, 0U);
  if (route[0] == kNoRoute) return;

  if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U) {
    hooks.update_panel(unit, nullptr, 0U, kNoRoute, kNoRoute);
  } else {
    hooks.center_camera(
        reinterpret_cast<void*>(kCameraObject), nullptr,
        coordinate[0], coordinate[1]);
  }
  hooks.begin_move(unit, nullptr);

  std::uint32_t route_index = 0U;
  std::uint8_t transition_count = 0U;
  while (hooks.coordinates_equal(
             selection.selected_coordinate.data(), coordinate) == 0U) {
    const auto direction = route[route_index];
    const auto* const next = hooks.neighbor(coordinate, direction);
    const std::uint8_t destination[2] = {next[0], next[1]};
    if (destination[0] != kNoRoute) {
      hooks.advance_tile(unit, nullptr, direction);
      coordinate[0] = destination[0];
      coordinate[1] = destination[1];
      if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U &&
          transition_count > 99U) {
        ++transition_count;
      }
    }
    ++route_index;
  }

  if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U) {
    hooks.set_bits(unit, 4U);
  }
  (void)hooks.refresh_record(unit, nullptr);
  hooks.refresh_map(reinterpret_cast<void*>(kMapState), nullptr);
}

}  // namespace caocao::native
