#include <caocao/native/action_row_paint.hpp>

#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_paint_tiled.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogWindowOffset = 0x0cU;
constexpr std::size_t kControlWindowOffset = 0x10U;
constexpr std::size_t kColumnCountOffset = 0x14U;
constexpr std::size_t kFirstRowColorOffset = 0x28U;
constexpr std::size_t kSecondRowColorOffset = 0x2cU;
constexpr std::size_t kResourceStride = 0x10cU;
constexpr std::uint32_t kChildWindowStyle = 0x40000000U;
constexpr std::uintptr_t kNativeInitialized = 0x004B6050U;
constexpr std::uintptr_t kNativeResources = 0x004B6168U;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* field_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      read_field<std::uintptr_t>(object, offset));
}

void __fastcall default_initialize_resource(
    void* resource, void* unused_edx, std::uint32_t width,
    std::uint32_t height) noexcept {
  (void)initialize_stride_blocks(resource, unused_edx, width, height);
}

std::int32_t default_register_cleanup(std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

std::intptr_t __fastcall default_query_rectangle(
    void* object, void* unused_edx, void* rectangle) noexcept {
  return layout_action_panel_rectangle(object, unused_edx, rectangle);
}

std::intptr_t __fastcall default_query_item_count(
    void* object, void* unused_edx) noexcept {
  return query_action_panel_item_count(object, unused_edx);
}

std::int32_t __stdcall default_get_window_long(
    void* window, int index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

void* __stdcall default_get_parent(void* window) noexcept {
  return ::GetParent(static_cast<HWND>(window));
}

std::int32_t __stdcall default_client_to_screen(
    void* window, std::int32_t* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_screen_to_client(
    void* window, std::int32_t* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

void* __stdcall default_create_solid_brush(std::uint32_t color) noexcept {
  return ::CreateSolidBrush(color);
}

std::int32_t __stdcall default_fill_rectangle(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    reinterpret_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(object);
}

void* __stdcall default_create_pen(
    std::int32_t style, std::int32_t width, std::uint32_t color) noexcept {
  return ::CreatePen(style, width, color);
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context), object);
}

std::int32_t __stdcall default_move_to(
    void* device_context, std::int32_t x, std::int32_t y,
    std::int32_t* previous) noexcept {
  return ::MoveToEx(static_cast<HDC>(device_context), x, y,
                    reinterpret_cast<POINT*>(previous));
}

std::int32_t __stdcall default_line_to(
    void* device_context, std::int32_t x, std::int32_t y) noexcept {
  return ::LineTo(static_cast<HDC>(device_context), x, y);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

ActionRowPaintState state;

std::uint32_t& row_paint_initialized(ActionRowPaintState& value) noexcept {
  if (native_image_is_mapped() && &value == &state) {
    return action_row_paint_initialized_storage();
  }
  return value.initialized;
}

std::uint8_t* row_paint_resources(ActionRowPaintState& value) noexcept {
  if (native_image_is_mapped() && &value == &state) {
    return action_row_paint_resources_storage();
  }
  return value.resources.data();
}

const ActionRowPaintDependencies kDefaultDependencies = {
    &state,
    &default_initialize_resource,
    &default_register_cleanup,
    &default_query_rectangle,
    &default_query_item_count,
    &draw_tiled_background,
    &default_get_window_long,
    &default_get_parent,
    &default_client_to_screen,
    &default_screen_to_client,
    &default_create_solid_brush,
    &default_fill_rectangle,
    &default_delete_object,
    &default_create_pen,
    &default_select_object,
    &default_move_to,
    &default_line_to,
    &default_send_message,
};

ActionRowPaintDependencies dependencies = kDefaultDependencies;

void initialize_resources(ActionRowPaintDependencies& hooks) noexcept {
  auto& value = *hooks.state;
  auto& initialized = row_paint_initialized(value);
  if (initialized != 0U) return;
  initialized = 1U;
  auto* const resources = row_paint_resources(value);
  for (std::size_t index = 0; index < 4U; ++index) {
    hooks.initialize_resource(
        resources + index * kResourceStride, nullptr, 2U, 5U);
  }
  (void)hooks.register_cleanup(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&destroy_fixed_action_panel_objects)));
}

void* choose_resource(
    ActionRowPaintDependencies& hooks, const void* object,
    std::uint32_t row_color) noexcept {
  const auto first_color =
      read_field<std::uint32_t>(object, kFirstRowColorOffset);
  const auto second_color =
      read_field<std::uint32_t>(object, kSecondRowColorOffset);
  std::size_t selected = 3U;
  if (row_color == first_color) {
    selected = 0U;
  } else if (row_color == second_color) {
    selected = 1U;
  } else if (row_color == 0x010000aaU) {
    selected = 2U;
  }
  return row_paint_resources(*hooks.state) + selected * kResourceStride;
}

}  // namespace

