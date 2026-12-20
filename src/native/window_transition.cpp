#include <caocao/native/window_transition.hpp>

#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_module_state.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/win32_image_wrappers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <bit>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowHandleOffset = 8U;
constexpr std::size_t kFirstStringObjectOffset = 0x18U;
constexpr std::size_t kSecondStringObjectOffset = 0x4cU;
constexpr std::size_t kThirdStringObjectOffset = 0x80U;
constexpr std::size_t kFirstSecondaryObjectOffset = 0xb4U;
constexpr std::size_t kSecondSecondaryObjectOffset = 0xe0U;

std::int32_t __stdcall default_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_lock_window_update(void* window) noexcept {
  return ::LockWindowUpdate(static_cast<HWND>(window));
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window),
                     static_cast<HDC>(device_context));
}

std::int32_t __stdcall default_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          static_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_get_client_rect(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall default_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::uint32_t __cdecl default_swap_heap_retry_480ff0(
    std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag_480ff0(value);
}

void* __cdecl default_allocate_heap_block_480fe0(
    std::uint32_t size) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      allocate_heap_block_480fe0(size)));
}

void __cdecl default_free_heap_block_481020(void* block) noexcept {
  free_heap_block_481020(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(block)));
}

void __cdecl default_select_surface_47cae3(
    std::int32_t surface_index) noexcept {
  select_surface_draw_base_47cae3(surface_index);
}

void __cdecl default_capture_surface_47e251(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap_47e251(x, y, width, height, bitmap);
}

std::int32_t __cdecl default_initialize_surface_payload_40979d(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept {
  return initialize_raw_surface_40979d(surface, bits, width, height);
}

std::int32_t __cdecl default_resize_surface_40995f(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept {
  return resize_raw_surface_40995f(surface, bits, width, height);
}

std::uint32_t __cdecl default_surface_height_409c11(
    const void* surface) noexcept {
  return nested_signed_absolute_409c11(surface);
}

std::uint32_t __cdecl default_surface_width_409bf2(
    const void* surface) noexcept {
  return nested_word_value_409bf2(surface);
}

void __cdecl default_destroy_surface_409caa(void* surface) noexcept {
  destroy_surface_409caa(surface);
}

std::int32_t __fastcall default_image_list_height_40b7bc(
    void* holder, void*) noexcept {
  return image_list_height_40b7bc(holder);
}

std::int32_t __fastcall default_image_list_width_40b78d(
    void* holder, void*) noexcept {
  return image_list_width_40b78d(holder);
}

std::int32_t __fastcall default_render_image_list_40a1c2(
    void* surface, void*, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) noexcept {
  return render_surface_image_list_40a1c2(
      surface, device_context, x, y, mask_flag, draw_flags);
}

void* __stdcall default_create_compatible_dc(void* device_context) noexcept {
  return get_create_compatible_device_context_entry()(device_context);
}

std::uint32_t __fastcall default_object_field_472840(
    void* object, void*) noexcept {
  return field_u32_472840(object);
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return get_select_object_entry()(device_context, object);
}

std::int32_t __stdcall default_bit_blt(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept {
  return get_bitblt_entry()(destination, destination_x, destination_y, width,
                            height, source, source_x, source_y,
                            raster_operation);
}

std::int32_t __stdcall default_delete_compatible_dc(
    void* device_context) noexcept {
  return get_delete_device_context_entry()(device_context);
}

void* __stdcall default_begin_paint(void* window, void* paint) noexcept {
  return get_begin_paint_entry()(window, paint);
}

std::int32_t __stdcall default_end_paint(
    void* window, const void* paint) noexcept {
  return get_end_paint_entry()(window, paint);
}

std::uint32_t __fastcall default_dispatch_window_message(
    void* object, void*, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  return dispatch_vtable_u32x3_return_at(
      object, 0x04U, static_cast<std::uint32_t>(message),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context)), parameter);
}

void __cdecl default_release_string_object_462d7c(void*) noexcept {
}

void __cdecl default_deactivate_string_object_462dc9(void*) noexcept {
}

void __cdecl default_release_secondary_object_46308d(void*) noexcept {
}

void __cdecl default_deactivate_secondary_object_463111(void*) noexcept {
}

void __fastcall default_attach_toolbar_46280a(
    void*, void*, void*) noexcept {
}

void* __stdcall default_create_toolbar(
    void* parent, std::uint32_t style, std::uint32_t id,
    std::int32_t bitmap_count, void* bitmap_instance,
    std::uint32_t bitmap_id, void* buttons, std::int32_t button_count,
    std::int32_t button_width, std::int32_t button_height,
    std::int32_t bitmap_width, std::int32_t bitmap_height,
    std::uint32_t structure_size) noexcept {
  return static_cast<void*>(::CreateToolbarEx(
      static_cast<HWND>(parent), style, id, bitmap_count,
      static_cast<HINSTANCE>(bitmap_instance),
      static_cast<UINT_PTR>(bitmap_id),
      reinterpret_cast<LPCTBBUTTON>(buttons), button_count, button_width,
      button_height, bitmap_width, bitmap_height, structure_size));
}

void* __stdcall default_create_window_ex(
    std::uint32_t extended_style, const void* class_name,
    const void* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height, void* parent,
    void* menu, void* instance, void* parameter) noexcept {
  return static_cast<void*>(::CreateWindowExA(
      extended_style, static_cast<LPCSTR>(class_name),
      static_cast<LPCSTR>(window_name), style, x, y, width, height,
      static_cast<HWND>(parent), static_cast<HMENU>(menu),
      static_cast<HINSTANCE>(instance), parameter));
}

void* __stdcall default_set_parent(void* child, void* parent) noexcept {
  return static_cast<void*>(::SetParent(static_cast<HWND>(child),
                                        static_cast<HWND>(parent)));
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height,
                      repaint);
}

