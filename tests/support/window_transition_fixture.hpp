#pragma once

#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/window_transition.hpp>
#include <caocao/native/window_module_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_transition_test_support {

constexpr std::size_t kObjectSize = 0x110U;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window_valid = 0;
  std::uint32_t visible_valid = 0;
  std::uint32_t window_handle = 0;
  std::uint32_t visible_handle = 0;
  std::uint32_t activation_count = 0;
  std::uint32_t surface_count = 0;
  std::uint8_t object_seed = 0;
  std::int32_t client_left = 0;
  std::int32_t client_top = 0;
  std::int32_t client_right = 0;
  std::int32_t client_bottom = 0;
  std::uint32_t heap_retry_previous = 0;
  std::uint32_t allocation_result = 0;
  std::uint32_t payload_result = 1;
  std::uint32_t bitmap_result = 0;
  std::uint32_t message_173_result = 1;
  std::uint32_t surface_height = 0;
  std::uint32_t surface_width = 0;
  std::uint32_t renderer_index = 0;
  std::uint32_t image_list_height = 0;
  std::uint32_t image_list_width = 0;
  std::int32_t image_mode = 0;
  std::int32_t window_message = 0;
  std::uint32_t window_message_parameter = 0;
  std::uint32_t paint_dc = 0;
  std::uint32_t object_field = 0;
  std::uint32_t compatible_dc = 0;
  std::uint32_t dispatch_result = 0;
  std::uint32_t toolbar_parent = 0;
  std::uint32_t toolbar_style = 0;
  std::uint32_t toolbar_id = 0;
  std::uint32_t toolbar_bitmap_count = 0;
  std::uint32_t toolbar_bitmap_instance = 0;
  std::uint32_t toolbar_bitmap_id = 0;
  std::uint32_t toolbar_buttons = 0;
  std::uint32_t toolbar_button_count = 0;
  std::uint32_t toolbar_button_width = 0;
  std::uint32_t toolbar_button_height = 0;
  std::uint32_t toolbar_bitmap_width = 0;
  std::uint32_t toolbar_bitmap_height = 0;
  std::uint32_t toolbar_structure_size = 0;
  std::uint32_t toolbar_result = 0;
  std::uint32_t window_enabled_result = 0;
  std::uint32_t image_list_icon_result = 0;
  std::uint32_t draw_state_result = 0;
  std::uint32_t destroy_icon_result = 0;
  std::uint32_t system_color = 0;
  std::uint32_t solid_brush_result = 0;
  std::uint32_t fill_rect_result = 0;
  std::uint32_t delete_object_result = 0;
  std::uint32_t erase_background_result = 0;
  std::uint32_t draw_flags = 0;
  std::int32_t selector = 0;
  std::uint32_t child_field = 0;
  std::int32_t child_x = 0;
  std::int32_t child_y = 0;
  std::int32_t child_width = 0;
  std::int32_t child_height = 0;
  std::uint32_t create_window_result = 0;
  std::uint32_t child_window_result = 0;
  std::uint32_t action_window_result = 0;
  std::uint32_t program_instance = 0;
  std::uint32_t auxiliary_window = 0;
  std::uint32_t repaint_window_6014 = 0;
  std::uint32_t repaint_window_6018 = 0;
  caocao::native::WindowModuleMetrics module_metrics{};
  std::uint32_t load_surface_result = 1;
};

struct Context {
  const Vector* vector = nullptr;
  void* object = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint8_t generated_byte(
    std::uint8_t seed, std::size_t index,
    std::size_t stride, std::size_t addend) {
  return static_cast<std::uint8_t>(seed + index * stride + addend);
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      const auto mask = 0U - (crc & 1U);
      crc = (crc >> 1U) ^ (0xedb88320U & mask);
    }
  }
  return ~crc;
}

inline std::uint32_t method_offset(void* method_object) {
  return static_cast<std::uint32_t>(
      static_cast<std::uint8_t*>(method_object) -
      static_cast<std::uint8_t*>(context().object));
}

inline std::int32_t __stdcall record_is_window(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "iswindow=" + hex32(value) + ';';
  return context().vector->window_valid != 0 ? 1 : 0;
}