ActionRowPaintDependencies& action_row_paint_dependencies() noexcept {
  return dependencies;
}

void reset_action_row_paint_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionRowPaintState& action_row_paint_state() noexcept {
  return state;
}

std::uint32_t& action_row_paint_initialized_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeInitialized);
  }
  return state.initialized;
}

std::uint8_t* action_row_paint_resources_storage() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeResources);
  }
  return state.resources.data();
}

void __fastcall paint_action_row_background(
    void* object, void* device_context, std::int32_t row_index,
    std::uint32_t row_color) noexcept {
  auto& hooks = dependencies;
  initialize_resources(hooks);
  void* const resource = choose_resource(hooks, object, row_color);

  void* top_window = field_pointer(object, kDialogWindowOffset);
  while ((static_cast<std::uint32_t>(
              hooks.get_window_long(top_window, -16)) &
          kChildWindowStyle) == kChildWindowStyle) {
    top_window = hooks.get_parent(top_window);
  }

  std::array<std::int32_t, 2> point{};
  void* const control_window = field_pointer(object, kControlWindowOffset);
  (void)hooks.client_to_screen(control_window, point.data());
  (void)hooks.screen_to_client(top_window, point.data());

  std::array<std::int32_t, 4> rectangle{};
  (void)hooks.query_rectangle(object, nullptr, rectangle.data());
  const auto item_count = hooks.query_item_count(object, nullptr);
  const auto row_height = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle[3]) -
      static_cast<std::uint32_t>(rectangle[1]));
  if (item_count <= row_index) {
    const auto unsigned_height = static_cast<std::uint32_t>(row_height);
    const auto unsigned_count = static_cast<std::uint32_t>(item_count);
    const auto delta = unsigned_height *
        (static_cast<std::uint32_t>(row_index) - unsigned_count);
    rectangle[1] = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle[1]) + delta);
    rectangle[3] = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle[3]) + delta);
    point[1] = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(point[1]) +
        unsigned_height * unsigned_count);

    if (hooks.draw_tiled_background(
            resource, device_context, row_color, rectangle.data(),
            point.data(), 0) == 0U) {
      void* const brush = hooks.create_solid_brush(row_color);
      (void)hooks.fill_rectangle(device_context, rectangle.data(), brush);
      (void)hooks.delete_object(brush);
    }
  }

  void* const white_pen = hooks.create_pen(0, 1, 0x00ffffffU);
  void* const column_pen = hooks.create_pen(
      0, 1, row_color == 0x01000015U ? 0x00a4a0a0U : 0x00c0c0c0U);
  void* const previous_pen = hooks.select_object(device_context, column_pen);
  std::int32_t x = rectangle[0];
  const auto column_count =
      static_cast<std::uint32_t>(read_field<std::uint8_t>(
          object, kColumnCountOffset));
  for (std::uint32_t column = 0; column < column_count; ++column) {
    (void)hooks.select_object(device_context, white_pen);
    (void)hooks.move_to(device_context, x, rectangle[1], nullptr);
    (void)hooks.line_to(device_context, x, rectangle[3]);
    x = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(x) +
        static_cast<std::uint32_t>(hooks.send_message(
            control_window, 0x101dU, column, 0)));
    (void)hooks.select_object(device_context, column_pen);
    const auto edge = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(x) - 1U);
    (void)hooks.move_to(device_context, edge, rectangle[1], nullptr);
    (void)hooks.line_to(device_context, edge, rectangle[3]);
  }
  (void)hooks.select_object(device_context, previous_pen);
  (void)hooks.delete_object(white_pen);
  (void)hooks.delete_object(column_pen);
}

}  // namespace caocao::native