std::uint32_t __fastcall default_load_surface_resource_40971d(
    void* surface, void*, void* instance, std::uint32_t resource_id) noexcept {
  return load_bitmap_resource_40971d(surface, instance, resource_id) ? 1U
                                                                   : 0U;
}

void* __fastcall default_create_text_window_462a32(
    void* object, void*, void* parent, void* companion,
    std::uint32_t field_value, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t selector) noexcept {
  return create_text_window_462a32(object, nullptr, parent, companion,
                                   field_value, x, y, width, height,
                                   selector);
}

void* __fastcall default_create_action_window_462f79(
    void* object, void*, void* parent, std::uint32_t bitmap_id,
    std::int32_t x, std::int32_t y, std::int32_t visible) noexcept {
  return create_action_window_462f79(object, nullptr, parent, bitmap_id, x, y,
                                     visible);
}

std::int32_t __stdcall default_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

void __fastcall default_image_list_size_40b7eb(
    void* holder, void*, std::int32_t* width,
    std::int32_t* height) noexcept {
  image_list_size_40b7eb(holder, nullptr, width, height);
}

void* __fastcall default_image_list_icon_40b80c(
    void* holder, void*) noexcept {
  return image_list_icon_40b80c(holder);
}

void __fastcall default_image_list_draw_40b75f(
    void* holder, void*, void* device_context, std::int32_t x,
    std::int32_t y) noexcept {
  image_list_draw_40b75f(holder, nullptr, device_context, x, y);
}

std::int32_t __stdcall default_draw_state(
    void* device_context, void* brush, void* callback, void* data,
    std::uint32_t parameter, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::DrawStateA(
      static_cast<HDC>(device_context), static_cast<HBRUSH>(brush),
      reinterpret_cast<DRAWSTATEPROC>(callback),
      reinterpret_cast<LPARAM>(data), static_cast<WPARAM>(parameter), x, y,
      width, height, flags);
}

std::int32_t __stdcall default_destroy_icon(void* icon) noexcept {
  return ::DestroyIcon(static_cast<HICON>(icon));
}

std::uint32_t __stdcall default_get_sys_color(
    std::int32_t index) noexcept {
  return ::GetSysColor(index);
}

void* __stdcall default_create_solid_brush(std::uint32_t color) noexcept {
  return ::CreateSolidBrush(color);
}

