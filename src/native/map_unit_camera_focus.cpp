#include <caocao/native/map_unit_camera_focus.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::uintptr_t __fastcall default_initialize_pair(void* object) noexcept {
  return pointer_self_45f710(object);
}

std::uint8_t __fastcall default_record_state(
    void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

std::uintptr_t __fastcall default_record_coordinates(
    void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_403360(record);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_record_prefix(destination, source);
}

void __fastcall default_prepare_origin(
    void* object, void* unused_edx) noexcept {
  prepare_map_origin_motion_45461c(object, unused_edx);
}

void __fastcall default_center_origin(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept {
  set_map_origin_45503f(object, unused_edx, x, y);
}

void __fastcall default_resolve_cursor(
    void* object, void* unused_edx, const std::uint8_t* position) noexcept {
  resolve_map_cursor_4544d3(object, unused_edx, position);
}

void __fastcall default_reset_panel(
    void* record, void* unused_edx) noexcept {
  reset_forwarded_object_44049e(record, unused_edx);
}

constexpr MapUnitCameraFocusDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_record_state,
    &default_release_frame,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_prepare_origin,
    &default_center_origin,
    &default_resolve_cursor,
    &default_reset_panel,
};

MapUnitCameraFocusDependencies dependencies = kDefaultDependencies;

}  // namespace

MapUnitCameraFocusDependencies&
map_unit_camera_focus_dependencies() noexcept {
  return dependencies;
}

void reset_map_unit_camera_focus_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall focus_map_on_unit_455298(
    void* object, void* unused_edx, std::uint32_t unit_index) noexcept {
  std::array<std::uint8_t, 2> position{};
  auto& hooks = map_unit_camera_focus_dependencies();
  (void)hooks.initialize_pair_45f710(position.data());

  auto* const record = differential_unit_record_4b2c50(unit_index & 0xFFU);
  if (hooks.record_state_418c90(record, nullptr) != 2U) return;

  while (render_frame_lock_count_497a70() > 0U) {
    hooks.release_frame_41e5f6();
  }

  const auto coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.record_coordinates_403360(record, nullptr));
  (void)hooks.copy_coordinates_4065a0(
      position.data(), nullptr, coordinates);
  hooks.prepare_origin_45461c(object, unused_edx);
  hooks.center_origin_45503f(
      object, nullptr, position[0], position[1]);
  hooks.resolve_cursor_4544d3(
      object, nullptr, position.data());
  hooks.reset_panel_44049e(record, nullptr);
}

}  // namespace caocao::native
