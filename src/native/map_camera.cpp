#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_region_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/window_object_state.hpp>
#include <caocao/native/window_placement.hpp>
#include <caocao/native/window_state.hpp>

#include <Windows.h>

#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t wrapping_add(std::int32_t left,
                          std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) +
                      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) -
                      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_multiply(std::int32_t value,
                               std::int32_t factor) noexcept {
  return signed_value(static_cast<std::uint32_t>(value) *
                      static_cast<std::uint32_t>(factor));
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return (static_cast<const std::uint8_t*>(object))[offset];
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void __fastcall default_render_region_45218f(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  render_map_region_45218f(
      object, unused_edx, x, y, width, height);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame_41e5db();
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

std::int32_t __stdcall default_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return get_window_state_invalidate_rect_entry()(window, rectangle, erase);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return get_repaint_window_entry()(window);
}

void __fastcall default_refresh_region_453b13(
    void* object, void* unused_edx) noexcept {
  refresh_map_region_453b13(object, unused_edx);
}

void __fastcall default_refresh_viewport_44a6db(
    void* state, void* unused_edx) noexcept {
  refresh_map_viewport_44a6db(state, unused_edx);
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::uint8_t* __fastcall default_lookup_container_47fa40(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer_47fa40(object, offset, first_index, count)));
}

void __cdecl default_draw_border(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept {
  draw_map_viewport_border_4611fa(left, top, right, bottom, restore);
}

void __fastcall default_refresh_state_453e32(
    void* object, void* unused_edx) noexcept {
  refresh_map_state_453e32(object, unused_edx);
}

void __fastcall default_move_camera_454b7e(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  move_map_camera_454b7e(object, unused_edx, x, y, mode);
}

void* __fastcall default_lookup_container_40e090(
    void* object, void*) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_initial_probe_40e090(object)));
}

void __fastcall default_draw_reachable_44a436(
    void* state, void* unused_edx) noexcept {
  draw_map_reachable_area_44a436(state, unused_edx);
}

void* __stdcall default_set_active_window(void* window) noexcept {
  return get_set_active_window_entry()(window);
}

std::uint8_t __cdecl default_subtract_47fad0(
    std::uint32_t first, std::uint32_t second) noexcept {
  return byte_saturating_subtract_47fad0(first, second);
}

void __fastcall default_refresh_subregion_453b48(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  refresh_map_subregion_453b48(
      object, unused_edx, x, y, width, height);
}

void __fastcall default_prepare_origin_motion_45461c(
    void* object, void* unused_edx) noexcept {
  prepare_map_origin_motion_45461c(object, unused_edx);
}

std::uint8_t* __fastcall default_map_dimensions_461c70(
    const void* object, void*) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      pointer_offset_461c70(object));
}

void __cdecl default_store_origin_x_455db9(
    void* object, std::uint32_t value) noexcept {
  store_u32_455db9(object, value);
}

void __cdecl default_store_origin_y_455de0(
    void* object, std::uint32_t value) noexcept {
  store_u32_455de0(object, value);
}

void __fastcall default_reset_object_460d59(
    void* object, void* unused_edx) noexcept {
  reset_window_object_distance_460d59(object, unused_edx);
}

std::int32_t __stdcall default_release_capture() noexcept {
  return ::ReleaseCapture();
}

constexpr MapCameraRegionDependencies kDefaultRegionDependencies = {
    &default_render_region_45218f,
    &default_retain_frame,
    &default_release_frame,
};

constexpr MapCameraMoveDependencies kDefaultMoveDependencies = {
    &default_is_window_visible,
    &default_refresh_region_453b13,
    &default_refresh_viewport_44a6db,
    &default_retain_frame,
    &default_release_frame,
};

constexpr MapCameraSizeDependencies kDefaultSizeDependencies = {
    &default_send_message,
    &default_refresh_state_453e32,
    &default_move_camera_454b7e,
    &default_invalidate_rect,
    &default_update_window,
};

constexpr MapCameraBorderDependencies kDefaultBorderDependencies = {
    &default_is_window_visible,
    &default_retain_frame,
    &default_release_frame,
    &configure_selected_primary_surface_47d1f1,
    &default_lookup_container_47fa40,
    &capture_surface_bitmap_47e251,
    &draw_surface_rectangle_47dbc3,
    &draw_surface_bitmap_47e09b,
};

constexpr MapCameraViewportDependencies kDefaultViewportDependencies = {
    &select_surface_draw_base_47cae3,
    &set_selected_surface_mode_47d1ca,
    &default_draw_border,
};

