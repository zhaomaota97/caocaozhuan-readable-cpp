#include <caocao/native/window_transition.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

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

void __cdecl default_release_string_object_462d7c(void*) noexcept {
}

void __cdecl default_deactivate_string_object_462dc9(void*) noexcept {
}

void __cdecl default_release_secondary_object_46308d(void*) noexcept {
}

void __cdecl default_deactivate_secondary_object_463111(void*) noexcept {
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
    &default_surface_height_409c11,
    &default_surface_width_409bf2,
    &default_destroy_surface_409caa,
    &default_image_list_height_40b7bc,
    &default_image_list_width_40b78d,
};

alignas(8) std::uint8_t transition_window_storage_4b6a98[0x10c]{};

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
  dependencies = {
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
      &default_surface_height_409c11,
      &default_surface_width_409bf2,
      &default_destroy_surface_409caa,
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