std::int32_t __stdcall default_fill_rect(
    void* device_context, const void* rectangle, void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    static_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::uint32_t __cdecl default_erase_background_47109e(
    void*, void*, const void*, std::int32_t, const void*) noexcept {
  return 0U;
}

void* __cdecl default_initialize_surface_409b08(
    void* object, void* device_context) noexcept {
  return initialize_surface_bitmap_409b08(object, device_context);
}

void* __cdecl default_refresh_surface_40a51c(void* object) noexcept {
  return refresh_surface_bitmap_40a51c(object);
}

WindowTransitionDependencies dependencies{
    &default_is_window,
    &default_lock_window_update,
    &retain_window_activation_462d7c,
    &release_window_activation_462dc9,
    &retain_window_surface_46308d,
    &release_window_surface_463111,
    &default_is_window_visible,
    &default_get_device_context,
    &default_release_device_context,
    &default_invalidate_rect,
    &default_update_window,
    &begin_visible_window_462bde,
    &end_visible_window_462cf4,
    &default_initialize_surface_409b08,
    &default_refresh_surface_40a51c,
    &default_get_client_rect,
    &default_send_message,
    &default_show_window,
    &default_set_window_pos,
    &default_swap_heap_retry_480ff0,
    &default_allocate_heap_block_480fe0,
    &default_free_heap_block_481020,
    &default_select_surface_47cae3,
    &default_capture_surface_47e251,
    &default_initialize_surface_payload_40979d,
    &default_resize_surface_40995f,
    &default_surface_height_409c11,
    &default_surface_width_409bf2,
    &default_destroy_surface_409caa,
    &default_image_list_height_40b7bc,
    &default_image_list_width_40b78d,
    &default_render_image_list_40a1c2,
    &default_create_compatible_dc,
    &default_object_field_472840,
    &default_select_object,
    &default_bit_blt,
    &default_delete_compatible_dc,
    &default_begin_paint,
    &default_end_paint,
    &default_dispatch_window_message,
    &default_create_toolbar,
    &default_attach_toolbar_46280a,
    &default_create_window_ex,
    &default_set_parent,
    &default_move_window,
    &default_load_surface_resource_40971d,
    &default_create_text_window_462a32,
    &default_create_action_window_462f79,
    &default_is_window_enabled,
    &default_image_list_size_40b7eb,
    &default_image_list_icon_40b80c,
    &default_image_list_draw_40b75f,
    &default_draw_state,
    &default_destroy_icon,
    &default_get_sys_color,
    &default_create_solid_brush,
    &default_fill_rect,
    &default_delete_object,
    &default_erase_background_47109e,
};

alignas(8) std::uint8_t transition_window_storage_4b6a98[0x110]{};

void* subobject(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void* object_window(void* object) noexcept {
  void* window = nullptr;
  std::memcpy(&window, subobject(object, kWindowHandleOffset),
              sizeof(window));
  return window;
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* load_pointer(const void* address) noexcept {
  void* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

}  // namespace

WindowTransitionDependencies& window_transition_dependencies() noexcept {
  return dependencies;
}

void* transition_window_object_4b6a98() noexcept {
  return transition_window_storage_4b6a98;
}

void reset_window_transition_dependencies() noexcept {
  dependencies = WindowTransitionDependencies{
      &default_is_window,
      &default_lock_window_update,
      &retain_window_activation_462d7c,
      &release_window_activation_462dc9,
      &retain_window_surface_46308d,
      &release_window_surface_463111,
      &default_is_window_visible,
      &default_get_device_context,
      &default_release_device_context,
      &default_invalidate_rect,
      &default_update_window,
      &begin_visible_window_462bde,
      &end_visible_window_462cf4,
      &default_initialize_surface_409b08,
      &default_refresh_surface_40a51c,
      &default_get_client_rect,
      &default_send_message,
      &default_show_window,
      &default_set_window_pos,
      &default_swap_heap_retry_480ff0,
      &default_allocate_heap_block_480fe0,
      &default_free_heap_block_481020,
      &default_select_surface_47cae3,
      &default_capture_surface_47e251,
      &default_initialize_surface_payload_40979d,
      &default_resize_surface_40995f,
      &default_surface_height_409c11,
      &default_surface_width_409bf2,
      &default_destroy_surface_409caa,
      &default_image_list_height_40b7bc,
      &default_image_list_width_40b78d,
      &default_render_image_list_40a1c2,
      &default_create_compatible_dc,
      &default_object_field_472840,
      &default_select_object,
      &default_bit_blt,
      &default_delete_compatible_dc,
      &default_begin_paint,
      &default_end_paint,
      &default_dispatch_window_message,
      &default_create_toolbar,
      &default_attach_toolbar_46280a,
      &default_create_window_ex,
      &default_set_parent,
      &default_move_window,
      &default_load_surface_resource_40971d,
      &default_create_text_window_462a32,
      &default_create_action_window_462f79,
      &default_is_window_enabled,
      &default_image_list_size_40b7eb,
      &default_image_list_icon_40b80c,
      &default_image_list_draw_40b75f,
      &default_draw_state,
      &default_destroy_icon,
      &default_get_sys_color,
      &default_create_solid_brush,
      &default_fill_rect,
      &default_delete_object,
      &default_erase_background_47109e,
  };
}

void begin_visible_window_462bde(void* object) noexcept {
  RECT rectangle{};
  (void)dependencies.get_client_rect(object_window(object), &rectangle);

  const auto width = static_cast<std::uint32_t>(rectangle.right) -
                     static_cast<std::uint32_t>(rectangle.left);
  const auto height = static_cast<std::uint32_t>(rectangle.bottom) -
                      static_cast<std::uint32_t>(rectangle.top);
  const auto byte_count = width * height;

  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0U);
  void* const bits = dependencies.allocate_heap_block_480fe0(byte_count);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);
  if (bits == nullptr) return;

  void* const window = object_window(object);
  void* const surface = subobject(object, 0x18U);
  dependencies.select_surface_47cae3(
      std::bit_cast<std::int32_t>(load_u32(subobject(object, 0x10U))));
  dependencies.capture_surface_47e251(
      0, 0, width, std::bit_cast<std::int32_t>(height),
      static_cast<std::uint8_t*>(bits));
  (void)dependencies.initialize_surface_payload_40979d(
      surface, bits, width, height);

  void* const device_context = dependencies.get_device_context(window);
  const auto bitmap = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(
          dependencies.initialize_surface_409b08(surface, device_context)));
  (void)dependencies.send_message(window, 0x172U, 0U, bitmap);
  (void)dependencies.release_device_context(window, device_context);
  (void)dependencies.show_window(
      load_pointer(subobject(object, 0x0cU)), 0);
  dependencies.select_surface_47cae3(0);
  dependencies.free_heap_block_481020(bits);
}