constexpr MapCameraReachableAreaDependencies
    kDefaultReachableAreaDependencies = {
        &select_surface_draw_base_47cae3,
        &set_selected_surface_mode_47d1ca,
        &configure_selected_primary_surface_47d1f1,
        &draw_surface_rectangle_47dbc3,
};

constexpr MapCameraInitializationDependencies
    kDefaultInitializationDependencies = {
        &select_surface_draw_base_47cae3,
        &set_selected_surface_mode_47d1ca,
        &configure_selected_primary_surface_47d1f1,
        &default_retain_frame,
        &default_lookup_container_40e090,
        &draw_surface_bitmap_47e09b,
        &default_draw_reachable_44a436,
        &default_refresh_viewport_44a6db,
        &default_release_frame,
        &default_set_active_window,
};

constexpr MapCameraCursorDependencies kDefaultCursorDependencies = {
    &default_subtract_47fad0,
    &default_refresh_subregion_453b48,
};

constexpr MapCameraDragFinishDependencies kDefaultDragFinishDependencies = {
    &default_prepare_origin_motion_45461c,
    &set_pane_borders_44a842,
    &default_map_dimensions_461c70,
    &default_store_origin_x_455db9,
    &default_store_origin_y_455de0,
    &default_reset_object_460d59,
    &default_release_capture,
    &select_surface_draw_base_47cae3,
};

MapCameraRegionDependencies region_dependencies = kDefaultRegionDependencies;
MapCameraMoveDependencies move_dependencies = kDefaultMoveDependencies;
MapCameraSizeDependencies size_dependencies = kDefaultSizeDependencies;
MapCameraBorderDependencies border_dependencies = kDefaultBorderDependencies;
MapCameraViewportDependencies viewport_dependencies =
    kDefaultViewportDependencies;
MapCameraReachableAreaDependencies reachable_area_dependencies =
    kDefaultReachableAreaDependencies;
MapCameraInitializationDependencies initialization_dependencies =
    kDefaultInitializationDependencies;
MapCameraCursorDependencies cursor_dependencies =
    kDefaultCursorDependencies;
MapCameraDragFinishDependencies drag_finish_dependencies =
    kDefaultDragFinishDependencies;

}  // namespace

MapCameraRegionDependencies& map_camera_region_dependencies() noexcept {
  return region_dependencies;
}

void reset_map_camera_region_dependencies() noexcept {
  region_dependencies = kDefaultRegionDependencies;
}

MapCameraMoveDependencies& map_camera_move_dependencies() noexcept {
  return move_dependencies;
}

void reset_map_camera_move_dependencies() noexcept {
  move_dependencies = kDefaultMoveDependencies;
}

MapCameraSizeDependencies& map_camera_size_dependencies() noexcept {
  return size_dependencies;
}

void reset_map_camera_size_dependencies() noexcept {
  size_dependencies = kDefaultSizeDependencies;
}

MapCameraBorderDependencies& map_camera_border_dependencies() noexcept {
  return border_dependencies;
}

void reset_map_camera_border_dependencies() noexcept {
  border_dependencies = kDefaultBorderDependencies;
}

MapCameraViewportDependencies& map_camera_viewport_dependencies() noexcept {
  return viewport_dependencies;
}

void reset_map_camera_viewport_dependencies() noexcept {
  viewport_dependencies = kDefaultViewportDependencies;
}

MapCameraReachableAreaDependencies&
map_camera_reachable_area_dependencies() noexcept {
  return reachable_area_dependencies;
}

void reset_map_camera_reachable_area_dependencies() noexcept {
  reachable_area_dependencies = kDefaultReachableAreaDependencies;
}

MapCameraInitializationDependencies&
map_camera_initialization_dependencies() noexcept {
  return initialization_dependencies;
}

void reset_map_camera_initialization_dependencies() noexcept {
  initialization_dependencies = kDefaultInitializationDependencies;
}

MapCameraCursorDependencies& map_camera_cursor_dependencies() noexcept {
  return cursor_dependencies;
}

void reset_map_camera_cursor_dependencies() noexcept {
  cursor_dependencies = kDefaultCursorDependencies;
}

MapCameraDragFinishDependencies&
map_camera_drag_finish_dependencies() noexcept {
  return drag_finish_dependencies;
}

void reset_map_camera_drag_finish_dependencies() noexcept {
  drag_finish_dependencies = kDefaultDragFinishDependencies;
}