inline std::int32_t __stdcall record_lock_window_update(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "lock=" + hex32(value) + ';';
  return 1;
}

inline std::int32_t __stdcall record_is_window_visible(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "visible=" + hex32(value) + ';';
  return context().vector->visible_valid != 0 ? 1 : 0;
}

inline void* __stdcall record_get_device_context(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "getdc=" + hex32(value) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x50000000U));
}

inline std::int32_t __stdcall record_release_device_context(
    void* window, void* device_context) noexcept {
  context().trace += "releasedc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return 1;
}

inline std::int32_t __stdcall record_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  context().trace += "invalidate=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      std::to_string(erase) + ':' +
      (rectangle == nullptr ? "0" : "1") + ';';
  return 1;
}

inline std::int32_t __stdcall record_update_window(void* window) noexcept {
  context().trace += "update=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ';';
  return 1;
}

inline std::int32_t __stdcall record_get_client_rect(
    void* window, void* rectangle) noexcept {
  auto* const values = static_cast<std::int32_t*>(rectangle);
  values[0] = context().vector->client_left;
  values[1] = context().vector->client_top;
  values[2] = context().vector->client_right;
  values[3] = context().vector->client_bottom;
  context().trace += "client=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(values[0])) + ':' +
      hex32(static_cast<std::uint32_t>(values[1])) + ':' +
      hex32(static_cast<std::uint32_t>(values[2])) + ':' +
      hex32(static_cast<std::uint32_t>(values[3])) + ';';
  return 1;
}

inline std::int32_t __stdcall record_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().trace += "send=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(message) + ':' + hex32(wparam) + ':' + hex32(lparam) + ';';
  return message == 0x173U
             ? static_cast<std::int32_t>(context().vector->message_173_result)
             : 0x11111111;
}

inline std::int32_t __stdcall record_show_window(
    void* window, std::int32_t command) noexcept {
  context().trace += "show=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

struct ActionPanelShowWindowScope {
  caocao::native::ActionPanelRuntimeShowWindowEntry previous;

  ActionPanelShowWindowScope()
      : previous(caocao::native::action_panel_runtime_dependencies()
                     .show_window) {
    caocao::native::action_panel_runtime_dependencies().show_window =
        &record_show_window;
  }

  ~ActionPanelShowWindowScope() {
    caocao::native::action_panel_runtime_dependencies().show_window =
        previous;
  }
};

inline std::int32_t __stdcall record_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().trace += "setpos=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(insert_after))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(flags) + ';';
  return 1;
}

inline std::uint32_t __cdecl record_swap_heap_retry(
    std::uint32_t value) noexcept {
  const auto previous = value == 0U
                            ? context().vector->heap_retry_previous
                            : 0U;
  context().trace += "retry=" + hex32(value) + ':' + hex32(previous) + ';';
  return previous;
}

inline void* __cdecl record_allocate_heap(std::uint32_t size) noexcept {
  context().trace += "allocate=" + hex32(size) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->allocation_result));
}

inline void __cdecl record_free_heap(void* block) noexcept {
  context().trace += "free=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(block))) + ';';
}

inline void __cdecl record_select_surface(std::int32_t surface_index) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(surface_index)) + ';';
}

inline void __cdecl record_capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  context().trace += "capture=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ';';
}

inline std::int32_t __cdecl record_initialize_surface_payload(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept {
  context().trace += "payload=" + hex32(method_offset(surface)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bits))) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
  return static_cast<std::int32_t>(context().vector->payload_result);
}

inline std::int32_t __cdecl record_resize_surface(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept {
  context().trace += "resize=" + hex32(method_offset(surface)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bits))) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
  return static_cast<std::int32_t>(context().vector->payload_result);
}

inline std::uint32_t __cdecl record_surface_height(
    const void* surface) noexcept {
  context().trace += "height=" + hex32(method_offset(
      const_cast<void*>(surface))) + ';';
  return context().vector->surface_height;
}