void end_visible_window_462cf4(void* object) noexcept {
  void* const window = object_window(object);
  if (dependencies.send_message(window, 0x173U, 0U, 0U) != 0) {
    (void)dependencies.show_window(
        load_pointer(subobject(object, 0x0cU)), 5);
    (void)dependencies.send_message(window, 0x172U, 0U, 0U);

    void* const surface = subobject(object, 0x18U);
    const auto height = dependencies.surface_height_409c11(surface) + 2U;
    const auto width = dependencies.surface_width_409bf2(surface) + 2U;
    (void)dependencies.set_window_pos(
        window, nullptr, 0, 0, std::bit_cast<std::int32_t>(width),
        std::bit_cast<std::int32_t>(height), 0x26U);
  }
  dependencies.destroy_surface_409caa(subobject(object, 0x18U));
}

void retain_window_activation_462d7c(void* object) noexcept {
  void* const window = object_window(object);
  if (dependencies.is_window(window) != 0 &&
      dependencies.is_window_visible(
          load_pointer(subobject(object, 0x0cU))) != 0 &&
      load_u32(subobject(object, 0x14U)) == 0U) {
    dependencies.begin_visible_462bde(object);
  }
  store_u32(subobject(object, 0x14U),
            load_u32(subobject(object, 0x14U)) + 1U);
}

void release_window_activation_462dc9(void* object) noexcept {
  const auto remaining = load_u32(subobject(object, 0x14U)) - 1U;
  store_u32(subobject(object, 0x14U), remaining);
  if (remaining == 0U && dependencies.is_window(object_window(object)) != 0) {
    dependencies.end_visible_462cf4(object);
    return;
  }
  if (static_cast<std::int32_t>(remaining) < 0) {
    store_u32(subobject(object, 0x14U), 0U);
  }
}

void retain_window_surface_46308d(void* object) noexcept {
  void* const window = object_window(object);
  if (dependencies.is_window(window) != 0 &&
      load_u32(subobject(object, 0x0cU)) == 0U) {
    void* const device_context = dependencies.get_device_context(window);
    (void)dependencies.initialize_surface_409b08(
        subobject(object, 0x10U), device_context);
    (void)dependencies.release_device_context(window, device_context);
    (void)dependencies.invalidate_rect(window, nullptr, 0);
    (void)dependencies.update_window(window);
  }
  store_u32(subobject(object, 0x0cU),
            load_u32(subobject(object, 0x0cU)) + 1U);
}

void release_window_surface_463111(void* object) noexcept {
  const auto remaining = load_u32(subobject(object, 0x0cU)) - 1U;
  store_u32(subobject(object, 0x0cU), remaining);
  void* const window = object_window(object);
  if (remaining == 0U && dependencies.is_window(window) != 0) {
    (void)dependencies.refresh_surface_40a51c(subobject(object, 0x10U));
    (void)dependencies.invalidate_rect(window, nullptr, 0);
    (void)dependencies.update_window(window);
    return;
  }
  if (static_cast<std::int32_t>(remaining) < 0) {
    store_u32(subobject(object, 0x0cU), 0U);
  }
}

void set_window_image_list_46337d(
    void* object, void*, std::uint32_t image_list) noexcept {
  store_u32(subobject(object, 0x0cU), image_list);
  if (image_list == 0U) return;
  const auto height = static_cast<std::uint32_t>(
      dependencies.image_list_height_40b7bc(
          subobject(object, 0x0cU), nullptr)) + 2U;
  const auto width = static_cast<std::uint32_t>(
      dependencies.image_list_width_40b78d(
          subobject(object, 0x0cU), nullptr)) + 2U;
  (void)dependencies.set_window_pos(
      object_window(object), nullptr, 0, 0,
      std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(height), 6U);
}

void set_window_image_4633cf(
    void* object, void*, std::uint32_t image) noexcept {
  store_u32(subobject(object, 0x10U), image);
  if (load_u32(subobject(object, 0x0cU)) == 0U) return;
  void* const window = object_window(object);
  if (dependencies.is_window_visible(window) == 0) return;
  (void)dependencies.invalidate_rect(window, nullptr, 1);
  (void)dependencies.update_window(window);
}