void __fastcall refresh_map_region_453b13(
    void* object, void* unused_edx) noexcept {
  const auto& hooks = map_camera_region_dependencies();
  const auto x = static_cast<std::int32_t>(
      field_u32_455e44(object));
  const auto y = static_cast<std::int32_t>(
      field_u32_455e6b(object));
  hooks.render_region_45218f(
      object, unused_edx, 0U, 0U,
      static_cast<std::uint32_t>(x / 0x30),
      static_cast<std::uint32_t>(y / 0x30));
}

void __fastcall refresh_map_subregion_453b48(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  map_camera_region_dependencies().render_region_45218f(
      object, unused_edx, static_cast<std::uint32_t>(x),
      static_cast<std::uint32_t>(y), static_cast<std::uint32_t>(width),
      static_cast<std::uint32_t>(height));
}

void __fastcall resolve_map_cursor_4544d3(
    void* object, void* unused_edx, const std::uint8_t* position) noexcept {
  const auto origin_x = signed_value(load_u32(object, 0x04U));
  const auto origin_y = signed_value(load_u32(object, 0x08U));
  auto local_x = signed_value(
      static_cast<std::uint32_t>(position[0]) -
      static_cast<std::uint32_t>(origin_x / 0x30));
  auto local_y = signed_value(
      static_cast<std::uint32_t>(position[1]) -
      static_cast<std::uint32_t>(origin_y / 0x30));

  if (local_x < 0) return;
  if (local_x >= signed_value(load_u32(object, 0x14U)) / 0x30) return;
  if (local_y < 0) return;
  if (local_y >= signed_value(load_u32(object, 0x18U)) / 0x30) return;

  store_u8(object, 0x54U, static_cast<std::uint8_t>(local_x));
  store_u8(object, 0x55U, static_cast<std::uint8_t>(local_y));

  auto& hooks = map_camera_cursor_dependencies();
  const auto mode = load_u8(object, 0x61U);
  std::uint8_t width = 1;
  std::uint8_t height = 1;
  if (mode != 0U && mode <= 2U) {
    local_x = hooks.subtract_47fad0(
        static_cast<std::uint8_t>(local_x), 1U);
    local_y = hooks.subtract_47fad0(
        static_cast<std::uint8_t>(local_y), 1U);
    width = 3;
    height = 3;
  } else if (mode == 3U) {
    local_x = hooks.subtract_47fad0(
        static_cast<std::uint8_t>(local_x), 2U);
    local_y = hooks.subtract_47fad0(
        static_cast<std::uint8_t>(local_y), 2U);
    width = 5;
    height = 5;
  }

  hooks.refresh_subregion_453b48(
      object, unused_edx, static_cast<std::uint8_t>(local_x),
      static_cast<std::uint8_t>(local_y), width, height);
}

void __fastcall refresh_map_state_453e32(
    void* object, void* unused_edx) noexcept {
  if (field_u32_453e97(object) == 0U) return;
  auto& hooks = map_camera_region_dependencies();
  hooks.retain_frame_41e5db();
  store_u32_453e81(object, 0U);
  refresh_map_subregion_453b48(
      object, unused_edx, load_u8(object, 0x44), load_u8(object, 0x45),
      load_u8(object, 0x46), load_u8(object, 0x47));
  hooks.release_frame_41e5f6();
}

void __cdecl draw_map_viewport_border_4611fa(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept {
  auto& hooks = map_camera_border_dependencies();
  const auto popup = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().popup_window_4b5fd8));
  if (hooks.is_window_visible(popup) == 0) return;

  hooks.retain_frame_41e5db();
  hooks.configure_surface_47d1f1(0U, 0x12U, 0U);
  auto* container = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x004AF478U));
  const auto horizontal_width = wrapping_add(
      right, wrapping_subtract(1, left));
  const auto vertical_height = wrapping_add(
      bottom, wrapping_subtract(1, top));

  const auto lookup = [&](std::uintptr_t offset) {
    auto* bitmap = hooks.lookup_container_47fa40(
        container, nullptr, 0U, 0U, 4U);
    return bitmap + offset;
  };

  if (restore == 0) {
    hooks.capture_bitmap_47e251(
        left, top, static_cast<std::uint32_t>(horizontal_width), 1,
        lookup(0x10E00U));
    hooks.capture_bitmap_47e251(
        left, bottom, static_cast<std::uint32_t>(horizontal_width), 1,
        lookup(0x11300U));
    hooks.capture_bitmap_47e251(
        left, top, 1U, vertical_height,
        lookup(0x11800U));
    hooks.capture_bitmap_47e251(
        right, top, 1U, vertical_height,
        lookup(0x11D00U));
    hooks.draw_rectangle_47dbc3(left, top, right, bottom, 1);
  } else {
    hooks.draw_bitmap_47e09b(
        left, top, static_cast<std::uint32_t>(horizontal_width), 1,
        lookup(0x10E00U));
    hooks.draw_bitmap_47e09b(
        left, bottom, static_cast<std::uint32_t>(horizontal_width), 1,
        lookup(0x11300U));
    hooks.draw_bitmap_47e09b(
        left, top, 1U, vertical_height,
        lookup(0x11800U));
    hooks.draw_bitmap_47e09b(
        right, top, 1U, vertical_height,
        lookup(0x11D00U));
  }

  hooks.configure_surface_47d1f1(0U, 0x1FU, 0U);
  hooks.release_frame_41e5f6();
}