inline std::uint32_t __cdecl record_surface_width(
    const void* surface) noexcept {
  context().trace += "width=" + hex32(method_offset(
      const_cast<void*>(surface))) + ';';
  return context().vector->surface_width;
}

inline void __cdecl record_destroy_surface(void* surface) noexcept {
  context().trace += "destroy=" + hex32(method_offset(surface)) + ';';
}

inline std::int32_t __fastcall record_image_list_height(
    void* holder, void*) noexcept {
  context().trace += "ilheight=" + hex32(method_offset(holder)) + ':' +
      hex32(context().vector->image_list_height) + ';';
  return static_cast<std::int32_t>(context().vector->image_list_height);
}

inline std::int32_t __fastcall record_image_list_width(
    void* holder, void*) noexcept {
  context().trace += "ilwidth=" + hex32(method_offset(holder)) + ':' +
      hex32(context().vector->image_list_width) + ';';
  return static_cast<std::int32_t>(context().vector->image_list_width);
}

inline std::int32_t __fastcall record_image_list_render(
    void* surface, void*, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) noexcept {
  context().trace += "render=" + hex32(method_offset(surface)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(mask_flag) + ':' +
      hex32(draw_flags) + ';';
  return 1;
}

inline void* __stdcall record_create_compatible_dc(
    void* device_context) noexcept {
  context().trace += "compatdc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->compatible_dc));
}

inline std::uint32_t __fastcall record_object_field_run(
    void* object, void*) noexcept {
  context().trace += "field472840=" + hex32(method_offset(object)) + ';';
  return context().vector->object_field;
}

inline void* __stdcall record_select_object(
    void* device_context, void* object) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x77777777U));
}

inline std::int32_t __stdcall record_bit_blt(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept {
  context().trace += "bitblt=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(destination))) + ':' +
      hex32(static_cast<std::uint32_t>(destination_x)) + ':' +
      hex32(static_cast<std::uint32_t>(destination_y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source))) + ':' +
      hex32(static_cast<std::uint32_t>(source_x)) + ':' +
      hex32(static_cast<std::uint32_t>(source_y)) + ':' +
      hex32(raster_operation) + ';';
  return 1;
}

inline std::int32_t __stdcall record_delete_compatible_dc(
    void* device_context) noexcept {
  context().trace += "deletedc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return 1;
}

inline void* __stdcall record_begin_paint(
    void* window, void* paint) noexcept {
  const auto value = context().vector->paint_dc;
  std::memcpy(paint, &value, sizeof(value));
  context().trace += "beginpaint=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(value) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::int32_t __stdcall record_end_paint(
    void* window, const void* paint) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, paint, sizeof(value));
  context().trace += "endpaint=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(value) + ';';
  return 1;
}

inline std::uint32_t __fastcall record_dispatch_window_message(
    void* object, void*, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  context().trace += "dispatch=" + hex32(method_offset(object)) + ':' +
      hex32(static_cast<std::uint32_t>(message)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(parameter) + ';';
  return context().vector->dispatch_result;
}

inline void* __stdcall record_create_toolbar(
    void* parent, std::uint32_t style, std::uint32_t id,
    std::int32_t bitmap_count, void* bitmap_instance,
    std::uint32_t bitmap_id, void* buttons, std::int32_t button_count,
    std::int32_t button_width, std::int32_t button_height,
    std::int32_t bitmap_width, std::int32_t bitmap_height,
    std::uint32_t structure_size) noexcept {
  context().trace += "create=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ':' +
      hex32(style) + ':' + hex32(id) + ':' +
      hex32(static_cast<std::uint32_t>(bitmap_count)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap_instance))) + ':' +
      hex32(bitmap_id) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(buttons))) + ':' +
      hex32(static_cast<std::uint32_t>(button_count)) + ':' +
      hex32(static_cast<std::uint32_t>(button_width)) + ':' +
      hex32(static_cast<std::uint32_t>(button_height)) + ':' +
      hex32(static_cast<std::uint32_t>(bitmap_width)) + ':' +
      hex32(static_cast<std::uint32_t>(bitmap_height)) + ':' +
      hex32(structure_size) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->toolbar_result));
}

