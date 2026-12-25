#include <caocao/native/window_paint_runtime.hpp>

#include <caocao/native/startup_heap.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_paint_tiled.hpp>
#include <caocao/native/window_palette.hpp>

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

constexpr std::uint32_t kChildWindowStyle = 0x40000000U;
constexpr std::uint32_t kBackgroundRegistration = 0x0047127cU;
constexpr std::uint32_t kBorderRegistration = 0x0047126dU;
constexpr std::int32_t kSystemFaceColor = 0x0f;

struct alignas(4) PaintResourceStorage {
  std::array<std::byte, 0x540> bytes{};
};

std::uint32_t palette_storage{};
PaintResourceStorage background_storage{};
PaintResourceStorage border_storage{};
std::uint8_t initialization_flags = 0;

constexpr std::uintptr_t kNativePaletteHolder = 0x00492E08U;
constexpr std::uintptr_t kNativeBackgroundResource = 0x004B6058U;
constexpr std::uintptr_t kNativeBorderResource = 0x004B6598U;
constexpr std::uintptr_t kNativeInitializationFlags = 0x004B66A4U;

std::uint8_t& initialization_flag_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeInitializationFlags);
  }
  return initialization_flags;
}

void __cdecl default_select_palette(
    void* palette, void* device_context,
    std::int32_t foreground) noexcept {
  select_holder_palette(palette, device_context, foreground);
}

std::uint32_t __stdcall default_get_window_long(
    void* window, std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetWindowLongA(
      static_cast<HWND>(window), index));
}

void* __stdcall default_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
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

std::int32_t __stdcall default_get_client_rect(
    void* window, std::int32_t* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void __cdecl default_initialize_resource(
    void* resource, std::int32_t width, std::int32_t height) noexcept {
  (void)initialize_stride_blocks(
      resource, nullptr, static_cast<std::uint32_t>(width),
      static_cast<std::uint32_t>(height));
}

std::int32_t __cdecl default_register_exit(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

std::uint32_t __cdecl default_draw_tiled_background(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept {
  return draw_tiled_background(
      resource, device_context, color, rectangle, point, mode);
}

std::uint32_t __stdcall default_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

void* __stdcall default_create_solid_brush(std::uint32_t color) noexcept {
  return static_cast<void*>(::CreateSolidBrush(static_cast<COLORREF>(color)));
}

std::int32_t __stdcall default_fill_rectangle(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    reinterpret_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

void* __stdcall default_create_rectangle_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  return static_cast<void*>(::CreateRectRgn(left, top, right, bottom));
}

std::int32_t __stdcall default_select_clip_region(
    void* device_context, void* region) noexcept {
  return ::SelectClipRgn(static_cast<HDC>(device_context),
                         static_cast<HRGN>(region));
}

constexpr WindowPaintRuntimeDependencies kDefaultDependencies{
    &default_select_palette,
    &default_get_window_long,
    &default_get_parent,
    &default_client_to_screen,
    &default_screen_to_client,
    &default_get_client_rect,
    &default_initialize_resource,
    &default_register_exit,
    &default_draw_tiled_background,
    &default_get_system_color,
    &default_create_solid_brush,
    &default_fill_rectangle,
    &default_delete_object,
    &default_create_rectangle_region,
    &default_select_clip_region,
};

WindowPaintRuntimeDependencies dependencies = kDefaultDependencies;

void copy_rectangle(
    std::int32_t* destination, const std::int32_t* source) noexcept {
  std::memcpy(destination, source, 4U * sizeof(std::int32_t));
}

}  // namespace

WindowPaintRuntimeDependencies&
window_paint_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_window_paint_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  initialization_flag_storage() = 0;
  palette_storage = {};
  background_storage = {};
  border_storage = {};
}

std::uint8_t window_paint_initialization_flags() noexcept {
  return initialization_flag_storage();
}

void set_window_paint_initialization_flags(std::uint8_t flags) noexcept {
  initialization_flag_storage() = flags;
}

void* window_paint_palette_object() noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(kNativePaletteHolder)
             : static_cast<void*>(&palette_storage);
}

void* window_paint_background_resource() noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(kNativeBackgroundResource)
             : static_cast<void*>(&background_storage);
}

void* window_paint_border_resource() noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(kNativeBorderResource)
             : static_cast<void*>(&border_storage);
}

std::uint32_t __cdecl draw_window_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  dependencies.select_palette(
      window_paint_palette_object(), device_context, 1);

  void* root_window = window;
  while ((dependencies.get_window_long(root_window, -0x10) &
          kChildWindowStyle) == kChildWindowStyle) {
    root_window = dependencies.get_parent(root_window);
  }

  std::int32_t local_point[2]{};
  if (point == nullptr) {
    (void)dependencies.client_to_screen(window, local_point);
    (void)dependencies.screen_to_client(root_window, local_point);
  } else {
    local_point[0] = point[0];
    local_point[1] = point[1];
  }

  std::int32_t local_rectangle[4]{};
  if (rectangle == nullptr) {
    (void)dependencies.get_client_rect(window, local_rectangle);
  } else {
    copy_rectangle(local_rectangle, rectangle);
  }

  auto& flags = initialization_flag_storage();
  if ((flags & 1U) == 0U) {
    flags = static_cast<std::uint8_t>(flags | 1U);
    dependencies.initialize_resource(
        window_paint_background_resource(), 8, 5);
    (void)dependencies.register_exit(kBackgroundRegistration);
  }
  if ((flags & 2U) == 0U) {
    flags = static_cast<std::uint8_t>(flags | 2U);
    dependencies.initialize_resource(
        window_paint_border_resource(), 1, 1);
    (void)dependencies.register_exit(kBorderRegistration);
  }

  if (color == dependencies.get_system_color(kSystemFaceColor)) {
    return dependencies.draw_tiled_background(
        window_paint_background_resource(), device_context, color,
        local_rectangle, local_point, mode);
  }

  const auto rendered = dependencies.draw_tiled_background(
      window_paint_border_resource(), device_context, color,
      local_rectangle, local_point, mode);
  if (rendered == 0U) {
    void* const brush = dependencies.create_solid_brush(color);
    (void)dependencies.fill_rectangle(
        device_context, local_rectangle, brush);
    (void)dependencies.delete_object(brush);
  }
  return 1;
}

void __cdecl draw_window_border(
    void* device_context, void* window, std::uint32_t color,
    std::int32_t mode, std::int32_t* point) noexcept {
  if (draw_window_background(
          device_context, window, color, nullptr, mode, point) != 0U) {
    void* const region =
        dependencies.create_rectangle_region(0, 0, 0, 0);
    (void)dependencies.select_clip_region(device_context, region);
    (void)dependencies.delete_object(region);
  }
}

}  // namespace caocao::native