void __fastcall finish_map_drag_461157(
    void* object, void* unused_edx) noexcept {
  auto& hooks = map_camera_drag_finish_dependencies();
  if (load_u32(object, 0U) != 0U) {
    void* const geometry = window_layout_object_4b4250();
    void* const condition = fixed_condition_state_4b3d08();
    hooks.prepare_origin_motion_45461c(geometry, nullptr);
    hooks.set_pane_borders_44a842(
        condition, static_cast<const std::int32_t*>(object) + 0x0eU);

    const auto* dimensions =
        hooks.map_dimensions_461c70(condition, nullptr);
    const auto origin_x = wrapping_multiply(
        wrapping_subtract(signed_value(load_u32(object, 0x38U)),
                          static_cast<std::int32_t>(dimensions[0])),
        0x30) / 6;
    hooks.store_origin_x_455db9(
        geometry, static_cast<std::uint32_t>(origin_x));

    dimensions = hooks.map_dimensions_461c70(condition, nullptr);
    const auto origin_y = wrapping_multiply(
        wrapping_subtract(signed_value(load_u32(object, 0x3CU)),
                          static_cast<std::int32_t>(dimensions[1])),
        0x30) / 6;
    hooks.store_origin_y_455de0(
        geometry, static_cast<std::uint32_t>(origin_y));
    hooks.reset_object_460d59(object, unused_edx);
    (void)hooks.release_capture();
  }
  hooks.select_surface_47cae3(0);
}

void __fastcall refresh_map_viewport_44a6db(
    void* state, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = map_camera_viewport_dependencies();
  auto* bytes = static_cast<std::uint8_t*>(state);
  auto* camera = window_layout_object_4b4250();
  hooks.select_surface_47cae3(3);
  hooks.set_surface_mode_47d1ca(7U);

  if (load_u32(bytes, 0x51CU) != 0U) {
    hooks.draw_border_4611fa(
        signed_value(load_u32(bytes, 0x50CU)),
        signed_value(load_u32(bytes, 0x510U)),
        signed_value(load_u32(bytes, 0x514U)),
        signed_value(load_u32(bytes, 0x518U)), 1);
    store_u32(bytes, 0x51CU, 0U);
  }

  if (load_u32(bytes, 0x51CU) == 0U) {
    const auto origin_x = signed_value(field_u32_455da8(camera));
    const auto origin_y = signed_value(field_u32_455dcf(camera));
    const auto extent_x = signed_value(field_u32_455e44(camera));
    const auto extent_y = signed_value(field_u32_455e6b(camera));
    const auto left = wrapping_add(
        (wrapping_multiply(origin_x, 6)) / 0x30,
        static_cast<std::int32_t>(load_u8(bytes, 0x508U)));
    const auto top = wrapping_add(
        (wrapping_multiply(origin_y, 6)) / 0x30,
        static_cast<std::int32_t>(load_u8(bytes, 0x509U)));
    const auto right = wrapping_add(
        wrapping_subtract(left, 1),
        (wrapping_multiply(extent_x, 6)) / 0x30);
    const auto bottom = wrapping_add(
        wrapping_subtract(top, 1),
        (wrapping_multiply(extent_y, 6)) / 0x30);
    store_u32(bytes, 0x50CU, static_cast<std::uint32_t>(left));
    store_u32(bytes, 0x510U, static_cast<std::uint32_t>(top));
    store_u32(bytes, 0x514U, static_cast<std::uint32_t>(right));
    store_u32(bytes, 0x518U, static_cast<std::uint32_t>(bottom));
    hooks.draw_border_4611fa(left, top, right, bottom, 0);
    store_u32(bytes, 0x51CU, 1U);
  }

  hooks.select_surface_47cae3(0);
}