void move_window_image_46341d(
    void* object, void*, std::uint32_t image_list,
    std::uint32_t image) noexcept {
  set_window_image_list_46337d(object, nullptr, image_list);
  set_window_image_4633cf(object, nullptr, image);
}

void* create_toolbar_46359e(
    void* object, void*, void* parent, std::uint32_t style,
    std::uint32_t id, std::int32_t bitmap_count, void* bitmap_instance,
    std::uint32_t bitmap_id, void* buttons, std::int32_t button_count,
    std::int32_t button_width, std::int32_t button_height,
    std::int32_t bitmap_width, std::int32_t bitmap_height,
    std::uint32_t structure_size) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    return object_window(object);
  }

  void* const created = dependencies.create_toolbar(
      parent, style, id, bitmap_count, bitmap_instance, bitmap_id, buttons,
      button_count, button_width, button_height, bitmap_width, bitmap_height,
      structure_size);
  store_u32(subobject(object, kWindowHandleOffset),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                created)));
  if (created != nullptr) {
    dependencies.attach_toolbar_46280a(object, nullptr, created);
  }
  store_u32(subobject(object, 0x0cU), 0U);
  store_u32(subobject(object, 0x10U),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                buttons)));
  store_u32(subobject(object, 0x14U),
            static_cast<std::uint32_t>(button_count));
  return created;
}

void* __fastcall create_text_window_462a32(
    void* object, void*, void* parent, void* companion,
    std::uint32_t field_value, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t selector) noexcept {
  void* const created = dependencies.create_window_ex(
      0U, reinterpret_cast<const void*>(0x0048e6b4U),
      reinterpret_cast<const void*>(0x004b6908U), 0x5000100eU, x, y,
      std::bit_cast<std::int32_t>(
          static_cast<std::uint32_t>(width) + 2U),
      std::bit_cast<std::int32_t>(
          static_cast<std::uint32_t>(height) + 2U),
      parent, nullptr,
      reinterpret_cast<void*>(program_instance_handle_4b6a60()), nullptr);
  store_u32(subobject(object, kWindowHandleOffset),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                created)));
  store_u32(subobject(object, 0x10U), field_value);
  if (created == nullptr) return created;

  dependencies.attach_toolbar_46280a(object, nullptr, created);
  if (dependencies.is_window(companion) == 0) return created;
  store_u32(subobject(object, 0x0cU),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                companion)));
  (void)dependencies.set_parent(companion, created);
  (void)dependencies.move_window(companion, 0, 0, width, height, 0);
  activate_window_content_462b2c(object, nullptr, selector);
  return created;
}

void* __fastcall create_action_window_462f79(
    void* object, void*, void* parent, std::uint32_t bitmap_id,
    std::int32_t x, std::int32_t y, std::int32_t visible) noexcept {
  const auto instance = reinterpret_cast<void*>(
      program_instance_handle_4b6a60());
  (void)dependencies.load_surface_resource_40971d(
      subobject(object, 0x10U), nullptr, instance, bitmap_id);
  const auto height = dependencies.surface_height_409c11(
      subobject(object, 0x10U));
  const auto width = dependencies.surface_width_409bf2(
      subobject(object, 0x10U));
  void* const created = dependencies.create_window_ex(
      0U, reinterpret_cast<const void*>(0x0048e6bcU),
      reinterpret_cast<const void*>(0x004b690cU), 0x4000000eU, x, y,
      std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(height), parent, nullptr, instance,
      nullptr);
  store_u32(subobject(object, kWindowHandleOffset),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                created)));
  if (created == nullptr) return created;

  dependencies.attach_toolbar_46280a(object, nullptr, created);
  if (load_u32(subobject(object, 0x0cU)) == 0U) {
    (void)dependencies.refresh_surface_40a51c(subobject(object, 0x10U));
  } else {
    void* const device_context = dependencies.get_device_context(created);
    (void)dependencies.initialize_surface_409b08(
        subobject(object, 0x10U), device_context);
    (void)dependencies.release_device_context(created, device_context);
  }
  set_action_window_visible_46305a(object, nullptr, visible);
  return created;
}