inline void __fastcall record_attach_toolbar(
    void* object, void*, void* window) noexcept {
  context().trace += "attach=" + hex32(method_offset(object)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ';';
}

inline void* __stdcall record_create_window_ex(
    std::uint32_t extended_style, const void* class_name,
    const void* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height, void* parent,
    void* menu, void* instance, void* parameter) noexcept {
  context().trace += "createwindowex=" + hex32(extended_style) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(class_name))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window_name))) + ':' +
      hex32(style) + ':' + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(menu))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(instance))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parameter))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->create_window_result));
}

inline void* __stdcall record_set_parent(void* child, void* parent) noexcept {
  context().trace += "setparent=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(child))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x61616161U));
}

inline std::int32_t __stdcall record_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  context().trace += "move=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(repaint)) + ';';
  return 1;
}

inline std::uint32_t __fastcall record_load_surface_resource(
    void* surface, void*, void* instance, std::uint32_t resource_id) noexcept {
  context().trace += "loadsurface=" + hex32(method_offset(surface)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(instance))) + ':' +
      hex32(resource_id) + ';';
  return context().vector->load_surface_result;
}

inline void* __fastcall record_create_text_window(
    void* object, void*, void* parent, void* companion,
    std::uint32_t field_value, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t selector) noexcept {
  context().trace += "child=" + hex32(method_offset(object)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(companion))) + ':' +
      hex32(field_value) + ':' + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(selector)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->child_window_result));
}

inline void* __fastcall record_create_action_window(
    void* object, void*, void* parent, std::uint32_t bitmap_id,
    std::int32_t x, std::int32_t y, std::int32_t visible) noexcept {
  context().trace += "action=" + hex32(method_offset(object)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ':' +
      hex32(bitmap_id) + ':' + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(visible)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->action_window_result));
}

inline std::int32_t __stdcall record_is_window_enabled(
    void* window) noexcept {
  context().trace += "enabled=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ';';
  return context().vector->window_enabled_result != 0 ? 1 : 0;
}

inline void __fastcall record_image_list_size(
    void* holder, void*, std::int32_t* width,
    std::int32_t* height) noexcept {
  *width = static_cast<std::int32_t>(context().vector->image_list_width);
  *height = static_cast<std::int32_t>(
      context().vector->image_list_height);
  context().trace += "ilsize=" + hex32(method_offset(holder)) + ':' +
      hex32(context().vector->image_list_width) + ':' +
      hex32(context().vector->image_list_height) + ';';
}

inline void* __fastcall record_image_list_icon(
    void* holder, void*) noexcept {
  context().trace += "icon=" + hex32(method_offset(holder)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->image_list_icon_result));
}

inline void __fastcall record_image_list_draw(
    void* holder, void*, void* device_context, std::int32_t x,
    std::int32_t y) noexcept {
  context().trace += "ildraw=" + hex32(method_offset(holder)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ';';
}

inline std::int32_t __stdcall record_draw_state(
    void* device_context, void* brush, void* callback, void* data,
    std::uint32_t parameter, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().trace += "drawstate=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(brush))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(callback))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(data))) + ':' +
      hex32(parameter) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(flags) + ';';
  return static_cast<std::int32_t>(context().vector->draw_state_result);
}

inline std::int32_t __stdcall record_destroy_icon(void* icon) noexcept {
  context().trace += "destroyicon=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(icon))) + ';';
  return static_cast<std::int32_t>(context().vector->destroy_icon_result);
}

inline std::uint32_t __stdcall record_get_sys_color(
    std::int32_t index) noexcept {
  context().trace += "syscolor=" +
      hex32(static_cast<std::uint32_t>(index)) + ';';
  return context().vector->system_color;
}

inline void* __stdcall record_create_solid_brush(
    std::uint32_t color) noexcept {
  context().trace += "brush=" + hex32(color) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->solid_brush_result));
}