void __fastcall draw_map_reachable_area_44a436(
    void* state, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = map_camera_reachable_area_dependencies();
  hooks.select_surface_47cae3(3);
  hooks.set_surface_mode_47d1ca(7U);

  const auto state_x = static_cast<std::int32_t>(load_u8(state, 0x508U));
  const auto state_y = static_cast<std::int32_t>(load_u8(state, 0x509U));
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    const auto* record = differential_unit_record_4b2c50(index);
    if (record == nullptr || configuration_byte_0c(record) != 2U) continue;

    std::uint32_t color = 0xACU;
    switch (byte_if_at_most_three_43fc1a(record)) {
      case 0: color = 0x2AU; break;
      case 1: color = 0xADU; break;
      case 2: color = 0xACU; break;
      case 3: color = 0xACU; break;
      default: color = 0xACU; break;
    }
    hooks.configure_surface_47d1f1(4U, color, 0U);

    const auto coordinates = [record]() {
      return reinterpret_cast<const std::uint8_t*>(
          pointer_offset_403360(record));
    };
    const auto bottom = wrapping_add(
        wrapping_add(
            wrapping_multiply(static_cast<std::int32_t>(coordinates()[1]) + 1,
                              6),
            -2),
        state_y);
    const auto right = wrapping_add(
        wrapping_add(
            wrapping_multiply(static_cast<std::int32_t>(coordinates()[0]) + 1,
                              6),
            -2),
        state_x);
    const auto top = wrapping_add(
        wrapping_multiply(static_cast<std::int32_t>(coordinates()[1]), 6),
        state_y);
    const auto left = wrapping_add(
        wrapping_multiply(static_cast<std::int32_t>(coordinates()[0]), 6),
        state_x);
    hooks.draw_rectangle_47dbc3(left, top, right, bottom, 0);

    if (color == 0x2AU &&
        byte_mask_is_set_425af0(record, 2U) != 0U &&
        byte_mask_is_set_425af0(record, 4U) != 0U) {
      hooks.configure_surface_47d1f1(4U, 0x2EU, 0U);
      const auto inner_bottom = wrapping_add(
          wrapping_add(
              wrapping_multiply(
                  static_cast<std::int32_t>(coordinates()[1]) + 1, 6),
              -3),
          state_y);
      const auto inner_right = wrapping_add(
          wrapping_add(
              wrapping_multiply(
                  static_cast<std::int32_t>(coordinates()[0]) + 1, 6),
              -3),
          state_x);
      const auto inner_top = wrapping_add(
          wrapping_add(
              wrapping_multiply(static_cast<std::int32_t>(coordinates()[1]),
                                6),
              1),
          state_y);
      const auto inner_left = wrapping_add(
          wrapping_add(
              wrapping_multiply(static_cast<std::int32_t>(coordinates()[0]),
                                6),
              1),
          state_x);
      hooks.draw_rectangle_47dbc3(
          inner_left, inner_top, inner_right, inner_bottom, 0);
    }
  }

  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);
  hooks.select_surface_47cae3(0);
}

void __fastcall initialize_map_render_44a88a(
    void* state, void* unused_edx) noexcept {
  std::size_t camera_bytes = 0;
  auto* const camera = differential_global_object_4b4250(camera_bytes);
  const auto width = wrapping_multiply(
      signed_value(field_u32_455f7c(camera)) / 0x30, 6);
  const auto height = wrapping_multiply(
      signed_value(field_u32_455fa3(camera)) / 0x30, 6);
  auto& hooks = map_camera_initialization_dependencies();
  hooks.select_surface_47cae3(3);
  hooks.set_surface_mode_47d1ca(7U);
  hooks.configure_surface_47d1f1(0U, 0x12U, 0U);
  hooks.retain_frame_41e5db();
  auto* const bitmap = hooks.lookup_container_40e090(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AF478U)),
      nullptr);
  hooks.draw_bitmap_47e09b(
      static_cast<std::int32_t>(load_u8(state, 0x508U)),
      static_cast<std::int32_t>(load_u8(state, 0x509U)),
      static_cast<std::uint32_t>(width), height,
      static_cast<const std::uint8_t*>(bitmap));
  hooks.draw_reachable_44a436(state, unused_edx);
  store_u32(state, 0x51CU, 0U);
  hooks.refresh_viewport_44a6db(state, unused_edx);
  hooks.select_surface_47cae3(3);
  hooks.release_frame_41e5f6();
  hooks.select_surface_47cae3(0);
  hooks.configure_surface_47d1f1(4U, 0x12U, 0U);
  (void)hooks.set_active_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_handle_4b6a68())));
}