void* __fastcall construct_session_window_475d21(
    void* object, void*, void* parent) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    return object_window(object);
  }

  const auto instance = reinterpret_cast<void*>(
      program_instance_handle_4b6a60());
  (void)create_toolbar_46359e(
      object, nullptr, parent, 0x50000100U, 0x71U, 0x0dU, instance, 0x6aU,
      reinterpret_cast<void*>(0x0048e9b0U), 10, 0x18, 0x1c, 0, 0, 0x14U);
  void* const toolbar = object_window(object);
  if (toolbar != nullptr) {
    const auto metrics = window_module_metrics();
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x18U), nullptr, toolbar,
        reinterpret_cast<void*>(repaint_window_handle_4b6014()), 0x12U,
        0x10e, 2, std::bit_cast<std::int32_t>(metrics.value_486908),
        std::bit_cast<std::int32_t>(metrics.value_48690c), 0);
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x4cU), nullptr, toolbar,
        reinterpret_cast<void*>(repaint_window_handle_4b6018()), 0x13U,
        0x1bf, 2, std::bit_cast<std::int32_t>(metrics.value_486918),
        std::bit_cast<std::int32_t>(metrics.value_48691c), 0);
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x80U), nullptr, toolbar,
        reinterpret_cast<void*>(auxiliary_window_handle_4b5fdc()), 4U,
        0x156, 0x19, 200, 8, 0);
    (void)dependencies.create_action_window_462f79(
        subobject(object, 0xb4U), nullptr, toolbar, 0x15eU, 0x142, 0x16,
        0);
    (void)dependencies.create_action_window_462f79(
        subobject(object, 0xe0U), nullptr, toolbar, 0x15fU, 0x222, 0x16,
        0);
  }
  store_u32(subobject(object, 0x10cU), 0U);
  return object_window(object);
}

void* __fastcall construct_title_window_476063(
    void* object, void*, void* parent) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    return object_window(object);
  }

  const auto instance = reinterpret_cast<void*>(
      program_instance_handle_4b6a60());
  (void)create_toolbar_46359e(
      object, nullptr, parent, 0x50000100U, 0x71U, 0x0dU, instance,
      0x12eU, reinterpret_cast<void*>(0x0048ea78U), 0x0f, 0x18, 0x18, 0,
      0, 0x14U);
  void* const toolbar = object_window(object);
  if (toolbar != nullptr) {
    store_u32_46367b(object, 0x38U);
    const auto metrics = window_module_metrics();
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x18U), nullptr, toolbar,
        reinterpret_cast<void*>(auxiliary_window_handle_4b5fdc()), 4U,
        0x196, 1, std::bit_cast<std::int32_t>(metrics.value_486828),
        std::bit_cast<std::int32_t>(metrics.value_48682c), 0);
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x4cU), nullptr, toolbar,
        reinterpret_cast<void*>(repaint_window_handle_4b6014()), 0x12U,
        std::bit_cast<std::int32_t>(metrics.value_486900),
        std::bit_cast<std::int32_t>(metrics.value_486904),
        std::bit_cast<std::int32_t>(metrics.value_486908),
        std::bit_cast<std::int32_t>(metrics.value_48690c), 0);
    (void)dependencies.create_text_window_462a32(
        subobject(object, 0x80U), nullptr, toolbar,
        reinterpret_cast<void*>(repaint_window_handle_4b6018()), 0x13U,
        std::bit_cast<std::int32_t>(metrics.value_486910),
        std::bit_cast<std::int32_t>(metrics.value_486914), 0x80,
        std::bit_cast<std::int32_t>(metrics.value_48691c), 0);
  }
  return object_window(object);
}

void __cdecl draw_window_image_472403(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept {
  std::int32_t width = 0;
  std::int32_t height = 0;
  dependencies.image_list_size_40b7eb(
      holder, nullptr, &width, &height);

  const auto add = [](std::int32_t left, std::int32_t right) {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(left) +
        static_cast<std::uint32_t>(right));
  };
  const auto subtract = [](std::int32_t left, std::int32_t right) {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(left) -
        static_cast<std::uint32_t>(right));
  };

  const auto y = subtract(add(rectangle[3], rectangle[1]), height) / 2;
  const auto extent_offset = subtract(
      subtract(rectangle[3], rectangle[1]), height) / 2;
  const auto right_x = add(add(rectangle[0], extent_offset), 1);
  const auto left_x = subtract(
      subtract(subtract(rectangle[2], extent_offset), width), 1);
  const bool mirror = (flags & 0xffU & 2U) != 0U;

  if (enabled != 0) {
    dependencies.image_list_draw_40b75f(
        holder, nullptr, device_context, right_x, y);
    if (mirror) {
      dependencies.image_list_draw_40b75f(
          holder, nullptr, device_context, left_x, y);
    }
    return;
  }

  void* const icon = dependencies.image_list_icon_40b80c(holder, nullptr);
  (void)dependencies.draw_state(
      device_context, nullptr, nullptr, icon, 0U, right_x, y, width, width,
      0x23U);
  if (mirror) {
    (void)dependencies.draw_state(
        device_context, nullptr, nullptr, icon, 0U, left_x, y, height,
        height, 0x23U);
  }
  (void)dependencies.destroy_icon(icon);
}