inline std::int32_t __stdcall record_fill_rect(
    void* device_context, const void* rectangle, void* brush) noexcept {
  const auto* const values = static_cast<const std::int32_t*>(rectangle);
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(values[0])) + ':' +
      hex32(static_cast<std::uint32_t>(values[1])) + ':' +
      hex32(static_cast<std::uint32_t>(values[2])) + ':' +
      hex32(static_cast<std::uint32_t>(values[3])) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(brush))) + ';';
  return static_cast<std::int32_t>(context().vector->fill_rect_result);
}

inline std::int32_t __stdcall record_delete_object(void* object) noexcept {
  context().trace += "deleteobject=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ';';
  return static_cast<std::int32_t>(context().vector->delete_object_result);
}

inline std::uint32_t __cdecl record_erase_background(
    void* device_context, void* window, const void* rectangle,
    std::int32_t flags, const void* point) noexcept {
  context().trace += "erase47109e=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      (rectangle == nullptr ? "0" : "1") + ':' +
      hex32(static_cast<std::uint32_t>(flags)) + ':' +
      (point == nullptr ? "0" : "1") + ';';
  return context().vector->erase_background_result;
}

inline void __cdecl record_begin_visible(void*) noexcept {
  context().trace += "begin462bde;";
}

inline void __cdecl record_end_visible(void*) noexcept {
  context().trace += "end462cf4;";
}

inline void* __cdecl record_initialize_surface(
    void* surface_object, void* device_context) noexcept {
  context().trace += "init409b08=" + hex32(method_offset(surface_object)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->bitmap_result));
}