void __fastcall move_map_camera_454b7e(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  (void)unused_edx;
  auto target_x = x;
  auto target_y = y;
  const auto origin_x = signed_value(field_u32_455e44(object));
  const auto origin_y = signed_value(field_u32_455e6b(object));

  if (mode == 1U) {
    const auto origin_cell_x = origin_x / 0x10;
    const auto origin_cell_y = origin_y / 0x10;
    target_x = wrapping_subtract(target_x, origin_cell_x);
    target_y = wrapping_subtract(target_y, origin_cell_y);
    if (target_x < 0) target_x = 0;
    if (target_y < 0) target_y = 0;

    const auto dimensions = global_state_snapshot();
    const auto horizontal_limit = static_cast<std::int32_t>(
        dimensions.value_4b422c) * 3;
    const auto vertical_limit = static_cast<std::int32_t>(
        dimensions.value_4b422d) * 3;
    if (wrapping_add(target_x, origin_cell_x) > horizontal_limit) {
      target_x = wrapping_subtract(horizontal_limit, origin_cell_x);
    }
    if (wrapping_add(target_y, origin_cell_y) > vertical_limit) {
      target_y = wrapping_subtract(vertical_limit, origin_cell_y);
    }
  }

  const auto pixel_x = wrapping_multiply(target_x, 0x30);
  const auto pixel_y = wrapping_multiply(target_y, 0x30);
  auto& hooks = map_camera_move_dependencies();
  if (signed_value(field_u32_455da8(object)) != pixel_x ||
      signed_value(field_u32_455dcf(object)) != pixel_y) {
    hooks.retain_frame_41e5db();
    store_u32_455db9(object, static_cast<std::uint32_t>(pixel_x));
    store_u32_455de0(object, static_cast<std::uint32_t>(pixel_y));
    hooks.refresh_region_453b13(object, unused_edx);
    hooks.release_frame_41e5f6();
  }

  const auto popup = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().popup_window_4b5fd8));
  if (hooks.is_window_visible(popup) != 0) {
    hooks.refresh_viewport_44a6db(fixed_condition_state_4b3d08(), nullptr);
  }
}

void __cdecl handle_window_size_message_47bf83(
    void* window, std::uintptr_t wparam, std::uint32_t lparam) noexcept {
  auto& hooks = map_camera_size_dependencies();
  const auto sizing_window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      active_window_handle_4b6a8c()));
  hooks.send_message(
      sizing_window, 5U, wparam,
      static_cast<std::intptr_t>(static_cast<std::int32_t>(lparam)));

  auto* object = window_layout_object_4b4250();
  if (field_u32_455d83(object) == 0U) return;
  if (field_u32_453e97(object) != 0U) {
    hooks.refresh_state_453e32(object, nullptr);
  }

  const auto width = lparam & 0xFFFFU;
  const auto height = (lparam >> 16U) & 0xFFFFU;
  store_u32_455e55(object, width);
  store_u32_455e7c(
      object, height - field_u32_451a60(object));

  const auto horizontal_limit = signed_value(field_u32_455f7c(object));
  const auto vertical_limit = signed_value(field_u32_455fa3(object));
  const auto origin_x = signed_value(field_u32_455da8(object));
  const auto origin_y = signed_value(field_u32_455dcf(object));
  if (horizontal_limit <
      wrapping_add(origin_x, static_cast<std::int32_t>(width))) {
    store_u32_455db9(
        object,
        static_cast<std::uint32_t>(
            wrapping_subtract(horizontal_limit,
                              static_cast<std::int32_t>(width))));
  }
  if (vertical_limit <
      wrapping_add(wrapping_subtract(origin_y, 0x38),
                   static_cast<std::int32_t>(height))) {
    store_u32_455de0(
        object,
        static_cast<std::uint32_t>(
            wrapping_add(wrapping_subtract(vertical_limit,
                                           static_cast<std::int32_t>(height)),
                         0x38)));
  }

  hooks.move_camera_454b7e(
      object, nullptr,
      signed_value(field_u32_455da8(object)) / 0x30,
      signed_value(field_u32_455dcf(object)) / 0x30, 0U);
  hooks.invalidate_rect(window, nullptr, 1);
  hooks.update_window(window);
}

}  // namespace caocao::native