std::uint32_t handle_toolbar_window_message_463442(
    void* object, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  void* const window = object_window(object);
  if (message == 0x0a) {
    (void)dependencies.invalidate_rect(window, nullptr, 1);
  } else if (message == 0x0f) {
    std::array<std::uint8_t, 0x40> paint{};
    (void)dependencies.begin_paint(window, paint.data());
    void* paint_dc = nullptr;
    std::memcpy(&paint_dc, paint.data(), sizeof(paint_dc));
    if (load_u32(subobject(object, 0x0cU)) != 0U) {
      if (dependencies.is_window_enabled(window) != 0) {
        dependencies.image_list_draw_40b75f(
            subobject(object, 0x0cU), nullptr, paint_dc, 0, 0);
      } else {
        void* const icon = dependencies.image_list_icon_40b80c(
            subobject(object, 0x0cU), nullptr);
        const auto height = static_cast<std::uint32_t>(
            dependencies.image_list_height_40b7bc(
                subobject(object, 0x0cU), nullptr));
        const auto width = static_cast<std::uint32_t>(
            dependencies.image_list_width_40b78d(
                subobject(object, 0x0cU), nullptr));
        (void)dependencies.draw_state(
            paint_dc, nullptr, nullptr, icon, 0U, 0, 0,
            std::bit_cast<std::int32_t>(width),
            std::bit_cast<std::int32_t>(height), 0x23U);
        (void)dependencies.destroy_icon(icon);
      }
    }
    (void)dependencies.end_paint(window, paint.data());
    return 0U;
  } else if (message == 0x14) {
    if (dependencies.erase_background_47109e(
            device_context, window, nullptr, 1, nullptr) == 0U) {
      const auto color = dependencies.get_sys_color(0x0f);
      void* const brush = dependencies.create_solid_brush(color);
      RECT rectangle{};
      (void)dependencies.get_client_rect(window, &rectangle);
      (void)dependencies.fill_rect(device_context, &rectangle, brush);
      (void)dependencies.delete_object(brush);
    }
    return 0U;
  } else {
    return dependencies.dispatch_window_message(
        object, nullptr, message, device_context, parameter);
  }
  return dependencies.dispatch_window_message(
      object, nullptr, message, device_context, parameter);
}

void render_window_image_463183(void* object, std::int32_t mode) noexcept {
  void* const window = object_window(object);
  if (dependencies.is_window_visible(window) == 0) return;
  void* const device_context = dependencies.get_device_context(window);
  void* const surface = subobject(object, 0x10U);
  if (mode == 0) {
    (void)dependencies.render_image_list_40a1c2(
        surface, nullptr, device_context, 0, 0, 0, 1);
  } else {
    void* const compatible =
        dependencies.create_compatible_dc(device_context);
    (void)dependencies.select_object(
        compatible, reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            dependencies.object_field_472840(surface, nullptr))));
    for (const std::uint32_t operation : {0x00550009U, 0x008800C6U,
                                          0x00550009U}) {
      const auto height = dependencies.surface_height_409c11(surface);
      const auto width = dependencies.surface_width_409bf2(surface);
      (void)dependencies.bit_blt(
          device_context, 0, 0, std::bit_cast<std::int32_t>(width),
          std::bit_cast<std::int32_t>(height), compatible, 0, 0, operation);
    }
    (void)dependencies.delete_compatible_dc(compatible);
  }
  (void)dependencies.release_device_context(window, device_context);
}

std::uint32_t handle_window_message_4632b1(
    void* object, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  if (message != 0x0f) {
    return dependencies.dispatch_window_message(
        object, nullptr, message, device_context, parameter);
  }

  void* const window = object_window(object);
  std::array<std::uint8_t, 0x40> paint{};
  (void)dependencies.begin_paint(window, paint.data());
  void* paint_dc = nullptr;
  std::memcpy(&paint_dc, paint.data(), sizeof(paint_dc));
  (void)dependencies.render_image_list_40a1c2(
      subobject(object, 0x10U), nullptr, paint_dc, 0, 0, 0, 1);
  (void)dependencies.end_paint(window, paint.data());
  return 0;
}

void __fastcall activate_window_content_462b2c(
    void* object, void*, std::int32_t selector) noexcept {
  void* const window = object_window(object);
  void* const companion = load_pointer(subobject(object, 0x0cU));
  const auto activation_count = static_cast<std::int32_t>(
      load_u32(subobject(object, 0x14U)));

  if (selector == 0) {
    (void)dependencies.show_window(companion, 0);
    if (activation_count <= 0) return;
    if (dependencies.send_message(window, 0x173U, 0, 0) == 0) return;

    (void)dependencies.send_message(window, 0x172U, 0, 0);
    const auto height = dependencies.surface_height_409c11(
        subobject(object, 0x18U));
    const auto width = dependencies.surface_width_409bf2(
        subobject(object, 0x18U));
    (void)dependencies.set_window_pos(
        window, nullptr, 0, 0,
        static_cast<std::int32_t>(width + 2U),
        static_cast<std::int32_t>(height + 2U), 0x26U);
    return;
  }

  if (activation_count == 0) {
    (void)dependencies.show_window(companion, 5);
    return;
  }
  dependencies.begin_visible_462bde(object);
}