inline void* __cdecl record_refresh_surface(void* surface_object) noexcept {
  context().trace += "refresh40a51c=" + hex32(method_offset(surface_object)) +
      ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x43434343U));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window transition vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window transition vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() < 9U || fields.size() > 78U) {
      throw std::runtime_error("malformed window transition vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.window_valid = number(2);
    vector.visible_valid = number(3);
    vector.window_handle = number(4);
    vector.visible_handle = number(5);
    vector.activation_count = number(6);
    vector.surface_count = number(7);
    vector.object_seed = static_cast<std::uint8_t>(number(8));
    const auto optional_signed = [&fields](std::size_t index) {
      return fields.size() <= index
                 ? 0
                 : static_cast<std::int32_t>(std::stoul(
                       fields[index], nullptr, 16));
    };
    const auto optional_unsigned = [&fields](std::size_t index,
                                             std::uint32_t fallback) {
      return fields.size() <= index
                 ? fallback
                 : static_cast<std::uint32_t>(std::stoul(
                       fields[index], nullptr, 16));
    };
    vector.client_left = optional_signed(9);
    vector.client_top = optional_signed(10);
    vector.client_right = optional_signed(11);
    vector.client_bottom = optional_signed(12);
    vector.heap_retry_previous = optional_unsigned(13, 0U);
    vector.allocation_result = optional_unsigned(14, 0U);
    vector.payload_result = optional_unsigned(15, 1U);
    vector.bitmap_result = optional_unsigned(16, 0U);
    vector.message_173_result = optional_unsigned(17, 1U);
    vector.surface_height = optional_unsigned(18, 0U);
    vector.surface_width = optional_unsigned(19, 0U);
    vector.renderer_index = optional_unsigned(20, 0U);
    vector.image_list_height = optional_unsigned(21, 0U);
    vector.image_list_width = optional_unsigned(22, 0U);
    vector.image_mode = optional_signed(23);
    vector.window_message = optional_signed(24);
    vector.window_message_parameter = optional_unsigned(25, 0U);
    vector.paint_dc = optional_unsigned(26, 0U);
    vector.object_field = optional_unsigned(27, 0U);
    vector.compatible_dc = optional_unsigned(28, 0U);
    vector.dispatch_result = optional_unsigned(29, 0U);
    vector.toolbar_parent = optional_unsigned(30, 0U);
    vector.toolbar_style = optional_unsigned(31, 0U);
    vector.toolbar_id = optional_unsigned(32, 0U);
    vector.toolbar_bitmap_count = optional_unsigned(33, 0U);
    vector.toolbar_bitmap_instance = optional_unsigned(34, 0U);
    vector.toolbar_bitmap_id = optional_unsigned(35, 0U);
    vector.toolbar_buttons = optional_unsigned(36, 0U);
    vector.toolbar_button_count = optional_unsigned(37, 0U);
    vector.toolbar_button_width = optional_unsigned(38, 0U);
    vector.toolbar_button_height = optional_unsigned(39, 0U);
    vector.toolbar_bitmap_width = optional_unsigned(40, 0U);
    vector.toolbar_bitmap_height = optional_unsigned(41, 0U);
    vector.toolbar_structure_size = optional_unsigned(42, 0U);
    vector.toolbar_result = optional_unsigned(43, 0U);
    vector.window_enabled_result = optional_unsigned(44, 0U);
    vector.image_list_icon_result = optional_unsigned(45, 0U);
    vector.draw_state_result = optional_unsigned(46, 0U);
    vector.destroy_icon_result = optional_unsigned(47, 0U);
    vector.system_color = optional_unsigned(48, 0U);
    vector.solid_brush_result = optional_unsigned(49, 0U);
    vector.fill_rect_result = optional_unsigned(50, 0U);
    vector.delete_object_result = optional_unsigned(51, 0U);
    vector.erase_background_result = optional_unsigned(52, 0U);
    vector.draw_flags = optional_unsigned(53, 0U);
    vector.selector = optional_signed(54);
    vector.child_field = optional_unsigned(55, 0U);
    vector.child_x = optional_signed(56);
    vector.child_y = optional_signed(57);
    vector.child_width = optional_signed(58);
    vector.child_height = optional_signed(59);
    vector.create_window_result = optional_unsigned(60, 0U);
    vector.child_window_result = optional_unsigned(61, 0U);
    vector.action_window_result = optional_unsigned(62, 0U);
    vector.program_instance = optional_unsigned(63, 0U);
    vector.auxiliary_window = optional_unsigned(64, 0U);
    vector.repaint_window_6014 = optional_unsigned(65, 0U);
    vector.repaint_window_6018 = optional_unsigned(66, 0U);
    vector.module_metrics.value_window_module_metrics_slot_1 = optional_unsigned(67, 0U);
    vector.module_metrics.value_window_module_metrics_slot_2 = optional_unsigned(68, 0U);
    vector.module_metrics.value_window_module_metrics_slot_3 = optional_unsigned(69, 0U);
    vector.module_metrics.value_window_module_metrics_slot_4 = optional_unsigned(70, 0U);
    vector.module_metrics.value_window_module_metrics_slot_5 = optional_unsigned(71, 0U);
    vector.module_metrics.value_window_module_metrics_slot_6 = optional_unsigned(72, 0U);
    vector.module_metrics.value_window_module_metrics_slot_7 = optional_unsigned(73, 0U);
    vector.module_metrics.value_window_module_metrics_slot_8 = optional_unsigned(74, 0U);
    vector.module_metrics.value_window_module_metrics_slot_9 = optional_unsigned(75, 0U);
    vector.module_metrics.value_window_module_metrics_slot_10 = optional_unsigned(76, 0U);
    vector.load_surface_result = optional_unsigned(77, 1U);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void run_window_module_operation(
    const Vector& vector, void* object) {
  using namespace caocao::native;
  void* result = nullptr;
  const auto parent = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window_handle));
  if (vector.operation == 0x462a32U) {
    result = create_text_window(
        object, nullptr, parent,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.visible_handle)),
        vector.child_field, vector.child_x, vector.child_y,
        vector.child_width, vector.child_height, vector.selector);
  } else if (vector.operation == 0x462f79U) {
    result = create_action_window(
        object, nullptr, parent, vector.child_field,
        vector.child_x, vector.child_y, vector.selector);
  } else if (vector.operation == 0x475d21U) {
    result = construct_session_window_window_runtime_dependencies(object, nullptr, parent);
  } else {
    result = construct_title_window_window_runtime_dependencies(object, nullptr, parent);
  }
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  std::array<std::uint8_t, kObjectSize> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = generated_byte(vector.object_seed, index, 11U, 5U);
  }
  const auto window = static_cast<std::uintptr_t>(vector.window_handle);
  const auto visible_window = static_cast<std::uintptr_t>(
      vector.visible_handle);
  std::memcpy(object.data() + 8U, &window, sizeof(window));
  std::memcpy(object.data() + 0x10U, &vector.renderer_index,
              sizeof(vector.renderer_index));
  std::memcpy(object.data() + 0x14U, &vector.activation_count,
              sizeof(vector.activation_count));
  if (vector.operation == 0x46308dU || vector.operation == 0x463111U) {
    std::memcpy(object.data() + 0x0cU, &vector.surface_count,
                sizeof(vector.surface_count));
  } else {
    std::memcpy(object.data() + 0x0cU, &visible_window,
                sizeof(visible_window));
  }
  if (vector.operation == 0x475efaU || vector.operation == 0x475f45U ||
      vector.operation == 0x475e67U || vector.operation == 0x475fc7U) {
    constexpr std::size_t string_offsets[] = {0x18U, 0x4cU, 0x80U};
    for (const auto offset : string_offsets) {
      std::memcpy(object.data() + offset + 8U, &window, sizeof(window));
      std::memcpy(object.data() + offset + 0x0cU, &visible_window,
                  sizeof(visible_window));
      std::memcpy(object.data() + offset + 0x14U, &vector.activation_count,
                  sizeof(vector.activation_count));
      std::memcpy(object.data() + offset + 0x10U, &vector.renderer_index,
                  sizeof(vector.renderer_index));
    }
    constexpr std::size_t secondary_offsets[] = {0xb4U, 0xe0U};
    for (const auto offset : secondary_offsets) {
      std::memcpy(object.data() + offset + 8U, &window, sizeof(window));
      std::memcpy(object.data() + offset + 0x0cU, &vector.surface_count,
                  sizeof(vector.surface_count));
    }
  }

  auto& current = context();
  current.vector = &vector;
  current.object = object.data();
  current.trace.clear();
  set_program_instance_handle(vector.program_instance);
  set_auxiliary_window_handle(vector.auxiliary_window);
  set_repaint_window_handle_run_slot_1(vector.repaint_window_6014);
  set_repaint_window_handle_run_slot_2(vector.repaint_window_6018);
  set_window_module_metrics(vector.module_metrics);
  reset_window_transition_dependencies();
  window_transition_dependencies() = {
      &record_is_window,
      &record_lock_window_update,
      &retain_window_activation,
      &release_window_activation,
      &retain_window_surface,
      &release_window_surface,
      &record_is_window_visible,
      &record_get_device_context,
      &record_release_device_context,
      &record_invalidate_rect,
      &record_update_window,
      &begin_visible_window,
      &end_visible_window,
      &record_initialize_surface,
      &record_refresh_surface,
      &record_get_client_rect,
      &record_send_message,
      &record_show_window,
      &record_set_window_pos,
      &record_swap_heap_retry,
      &record_allocate_heap,
      &record_free_heap,
      &record_select_surface,
      &record_capture_surface,
      &record_initialize_surface_payload,
      &record_resize_surface,
      &record_surface_height,
      &record_surface_width,
      &record_destroy_surface,
      &record_image_list_height,
      &record_image_list_width,
      &record_image_list_render,
      &record_create_compatible_dc,
      &record_object_field_run,
      &record_select_object,
      &record_bit_blt,
      &record_delete_compatible_dc,
      &record_begin_paint,
      &record_end_paint,
      &record_dispatch_window_message,
      &record_create_toolbar,
      &record_attach_toolbar,
      &record_create_window_ex,
      &record_set_parent,
      &record_move_window,
      &record_load_surface_resource,
      &record_create_text_window,
      &record_create_action_window,
      &record_is_window_enabled,
      &record_image_list_size,
      &record_image_list_icon,
      &record_image_list_draw,
      &record_draw_state,
      &record_destroy_icon,
      &record_get_sys_color,
      &record_create_solid_brush,
      &record_fill_rect,
      &record_delete_object,
      &record_erase_background,
  };

  ActionPanelShowWindowScope action_panel_show_window_scope;

  if (vector.operation == 0x475efaU) {
    release_transition_object(object.data());
  } else if (vector.operation == 0x475f45U) {
    flush_transition_object(object.data());
  } else if (vector.operation == 0x462b2cU) {
    activate_window_content(
        object.data(), nullptr, vector.selector);
  } else if (vector.operation == 0x462e1aU) {
    refresh_window_surface(object.data(), nullptr);
  } else if (vector.operation == 0x475e67U) {
    set_window_content_visible(
        object.data(), nullptr, vector.selector);
  } else if (vector.operation == 0x475fc7U) {
    refresh_selected_window_surface(
        object.data(), nullptr, vector.selector);
  } else if (vector.operation == 0x462d7cU) {
    retain_window_activation(object.data());
  } else if (vector.operation == 0x462dc9U) {
    release_window_activation(object.data());
  } else if (vector.operation == 0x46308dU) {
    retain_window_surface(object.data());
  } else if (vector.operation == 0x463111U) {
    release_window_surface(object.data());
  } else if (vector.operation == 0x462bdeU) {
    begin_visible_window(object.data());
  } else if (vector.operation == 0x462cf4U) {
    end_visible_window(object.data());
  } else if (vector.operation == 0x46337dU) {
    set_window_image_list(object.data(), nullptr,
                                 vector.visible_handle);
  } else if (vector.operation == 0x4633cfU) {
    set_window_image(object.data(), nullptr, vector.renderer_index);
  } else if (vector.operation == 0x46341dU) {
    move_window_image(object.data(), nullptr, vector.visible_handle,
                             vector.renderer_index);
  } else if (vector.operation == 0x46359eU) {
    const auto result = create_toolbar(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.toolbar_parent)),
        vector.toolbar_style, vector.toolbar_id,
        static_cast<std::int32_t>(vector.toolbar_bitmap_count),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.toolbar_bitmap_instance)),
        vector.toolbar_bitmap_id,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.toolbar_buttons)),
        static_cast<std::int32_t>(vector.toolbar_button_count),
        static_cast<std::int32_t>(vector.toolbar_button_width),
        static_cast<std::int32_t>(vector.toolbar_button_height),
        static_cast<std::int32_t>(vector.toolbar_bitmap_width),
        static_cast<std::int32_t>(vector.toolbar_bitmap_height),
        vector.toolbar_structure_size);
    return "name=" + vector.name + " trace=" + current.trace +
           " result=" + hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(result))) +
           " object=" + hex32(crc32(object.data(), object.size()));
  } else if (vector.operation == 0x463442U) {
    const auto result = handle_toolbar_window_message(
        object.data(), vector.window_message,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.renderer_index)),
        vector.window_message_parameter);
    return "name=" + vector.name + " trace=" + current.trace +
           " result=" + hex32(result) + " object=" +
           hex32(crc32(object.data(), object.size()));
  } else if (vector.operation == 0x463183U) {
    render_window_image(object.data(), vector.image_mode);
  } else if (vector.operation == 0x4632b1U) {
    const auto result = handle_window_message(
        object.data(), vector.window_message,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.renderer_index)),
        vector.window_message_parameter);
    return "name=" + vector.name + " trace=" + current.trace +
           " result=" + hex32(result) + " object=" +
           hex32(crc32(object.data(), object.size()));
  } else if (vector.operation == 0x472403U) {
    const std::array<std::int32_t, 4> rectangle{
        vector.client_left, vector.client_top, vector.client_right,
        vector.client_bottom};
    draw_window_image(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.renderer_index)),
        object.data(), rectangle.data(),
        static_cast<std::int32_t>(vector.window_enabled_result),
        vector.draw_flags);
  } else if (vector.operation == 0x462a32U ||
             vector.operation == 0x462f79U ||
             vector.operation == 0x475d21U ||
             vector.operation == 0x476063U) {
    run_window_module_operation(vector, object.data());
  } else {
    throw std::runtime_error("unknown window transition operation");
  }

  return "name=" + vector.name + " trace=" + current.trace +
         " object=" + hex32(crc32(object.data(), object.size()));
}

}  // namespace window_transition_test_support