void __fastcall refresh_window_surface_462e1a(
    void* object, void*) noexcept {
  if (static_cast<std::int32_t>(load_u32(
          subobject(object, 0x14U))) <= 0) {
    return;
  }

  std::array<std::int32_t, 4> client{};
  void* const window = object_window(object);
  (void)dependencies.get_client_rect(window, client.data());
  const auto width = static_cast<std::uint32_t>(
      client[2] - client[0]);
  const auto height = static_cast<std::uint32_t>(
      client[3] - client[1]);
  const auto previous_retry = dependencies.swap_heap_retry_480ff0(0);
  void* const capture = dependencies.allocate_heap_block_480fe0(
      width * height);
  (void)dependencies.swap_heap_retry_480ff0(previous_retry);
  if (capture == nullptr) return;

  dependencies.select_surface_47cae3(static_cast<std::int32_t>(
      load_u32(subobject(object, 0x10U))));
  dependencies.capture_surface_47e251(
      0, 0, width, static_cast<std::int32_t>(height),
      static_cast<std::uint8_t*>(capture));
  void* const surface = subobject(object, 0x18U);
  (void)dependencies.resize_surface_40995f(
      surface, capture, width, height);
  void* const device_context = dependencies.get_device_context(window);
  const auto parameter = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(
          dependencies.initialize_surface_409b08(
              surface, device_context)));
  (void)dependencies.send_message(window, 0x172U, 0, parameter);
  (void)dependencies.release_device_context(window, device_context);
  (void)dependencies.show_window(
      load_pointer(subobject(object, 0x0cU)), 0);
  dependencies.select_surface_47cae3(0);
  dependencies.free_heap_block_481020(capture);
}

void __fastcall set_window_content_visible_475e67(
    void* object, void*, std::int32_t selector) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    (void)dependencies.lock_window_update(object_window(object));
    activate_window_content_462b2c(
        subobject(object, 0x18U), nullptr, selector);
    activate_window_content_462b2c(
        subobject(object, 0x4cU), nullptr, selector);
    activate_window_content_462b2c(
        subobject(object, 0x80U), nullptr, selector);
    set_action_window_visible_46305a(
        subobject(object, 0xb4U), nullptr, selector);
    set_action_window_visible_46305a(
        subobject(object, 0xe0U), nullptr, selector);
    (void)dependencies.lock_window_update(nullptr);
  }
  store_u32(subobject(object, 0x10cU),
            static_cast<std::uint32_t>(selector));
}

void __fastcall refresh_selected_window_surface_475fc7(
    void* object, void*, std::int32_t selector) noexcept {
  if (dependencies.is_window(object_window(object)) == 0) return;
  if (selector == 0) {
    refresh_window_surface_462e1a(
        subobject(object, 0x18U), nullptr);
  } else if (selector == 1) {
    refresh_window_surface_462e1a(
        subobject(object, 0x4cU), nullptr);
  } else if (selector == 2) {
    refresh_window_surface_462e1a(
        subobject(object, 0x80U), nullptr);
  }
}

void release_transition_object_475efa(void* object) noexcept {
  dependencies.release_string_object_462d7c(
      subobject(object, kFirstStringObjectOffset));
  dependencies.release_string_object_462d7c(
      subobject(object, kSecondStringObjectOffset));
  dependencies.release_string_object_462d7c(
      subobject(object, kThirdStringObjectOffset));
  dependencies.release_secondary_object_46308d(
      subobject(object, kFirstSecondaryObjectOffset));
  dependencies.release_secondary_object_46308d(
      subobject(object, kSecondSecondaryObjectOffset));
}

void flush_transition_object_475f45(void* object) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    (void)dependencies.lock_window_update(object_window(object));
  }
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kFirstStringObjectOffset));
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kSecondStringObjectOffset));
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kThirdStringObjectOffset));
  if (dependencies.is_window(object_window(object)) != 0) {
    (void)dependencies.lock_window_update(nullptr);
  }
  dependencies.deactivate_secondary_object_463111(
      subobject(object, kFirstSecondaryObjectOffset));
  dependencies.deactivate_secondary_object_463111(
      subobject(object, kSecondSecondaryObjectOffset));
}

}  // namespace caocao::native
